#include "Core/Config.h"
#include "Fluid/FluidApplication.h"
#include "Fluid/FluidConfig.h"

#include "imgui.h"

#include <string>
#include <algorithm>
#include <filesystem>
#include <exception>

FluidApplication::FluidApplication(): Application(static_cast<std::string>(FluidConfig::UI::WindowTitle)) {}

void FluidApplication::ResetParticles(int columns, int rows, int spacing){
    // Music is optional: skip it when the asset is absent so the demo still runs.
    const std::string musicPath(FluidConfig::Audio::MusicPath);
    if(std::filesystem::exists(musicPath)){
        try{
            m_audioPlayer.Play(musicPath, FluidConfig::Audio::MusicStartTime, true);
        }
        catch(const std::exception&){
        }
    }
    else{
        m_audioPlayer.Stop();
    }

    m_particles.clear();
    m_particles.reserve(columns * rows);

    const float totalWidth = (columns - 1) * spacing;
    const float totalHeight = (rows - 1) * spacing;

    const glm::vec2 startPos{(Config::Window::SimulationWidth - totalWidth) / 2, (Config::Window::WindowHeight - totalHeight) / 2};

    for(int row = 0; row < rows; row++)
        for(int col = 0; col < columns; col++){
            Particle particle;

            particle.m_pos = startPos + glm::vec2(col * spacing, row * spacing);
            particle.m_velocity = glm::vec2(0.0f);
            particle.m_force = glm::vec2(0.0f);

            particle.m_mass = FluidConfig::Spawn::ParticleMass;
            particle.m_density = 0.0f;
            particle.m_pressure = 0.0f;

            m_particles.push_back(particle);
        }

    m_restDensity = m_solver.ComputeInitialRestDensity(m_particles, FluidConfig::Physics::SmoothingLength);
}

void FluidApplication::OnInitialize(){
    ResetParticles(FluidConfig::Spawn::DefaultColumns, FluidConfig::Spawn::DefaultRows, FluidConfig::Spawn::DefaultSpacing);
}

void FluidApplication::OnUpdate(float deltaTime){
    m_solver.ComputeDensity(m_particles, FluidConfig::Physics::SmoothingLength);
    m_solver.ComputePressure(m_particles, m_restDensity, FluidConfig::Physics::SoundSpeed, FluidConfig::Physics::Gamma);

    m_solver.ComputeForces(m_particles, FluidConfig::Physics::SmoothingLength, FluidConfig::Physics::Viscosity, FluidConfig::Physics::SurfaceTension, FluidConfig::Physics::Gravity, m_restDensity);

    m_solver.Integrate(m_particles, deltaTime);

    const float radius = FluidConfig::Spawn::ParticleRadius;
    m_solver.ApplyBoundaries(m_particles,
        radius, Config::Window::SimulationWidth - radius,
        radius, Config::Window::WindowHeight - radius,
        FluidConfig::Physics::WallRestitution);
}

void FluidApplication::OnRender(){
    for(const Particle& particle : m_particles)
        m_renderer -> DrawCircle(particle.m_pos, FluidConfig::Spawn::ParticleRadius, Config::Rendering::CircleSegments, FluidConfig::Spawn::ParticleColor);
}

void FluidApplication::OnUI(){
    ImGui::SetNextWindowPos(ImVec2(static_cast<float>(Config::Window::SimulationWidth), 0.0f));
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(Config::Window::PanelWidth), static_cast<float>(Config::Window::WindowHeight)));
    ImGui::Begin("Control", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

    static int columns = FluidConfig::Spawn::DefaultColumns;
    static int rows = FluidConfig::Spawn::DefaultRows;
    static float spacing = FluidConfig::Spawn::DefaultSpacing;

    ImGui::InputInt("Initial Columns", &columns);
    ImGui::InputInt("Initial Rows", &rows);
    columns = std::clamp(columns, FluidConfig::Spawn::MinColumns, FluidConfig::Spawn::MaxColumns);
    rows = std::clamp(rows, FluidConfig::Spawn::MinRows, FluidConfig::Spawn::MaxRows);
    ImGui::SliderFloat("Initial spacing", &spacing, FluidConfig::Spawn::MinSpacing, FluidConfig::Spawn::MaxSpacing);

    if(ImGui::Button("Apply")){
        ResetParticles(columns, rows, spacing);
    }
    ImGui::SameLine();
    if(ImGui::Button("Reset")){
        columns = FluidConfig::Spawn::DefaultColumns;
        rows = FluidConfig::Spawn::DefaultRows;
        spacing = FluidConfig::Spawn::DefaultSpacing;
        ResetParticles(columns, rows, spacing);
    }
    ImGui::Text("Initial Columns: %d", columns);
    ImGui::Text("Initial Rows: %d", rows);
    ImGui::Text("Initial Spacing: %.1f", spacing);
    ImGui::Text("Particle Count: %d", columns * rows);

    ImGui::Separator();

    ImGui::Text("Particle States");
    if(!m_particles.empty()){
        float minDensity = m_particles[0].m_density;
        float maxDensity = m_particles[0].m_density;
        float minPressure = m_particles[0].m_pressure;
        float maxPressure = m_particles[0].m_pressure;
        float maxSpeed = 0.0f;
        float maxForce = 0.0f;

        for(const Particle& particle : m_particles){
            minDensity = std::min(minDensity, particle.m_density);
            maxDensity = std::max(maxDensity, particle.m_density);
            minPressure = std::min(minPressure, particle.m_pressure);
            maxPressure = std::max(maxPressure, particle.m_pressure);
            maxSpeed = std::max(maxSpeed, glm::length(particle.m_velocity));
            maxForce = std::max(maxForce, glm::length(particle.m_force));
        }

        ImGui::Text("Density Min: %.6f", minDensity);
        ImGui::Text("Density Max: %.6f", maxDensity);
        ImGui::Text("Pressure Min: %.6f", minPressure);
        ImGui::Text("Pressure Max: %.6f", maxPressure);
        ImGui::Text("Max Speed: %.4f", maxSpeed);
        ImGui::Text("Max Force: %.4f", maxForce);
    }
    else{
        ImGui::Text("There is no particle currently.");
    }

    ImGui::Separator();

    ImGui::Text("Music control");
    if(m_audioPlayer.IsPlaying()){
        if(!m_audioPlayer.IsMuted()){
            if(ImGui::Button("Mute"))
                m_audioPlayer.Mute();
        }
        else{
            if(ImGui::Button("UnMute"))
                m_audioPlayer.UnMute();
        }
    }
    else{
        ImGui::Text("No music playing");
    }

    ImGui::Separator();

    ImGui::Text("FPS: %.1f", m_fps);
    ImGui::Text("Physics Hz: %.1f", m_physicsHz);
    
    ImGui::End();
}
