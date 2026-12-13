#pragma once

#include <string>

struct GLFWwindow;

class Window{
    private:
        GLFWwindow* m_window = nullptr;

    public:
        Window(int width, int height, const std::string& title);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        bool ShouldClose() const;

        void PollEvents() const;
        void SwapBuffers() const;

        GLFWwindow* GetNativeWindow() const;    
};