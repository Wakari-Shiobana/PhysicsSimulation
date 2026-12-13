#pragma once

#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

#include <string_view>

// All tunable numbers of the fluid module live here, grouped by what they control.
namespace FluidConfig{
    // Window / UI strings
    namespace UI{
        inline constexpr std::string_view WindowTitle = "Fluid Simulation";
    }

    // How the initial particle block is generated
    namespace Spawn{
        inline constexpr int DefaultColumns = 25;
        inline constexpr int DefaultRows = 15;
        inline constexpr float DefaultSpacing = 8.0f;

        inline constexpr int MinColumns = 5;
        inline constexpr int MaxColumns = 50;
        inline constexpr int MinRows = 5;
        inline constexpr int MaxRows = 30;
        inline constexpr float MinSpacing = 5.0f;
        inline constexpr float MaxSpacing = 10.0f;

        inline constexpr float ParticleMass = 1.0f;
        inline constexpr float ParticleRadius = 3.0f;
        inline constexpr glm::vec2 ParticleStartPos{100.0f, 100.0f};
        inline constexpr glm::vec4 ParticleColor{0.05f, 0.05f, 0.8f, 1.0f};
    }

    // Physical properties of the fluid. These change how the simulation looks/feels.
    namespace Physics{
        inline constexpr float SmoothingLength = 16.0f;
        // Must satisfy the CFL condition dt <= 0.4 * h / SoundSpeed, otherwise pressure blows up.
        inline constexpr float SoundSpeed = 600.0f;
        inline constexpr float Gamma = 7.0f;
        // The viscosity force is scaled by the (small) Laplacian of the viscosity kernel,
        // so this coefficient is large on purpose; lower it for a more lively fluid.
        inline constexpr float Viscosity = 1000.0f;
        inline constexpr float SurfaceTension = 0.3f;
        inline constexpr float WallRestitution = 0.2f;
        inline constexpr float WallFriction = 0.9f;

        inline constexpr glm::vec2 Gravity{0.0f, -100.0f};
    }

    // Numerical guards of the solver. They are not physics: tuning them can break stability.
    namespace Numerical{
        // Gradients are normalized only when the color field has a meaningful slope;
        // otherwise the normal is pure noise and the curvature term explodes.
        inline constexpr float MinGradientLength = 1e-3f;
        // Clamp the SPH volume m / rho so that a particle drifting away from the fluid
        // (rho -> 0) cannot blow the surface tension force up.
        inline constexpr float DensityFloorRatio = 0.7f;
        inline constexpr float DensityFloorMinimum = 1e-6f;
        // Skip pairs that are almost coincident: the spiky gradient scales with 1 / distance.
        inline constexpr float MinDistanceRatio = 0.05f;
        // Safety nets against a single bad step.
        inline constexpr float MaxForceMagnitude = 2.0e5f;
        inline constexpr float MaxSpeed = 3000.0f;
    }

    // 2D kernel normalization constants (poly6 / spiky / viscosity).
    // They come from the math, do not tune them.
    namespace Kernel{
        inline constexpr float Poly6Factor = 4.0f;
        inline constexpr float SpikyGradientFactor = 30.0f;
        inline constexpr float ViscosityLaplacianFactor = 40.0f;
    }

    // Background music
    namespace Audio{
        inline constexpr std::string_view MusicPath = "assets/music/good_men_song.mp3";
        inline constexpr float MusicStartTime = 7.8f;
    }
}
