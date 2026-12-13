#include "Core/Window.h"

#include <GLFW/glfw3.h>

#include <stdexcept>

Window::Window(int width, int height, const std::string& title){
    // Initialize GLFW
    if(!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW.");

    // Config GLFW version
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Disable window resizing
    glfwWindowHint(GLFW_RESIZABLE, false);

    // Create window
    m_window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if(!m_window){
        glfwTerminate();
        throw std::runtime_error("Failed to create window.");
    }

    // Set current OpenGL context
    glfwMakeContextCurrent(m_window);

    // Open vertival synchronization
    glfwSwapInterval(1);
}

Window::~Window(){
    if(m_window){
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }

    glfwTerminate();
}

bool Window::ShouldClose() const{
    return glfwWindowShouldClose(m_window);
}

void Window::PollEvents() const{
    glfwPollEvents();
}

void Window::SwapBuffers() const{
    glfwSwapBuffers(m_window);
}

GLFWwindow* Window::GetNativeWindow() const{
    return m_window;
}