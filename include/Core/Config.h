#pragma once

#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

// Settings shared by the engine shell: window layout, timing and rendering defaults.
namespace Config{
    namespace Window{
        inline constexpr int SimulationWidth = 1280;
        inline constexpr int PanelWidth = 640;
        inline constexpr int WindowWidth = SimulationWidth + PanelWidth;
        inline constexpr int WindowHeight = 720;
    }

    namespace Rendering{
        inline constexpr glm::vec4 BackgroundColor{0.05f, 0.05f, 0.08f, 1.0f};
        inline constexpr int CircleSegments = 48;
        inline constexpr float FontSize = 1.5f;
    }

    namespace Timing{
        inline constexpr float DeltaTime = 1.0f / 120.0f;
        inline constexpr double StatisticsWindow = 0.25;
        inline constexpr double MaxFrameTime = 0.25;
    }

    namespace Physics{
        inline constexpr glm::vec2 Gravity{0.0f, -500.0f};
    }
}
