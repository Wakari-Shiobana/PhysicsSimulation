#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>

#include <vector>

class Renderer{
    private:
        GLuint m_VAO = 0;
        GLuint m_VBO = 0;
        GLuint m_ShaderProgram = 0;

        GLint m_ProjectionLocation = -1;
        GLint m_ColorLocation = -1;

        glm::mat4 m_Projection{1.0f};

        // General OpenGL drawing API
        void DrawPrimitive(const std::vector<float>& vertices, const GLenum primitiveType, const glm::vec4& color);

    public:
        Renderer(const int width, const int height);
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        void DrawTriangle(const glm::vec2& v1, const glm::vec2& v2, const glm::vec2& v3, const glm::vec4& color);
        void DrawRect(const glm::vec2& pos, const glm::vec2& size, const glm::vec4& color);
        void DrawLine(const glm::vec2& from, const glm::vec2& to, const float thickness, const glm::vec4& color);
        void DrawCircle(const glm::vec2& center, const float radius, const int segments, const glm::vec4& color);
};