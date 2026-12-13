#pragma once

#include "miniaudio.h"

#include <string>

class AudioPlayer{
    private:
        void ReleaseSound();

        ma_engine m_engine{};
        ma_decoder m_decoder{};
        ma_sound m_sound{};

        bool m_engineInitialized = false;
        bool m_decoderInitialized = false;
        bool m_soundInitialized = false;

        bool m_isMuted = false;

    public:
        AudioPlayer() = default;
        ~AudioPlayer();

        AudioPlayer(const AudioPlayer&) = delete;
        AudioPlayer& operator=(const AudioPlayer&) = delete;

        void Initialize();

        void Play(const std::string& path, float startTime = 0.0f, bool loop = true);
        void Stop();
        void Mute();
        void UnMute();

        bool IsPlaying() const;

        bool IsMuted() const {return m_isMuted;}
};