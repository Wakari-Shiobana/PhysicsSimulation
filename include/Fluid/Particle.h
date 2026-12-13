#pragma once

#include <glm/vec2.hpp>

struct Particle{
    glm::vec2 m_pos;
    glm::vec2 m_velocity;
    glm::vec2 m_force;

    float m_mass;
    float m_density;
    float m_pressure;
};