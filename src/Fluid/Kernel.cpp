#include "Fluid/Kernel.h"
#include "Fluid/FluidConfig.h"

#include <glm/geometric.hpp>

#include <numbers>
#include <cmath>

namespace SPHKernel{
    float Poly6(float distanceSquared, float smoothingLength){
        if(smoothingLength <= 0.0f)
            return 0.0f;

        const float h2 = smoothingLength * smoothingLength;

        if(distanceSquared >= h2)
            return 0.0f;

        const float diff = h2 - distanceSquared;
        const float h8 = h2 * h2 * h2 * h2;
        const float coefficient = FluidConfig::Kernel::Poly6Factor / (std::numbers::pi_v<float> * h8);

        return coefficient * diff * diff * diff;
    }

    glm::vec2 SpikyGradient(const glm::vec2& displacement, float smoothingLength){
        if(smoothingLength <= 0.0f)
            return glm::vec2(0.0f);

        const float distanceSquared = glm::dot(displacement, displacement);
        if(distanceSquared <= 0.0f || distanceSquared >= smoothingLength * smoothingLength)
            return glm::vec2(0.0f);
        const float distance = std::sqrt(distanceSquared);

        const float h5 = smoothingLength * smoothingLength * smoothingLength * smoothingLength * smoothingLength;
        const float diff = smoothingLength - distance;
        const float coefficient = -FluidConfig::Kernel::SpikyGradientFactor / (std::numbers::pi_v<float> * h5) * diff * diff / distance;

        return coefficient * displacement;
    }

    float ViscosityLaplacian(float distance, float smoothingLength){
        if(smoothingLength <= 0.0f || distance < 0.0f || distance >= smoothingLength)
            return 0.0f;

        const float h5 = smoothingLength * smoothingLength * smoothingLength * smoothingLength * smoothingLength;

        return FluidConfig::Kernel::ViscosityLaplacianFactor / (std::numbers::pi_v<float> * h5) * (1.0f - distance / smoothingLength);
    }
}