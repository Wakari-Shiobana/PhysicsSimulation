#include "Audio/AudioPlayer.h"

#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>

#include <stdexcept>

AudioPlayer::~AudioPlayer(){
    ReleaseSound();

    if(m_engineInitialized)
        ma_engine_uninit(&m_engine);
}

void AudioPlayer::Initialize(){
    if(m_engineInitialized)
        return;
    
    ma_result result = ma_engine_init(nullptr, &m_engine);
    if(result != MA_SUCCESS)
        throw std::runtime_error("Faild to initialize audio engine.");

    m_engineInitialized = true;
}

void AudioPlayer::ReleaseSound(){
    if(m_soundInitialized){
        ma_sound_stop(&m_sound);
        ma_sound_uninit(&m_sound);
        m_soundInitialized = false;
    }

    if(m_decoderInitialized){
        ma_decoder_uninit(&m_decoder);
        m_decoderInitialized = false;
    }
}

void AudioPlayer::Play(const std::string& path, float startTime, bool loop){
    if(!m_engineInitialized)
        throw std::runtime_error("Audio engine is not initialized.");
    
    if(startTime < 0.0f)
        throw std::invalid_argument("Start time cannot be negative.");

    // Stop former playing
    ReleaseSound();

    ma_result result = ma_decoder_init_file(path.c_str(), nullptr, &m_decoder);
    if(result != MA_SUCCESS)
        throw std::runtime_error("Failed to load audio file.");
    
    m_decoderInitialized = true;

    ma_uint64 length = 0;
    ma_uint32 sampleRate = 0;

    result = ma_data_source_get_length_in_pcm_frames(&m_decoder, &length);
    if(result != MA_SUCCESS){
        ReleaseSound();
        throw std::runtime_error("Failed to get audio length.");
    }
        
    result = ma_data_source_get_data_format(&m_decoder, nullptr, nullptr, &sampleRate, nullptr, 0);
    if(result != MA_SUCCESS || sampleRate == 0){
        ReleaseSound();
        throw std::runtime_error("Failed to get audio sample rate.");
    }
    
    // Transform to PCM frame
    const ma_uint64 startFrame = static_cast<ma_uint64>(startTime * sampleRate);
    if(startFrame >= length){
        ReleaseSound();
        throw std::invalid_argument("Start time exceeds audio duration.");
    }
    
    // Set start point
    result = ma_data_source_seek_to_pcm_frame(&m_decoder, startFrame);
    if(result != MA_SUCCESS){
        ReleaseSound();
        throw std::runtime_error("Failed to seek audio.");
    }

    if(loop){
        // Loop from start frame to the end
        result = ma_data_source_set_loop_point_in_pcm_frames(&m_decoder, startFrame, length);
        if(result != MA_SUCCESS){
            ReleaseSound();
            throw std::runtime_error("Failed to set loop point.");
        }

        ma_data_source_set_looping(&m_decoder, MA_TRUE);
    }

    result = ma_sound_init_from_data_source(&m_engine, &m_decoder, 0, nullptr, &m_sound);
    if(result != MA_SUCCESS){
        ReleaseSound();
        throw std::runtime_error("Failed to initialize sound.");
    }

    m_soundInitialized = true;

    ma_sound_set_volume(&m_sound, m_isMuted ? 0.0f : 1.0f);

    result = ma_sound_start(&m_sound);
    if(result != MA_SUCCESS){
        ReleaseSound();
        throw std::runtime_error("Failed to start sound.");
    }
}

void AudioPlayer::Stop(){
    if(m_soundInitialized)
        ma_sound_stop(&m_sound);
}

void AudioPlayer::Mute(){
    if(!m_soundInitialized || IsMuted())
        return;

    ma_sound_set_volume(&m_sound, 0.0f);
    m_isMuted = true;
}

void AudioPlayer::UnMute(){
    if(!m_soundInitialized || !IsMuted())
        return;

    ma_sound_set_volume(&m_sound, 1.0f);
    m_isMuted = false;
}

bool AudioPlayer::IsPlaying() const{
    return m_soundInitialized && ma_sound_is_playing(&m_sound);
}