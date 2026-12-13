#pragma once

#include <glm/vec2.hpp>

namespace SPHKernel{
    float Poly6(float distanceSquared, float smoothingLength);
    glm::vec2 SpikyGradient(const glm::vec2& displacement, float smoothingLength);
    float ViscosityLaplacian(float distance, float smoothingLength);
}