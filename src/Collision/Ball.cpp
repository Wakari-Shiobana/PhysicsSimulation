#include "Collision/Ball.h"

#include <stdexcept>

Ball::Ball(float mass, float radius, const glm::vec2& pos, const glm::vec2& velocity, const glm::vec4& color):
m_mass(mass), m_radius(radius), m_pos(pos), m_velocity(velocity), m_color(color){
    if(mass <= 0.0f)
        throw std::invalid_argument("Mass must be positive.");

    if(radius <= 0.0f)
        throw std::invalid_argument("Radius must be positive.");
}

void Ball::ApplyForce(const glm::vec2& force){
    m_acceleration += force / m_mass;
}

void Ball::ApplyImpulse(const glm::vec2& impulse){
    m_velocity += impulse / m_mass;
}

void Ball::Displace(const glm::vec2& offset){
    m_pos += offset;
}

void Ball::Update(float deltaTime){
    m_velocity += m_acceleration * deltaTime;
    m_pos += m_velocity * deltaTime;

    // Reset acceleration
    m_acceleration = {0.0f, 0.0f};
}