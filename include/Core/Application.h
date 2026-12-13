#pragma once

#include "Core/Window.h"
#include "Renderer/Renderer.h"
#include "Audio/AudioPlayer.h"

#include <optional>

class Application{
    private:
        Window m_window;

        void Initialize();

    protected:
        std::optional<Renderer> m_renderer;
        AudioPlayer m_audioPlayer;

        double m_timer = 0.0;
        int m_frameCount = 0;
        float m_fps = 0.0;
        int m_physicsSteps = 0;
        float m_physicsHz = 0.0f;

        virtual void OnInitialize() {}
        virtual void OnUpdate(float deltaTime) = 0;
        virtual void OnRender() = 0;
        virtual void OnUI() {}
    
    public:
        explicit Application(const std::string& title);
        virtual ~Application();

        Application(const Application&) = delete;
        Application operator=(const Application&) = delete;

        void Run();
        void UpdateFPS();
};