#include "Core/Config.h"
#include "Collision/CollisionApplication.h"
#include "Collision/CollisionConfig.h"
#include "Collision/Collision.h"

#include "imgui.h"

#include <string>
#include <random>
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <exception>

CollisionApplication::CollisionApplication(): Application(static_cast<std::string>(CollisionConfig::UI::WindowTitle)) {}

bool IsOverlapping(const Ball& a, const Ball& b){
    glm::vec2 displacement = b.GetPos() - a.GetPos();
    float radiusSum = a.GetRadius() + b.GetRadius();

    return glm::dot(displacement, displacement) < radiusSum * radiusSum;
}

void CollisionApplication::ResetBalls(int count){
    // Music is optional: skip it when the asset is absent so the demo still runs.
    const std::string musicPath(CollisionConfig::Audio::MusicPath);
    if(std::filesystem::exists(musicPath)){
        try{
            m_audioPlayer.Play(musicPath, CollisionConfig::Audio::MusicStartTime, true);
        }
        catch(const std::exception&){
        }
    }
    else{
        m_audioPlayer.Stop();
    }

    m_balls.clear();
    m_balls.reserve(count);

    std::mt19937 rng(std::random_device{}());

    std::uniform_real_distribution mass_dist(CollisionConfig::Spawn::MinMass, CollisionConfig::Spawn::MaxMass);
    std::uniform_real_distribution radius_dist(CollisionConfig::Spawn::MinRadius, CollisionConfig::Spawn::MaxRadius);
    std::uniform_real_distribution x_dist(CollisionConfig::Spawn::Margin, Config::Window::SimulationWidth - CollisionConfig::Spawn::Margin);
    std::uniform_real_distribution y_dist(CollisionConfig::Spawn::Margin, Config::Window::WindowHeight - CollisionConfig::Spawn::Margin);
    std::uniform_real_distribution velocity_dist(-CollisionConfig::Spawn::MaxVelocity, CollisionConfig::Spawn::MaxVelocity);
    std::uniform_real_distribution color_dist(CollisionConfig::Spawn::MinColor, CollisionConfig::Spawn::MaxColor);

    for(int i = 0; i < count; i++){
        float mass = mass_dist(rng);
        glm::vec2 velocity = {velocity_dist(rng), velocity_dist(rng)};
        glm::vec4 color = {color_dist(rng), color_dist(rng), color_dist(rng), 1.0f};

        bool placed = false;

        for(int attempt = 0; attempt < CollisionConfig::Spawn::MaxAttempt; attempt++){
            float radius = radius_dist(rng);
            glm::vec2 pos = {x_dist(rng), y_dist(rng)}; 

            Ball candidate(mass, radius, pos, velocity, color);

            bool overlapping = false;
            for(const Ball& ball : m_balls)
                if(IsOverlapping(ball, candidate)){
                    overlapping = true;
                    break;
                }

            if(!overlapping){
                m_balls.push_back(candidate);
                placed = true;
                break;
            }
        }
        
        if(!placed)
            ResetBalls(count);
    }
}

void CollisionApplication::OnInitialize(){
    ResetBalls(CollisionConfig::Spawn::DefaultCount);
}

void CollisionApplication::OnUpdate(float deltaTime){
    // Update all balls
    for(Ball& ball : m_balls){
        ball.ApplyForce(ball.GetMass() * Config::Physics::Gravity);
        ball.Update(deltaTime);
    }

    for(int iteration = 0; iteration < CollisionConfig::Physics::SolverIterations; iteration++){
        for(Ball& ball : m_balls)
            ResolveWallCollision(ball, 0.0f, static_cast<float>(Config::Window::SimulationWidth), 0.0f, static_cast<float>(Config::Window::WindowHeight), m_wallRestitution);

        for(std::size_t i = 0; i + 1 < m_balls.size(); i++)
            for(std::size_t j = i + 1; j < m_balls.size(); j++)
                ResolveBallCollision(m_balls[i], m_balls[j], m_ballRestitution, CollisionConfig::Physics::RestitutionThreshold, CollisionConfig::Physics::CorrectionPercent, CollisionConfig::Physics::CorrectionSlop);
    }
}

void CollisionApplication::OnRender(){
    for(const Ball& ball : m_balls)
        m_renderer -> DrawCircle(ball.GetPos(), ball.GetRadius(), Config::Rendering::CircleSegments, ball.GetColor());
}

void CollisionApplication::OnUI(){
    ImGui::SetNextWindowPos(ImVec2(static_cast<float>(Config::Window::SimulationWidth), 0.0f));
    ImGui::SetNextWindowSize(ImVec2(static_cast<float>(Config::Window::PanelWidth), static_cast<float>(Config::Window::WindowHeight)));
    ImGui::Begin("Control", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

    static int count = CollisionConfig::Spawn::DefaultCount;
    ImGui::InputInt("Ball Count", &count);
    count = std::clamp(count, CollisionConfig::Spawn::MinCount, CollisionConfig::Spawn::MaxCount);

    if(ImGui::Button("Apply")){
        ResetBalls(count);
    }
    ImGui::SameLine();
    if(ImGui::Button("Reset")){
        count = CollisionConfig::Spawn::DefaultCount;
        ResetBalls(count);
    }
    ImGui::Text("Current Count: %d", count);

    ImGui::Separator();

    ImGui::Text("Collision Settings");
    ImGui::SliderFloat("Ball Restitution", &m_ballRestitution, 0.0f, 1.0f);
    ImGui::SliderFloat("Wall Restitution", &m_wallRestitution, 0.0f, 1.0f);

    if(ImGui::Button("Reset Restitution")){
        m_ballRestitution = CollisionConfig::Physics::DefaultBallRestitution;
        m_wallRestitution = CollisionConfig::Physics::DefaultWallRestitution;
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