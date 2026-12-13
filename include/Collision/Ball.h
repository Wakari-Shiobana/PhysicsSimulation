#pragma once

#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

class Ball{
    private:
        const float m_mass;
        const float m_radius;

        glm::vec2 m_pos;
        glm::vec2 m_velocity;
        glm::vec2 m_acceleration;
        
        const glm::vec4 m_color;

    public:
        Ball(float mass, float radius, const glm::vec2& pos, const glm::vec2& velocity, const glm::vec4& color);
        ~Ball() = default;

        void Update(float deltaTime);

        void ApplyForce(const glm::vec2& force);
        void ApplyImpulse(const glm::vec2& impulse);
        void Displace(const glm::vec2& offset);

        const float GetMass() const {return m_mass;}
        const float GetRadius() const {return m_radius;}

        const glm::vec2& GetPos() const {return m_pos;}
        const glm::vec2& GetVelocity() const {return m_velocity;}
        const glm::vec2& GetAccelerator() const {return m_acceleration;}
        
        const glm::vec4& GetColor() const {return m_color;}
};