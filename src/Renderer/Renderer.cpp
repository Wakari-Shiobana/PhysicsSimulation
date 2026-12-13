#include "Renderer/Renderer.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <stdexcept>
#include <iostream>

static GLuint CompileShader(GLenum type, const char* source){
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success){
        char infoLog[512];
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
        glDeleteShader(shader);
        throw std::runtime_error(infoLog);
    }

    return shader;
}

static GLuint CreateShaderProgram(){
    const char* vertexSource = R"(
        #version 330 core

        layout (location = 0) in vec2 a_Position;

        uniform mat4 u_Projection;

        void main()
        {
            gl_Position = u_Projection * vec4(a_Position, 0.0, 1.0);
        }
    )";

    const char* fragmentSource = R"(
        #version 330 core

        out vec4 FragColor;

        uniform vec4 u_Color;

        void main()
        {
            FragColor = u_Color;
        }
    )";

    GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);
    GLuint program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    if (!success){
        char infoLog[512];
        glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
        glDeleteProgram(program);
        throw std::runtime_error(infoLog);
    }

    return program;
}

Renderer::Renderer(const int width, const int height){
    m_ShaderProgram = CreateShaderProgram();

    m_ProjectionLocation = glGetUniformLocation(m_ShaderProgram, "u_Projection");
    m_ColorLocation = glGetUniformLocation(m_ShaderProgram, "u_Color");

    m_Projection = glm::ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height), -1.0f, 1.0f);

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    glBufferData(GL_ARRAY_BUFFER, 12 * sizeof(float), nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);

    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

Renderer::~Renderer(){
    glDeleteBuffers(1, &m_VBO);
    glDeleteVertexArrays(1, &m_VAO);
    glDeleteProgram(m_ShaderProgram);
}

void Renderer::DrawPrimitive(const std::vector<float>& vertices, const GLenum primitiveType, const glm::vec4& color){
    if(vertices.empty() || vertices.size()%2 != 0)
        assert("Invalid vertex number.");

    const GLsizei vertexCount = static_cast<GLsizei>(vertices.size() / 2);

    glUseProgram(m_ShaderProgram);

    // Set projection matrix
    glUniformMatrix4fv(m_ProjectionLocation, 1, GL_FALSE, glm::value_ptr(m_Projection));

    // Set color
    glUniform4fv(m_ColorLocation, 1, glm::value_ptr(color));

    // Upload vertex data
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

    // Draw
    glDrawArrays(primitiveType, 0, vertexCount);

    glBindVertexArray(0);
}

void Renderer::DrawTriangle(const glm::vec2& v1, const glm::vec2& v2, const glm::vec2& v3, const glm::vec4& color){
    std::vector<float> vertices = {v1.x, v1.y, v2.x, v2.y, v3.x, v3.y};

    DrawPrimitive(vertices, GL_TRIANGLES, color);
}

void Renderer::DrawRect(const glm::vec2& pos, const glm::vec2& size, const glm::vec4& color){
    const float x = pos.x, y = pos.y;
    const float w = size.x, h = size.y;

    std::vector<float> vertices = {x, y, x + w, y, x + w, y + h, x, y, x + w, y + h, x, y + h};

    DrawPrimitive(vertices, GL_TRIANGLES, color);
}

void Renderer::DrawLine(const glm::vec2& from, const glm::vec2& to, const float thickness, const glm::vec4& color){
    const glm::vec2 direction = to - from;
    const float len = glm::length(direction);

    if(len < 1e-6f || thickness <= 0.0f)
        throw std::invalid_argument("Invalid line data");

    const glm::vec2 norm(-direction.y / len, direction.x / len);

    const glm::vec2 offset = norm * (thickness * 0.5f);

    // Regard as rectangle
    const glm::vec2 v1 = from + offset;
    const glm::vec2 v2 = from - offset;
    const glm::vec2 v3 = to + offset;
    const glm::vec2 v4 = to - offset;

    std::vector<float> vertices = {v1.x, v1.y, v2.x, v2.y, v3.x, v3.y, v1.x, v1.y, v3.x, v3.y, v4.x, v4.y};

    DrawPrimitive(vertices, GL_TRIANGLES, color);
}

void Renderer::DrawCircle(const glm::vec2& center, const float radius, const int segments, const glm::vec4& color){
    if(radius <= 0.0f || segments < 3)
        throw std::invalid_argument("Invalid circle data.");

    std::vector<float> vertices;
    vertices.reserve((segments + 2) * 2);

    vertices.push_back(center.x);
    vertices.push_back(center.y);

    for(int i = 0; i <= segments; i++){
        float angle = 2.0f * std::numbers::pi_v<float> * i / segments;

        vertices.push_back(center.x + radius * std::cos(angle));
        vertices.push_back(center.y + radius * std::sin(angle));
    }

    DrawPrimitive(vertices, GL_TRIANGLE_FAN, color);
}