#include "Core/Application.h"
#include "Core/Config.h"

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <string>
#include <stdexcept>

Application::Application(const std::string& title): m_window(Config::Window::WindowWidth, Config::Window::WindowHeight, title) {}

Application::~Application(){
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void Application::Initialize(){
    // Initialize GLAD
    if(!gladLoadGL(reinterpret_cast<GLADloadfunc>(glfwGetProcAddress)))
        throw std::runtime_error("Failed to initialize GLAD.");

    // Set OpenGL viewport
    glViewport(0, 0, Config::Window::SimulationWidth, Config::Window::WindowHeight);

    // Create renderer
    m_renderer.emplace(Config::Window::SimulationWidth, Config::Window::WindowHeight);

    // Initialize ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGui_ImplGlfw_InitForOpenGL(m_window.GetNativeWindow(), true);
    ImGui_ImplOpenGL3_Init("#version 330"); 

    ImGui::GetIO().FontGlobalScale = Config::Rendering::FontSize;

    // Initialize miniaudio
    m_audioPlayer.Initialize();

    OnInitialize();
}

void Application::Run(){
    Initialize();

    double lastTime = glfwGetTime();
    double accumulator = 0.0;

    while(!m_window.ShouldClose()){
        UpdateFPS();

        // Compute frame time
        double currentTime = glfwGetTime();
        double frameTime = currentTime - lastTime;
        lastTime = currentTime;

        if(frameTime > Config::Timing::MaxFrameTime)
            frameTime = Config::Timing::MaxFrameTime;

        // Update time
        int steps = 0;
        accumulator += frameTime;
        while(accumulator >= Config::Timing::DeltaTime){
            OnUpdate(Config::Timing::DeltaTime);
            accumulator -= Config::Timing::DeltaTime;
            steps++;
        }
        m_physicsSteps += steps;

        // Start ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Update UI
        OnUI();

        // Draw simulation
        const glm::vec4 color = Config::Rendering::BackgroundColor;
        glClearColor(color.r, color.g, color.b, color.a);
        glClear(GL_COLOR_BUFFER_BIT);
        
        OnRender();

        // Draw ImGui
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        m_window.SwapBuffers();
        m_window.PollEvents();
    }
}

void Application::UpdateFPS(){
    m_frameCount++;

    double currentTime = glfwGetTime();
    double elapsed = currentTime - m_timer;

    if(elapsed >= Config::Timing::StatisticsWindow){
        m_fps = static_cast<float>(m_frameCount / elapsed);
        m_physicsHz = static_cast<float>(m_physicsSteps / elapsed);
        
        m_frameCount = 0;
        m_physicsSteps = 0;
        m_timer = currentTime;
    }
}