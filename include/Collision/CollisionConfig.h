#pragma once

#include <string_view>

// All tunable numbers of the collision demo, grouped by what they control.
namespace CollisionConfig{
    namespace UI{
        inline constexpr std::string_view WindowTitle = "Collision Simulation";
    }

    // How the initial set of balls is generated
    namespace Spawn{
        inline constexpr float MinMass = 1.0f;
        inline constexpr float MaxMass = 5.0f;
        inline constexpr float MinRadius = 10.0f;
        inline constexpr float MaxRadius = 20.0f;
        inline constexpr float MaxVelocity = 300.0f;
        inline constexpr float MinColor = 0.2f;
        inline constexpr float MaxColor = 1.0f;
        inline constexpr float Margin = 50.0f;

        inline constexpr int MinCount = 1;
        inline constexpr int DefaultCount = 50;
        inline constexpr int MaxCount = 300;
        // Rejection-sampling attempts before giving up and restarting the whole layout.
        inline constexpr int MaxAttempt = 1000;
    }

    // Collision response settings
    namespace Physics{
        inline constexpr float DefaultBallRestitution = 0.9f;
        inline constexpr float DefaultWallRestitution = 0.9f;

        inline constexpr float CorrectionPercent = 0.6f;
        inline constexpr float CorrectionSlop = 0.5f;
        inline constexpr int SolverIterations = 10;
        inline constexpr float RestitutionThreshold = 20.0f;
    }

    // Background music
    namespace Audio{
        inline constexpr std::string_view MusicPath = "assets/music/half_life_gone.mp3";
        inline constexpr float MusicStartTime = 9.6f;
    }
}
