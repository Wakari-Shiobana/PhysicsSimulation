#include "Fluid/SPHSolver.h"
#include "Fluid/Kernel.h"
#include "Fluid/FluidConfig.h"

#include <glm/geometric.hpp>

#include <algorithm>
#include <cmath>

void SPHSolver::ComputeDensity(std::vector<Particle>& particles, float smoothingLength) const{
    for(Particle& particle : particles){
        particle.m_density = 0.0f;

        for(const Particle& neighbor : particles){
            const glm::vec2 displacement = particle.m_pos - neighbor.m_pos;
            const float distanceSquared = glm::dot(displacement, displacement);
            const float weight = SPHKernel::Poly6(distanceSquared, smoothingLength);
            particle.m_density += neighbor.m_mass * weight;
        }
    }
}

float SPHSolver::ComputeInitialRestDensity(std::vector<Particle>& particles, float smoothingLength) const{
    ComputeDensity(particles, smoothingLength);

    float maxDensity = 0.0f;
    for(const Particle& particle : particles)
        maxDensity = std::max(maxDensity, particle.m_density);

    return maxDensity;
}

void SPHSolver::ComputePressure(std::vector<Particle>& particles, float restDensity, float soundSpeed, float gamma) const{
    float coefficient = restDensity * soundSpeed * soundSpeed / gamma;

    for(Particle& particle : particles){
        const float densityRatio = particle.m_density / restDensity;
        particle.m_pressure = coefficient * (static_cast<float>(std::pow(densityRatio, gamma)) - 1.0f);

        particle.m_pressure = std::max(particle.m_pressure, 0.0f);
    }
}

void SPHSolver::ComputePressureForce(std::vector<Particle>& particles, float smoothingLength) const{
    const float h2 = smoothingLength * smoothingLength;
    const float minDistanceSquared = FluidConfig::Numerical::MinDistanceRatio * FluidConfig::Numerical::MinDistanceRatio * h2;

    for(std::size_t i = 0; i < particles.size(); i++){
        Particle& particle = particles[i];

        if(particle.m_density <= 0.0f)
            continue;

        for(std::size_t j = 0; j < particles.size(); j++){
            if(i == j)
                continue;

            const Particle& neighbor = particles[j];

            if(neighbor.m_density <= 0.0f)
                continue;

            const glm::vec2 displacement = particle.m_pos - neighbor.m_pos;
            const float distanceSquared = glm::dot(displacement, displacement);

            if(distanceSquared >= h2 || distanceSquared < minDistanceSquared)
                continue;

            const glm::vec2 gradient = SPHKernel::SpikyGradient(displacement, smoothingLength);

            const float pressureTerm = particle.m_pressure / (particle.m_density * particle.m_density) + neighbor.m_pressure / (neighbor.m_density * neighbor.m_density);

            particle.m_force -= neighbor.m_mass * pressureTerm * gradient;
        }
    }
}

void SPHSolver::ComputeViscosityForce(std::vector<Particle>& particles, float smoothingLength, float viscosity) const{
    const float minDistance = FluidConfig::Numerical::MinDistanceRatio * smoothingLength;

    for(std::size_t i = 0; i < particles.size(); i++){
        Particle& particle = particles[i];

        if(particle.m_density <= 0.0f)
            continue;

        glm::vec2 viscosityForce(0.0f);

        for(std::size_t j = 0; j < particles.size(); j++){
            if(i == j)
                continue;

            Particle& neighbor = particles[j];

            if(neighbor.m_density <= 0.0f)
                continue;

            const glm::vec2 displacement = particle.m_pos - neighbor.m_pos;
            const float distanceSquared = glm::dot(displacement, displacement);
            const float distance = std::sqrt(distanceSquared);

            if(distance < minDistance || distance >= smoothingLength)
                continue;

            const float laplacian = SPHKernel::ViscosityLaplacian(distance, smoothingLength);

            viscosityForce += neighbor.m_mass / neighbor.m_density * (neighbor.m_velocity - particle.m_velocity) * laplacian; 
        }

        particle.m_force += viscosity * viscosityForce;
    }
}

void SPHSolver::ComputeSurfaceTensionForce(std::vector<Particle>& particles, float smoothingLength, float surfaceTension, float restDensity) const{
    const std::size_t count = particles.size();
    if(count == 0)
        return;

    const float h2 = smoothingLength * smoothingLength;
    const float minDistanceSquared = FluidConfig::Numerical::MinDistanceRatio * FluidConfig::Numerical::MinDistanceRatio * h2;
    const float densityFloor = std::max(restDensity * FluidConfig::Numerical::DensityFloorRatio, FluidConfig::Numerical::DensityFloorMinimum);
    const float maxCurvature = 1.0f / smoothingLength;

    // Compute color field gradient and surface normal
    std::vector<glm::vec2> colorGradient(count, glm::vec2(0.0f));
    std::vector<glm::vec2> normal(count, glm::vec2(0.0f));
    std::vector<bool>       isSurface(count, false);

    for(std::size_t i = 0; i < count; i++){
        const Particle& particle = particles[i];

        if(particle.m_density <= 0.0f)
            continue;

        for(std::size_t j = 0; j < count; j++){
            if(i == j)
                continue;

            const Particle& neighbor = particles[j];

            if(neighbor.m_density <= 0.0f)
                continue;

            const glm::vec2 displacement = particle.m_pos - neighbor.m_pos;
            const float distanceSquared = glm::dot(displacement, displacement);

            if(distanceSquared >= h2 || distanceSquared < minDistanceSquared)
                continue;

            const glm::vec2 gradient = SPHKernel::SpikyGradient(displacement, smoothingLength);
            const float volume = neighbor.m_mass / std::max(neighbor.m_density, densityFloor);

            colorGradient[i] += volume * gradient;
        }

        const float gradientLength = glm::length(colorGradient[i]);
        if(gradientLength > FluidConfig::Numerical::MinGradientLength){
            normal[i] = colorGradient[i] / gradientLength;
            isSurface[i] = true;
        }
        else{
            // Bulk particle: no well defined normal, so it takes no part in surface tension.
            colorGradient[i] = glm::vec2(0.0f);
        }
    }

    // Compute curvature
    std::vector<float> curvature(count, 0.0f);

    for(std::size_t i = 0; i < count; i++){
        if(! isSurface[i])
            continue;

        const Particle& particle = particles[i];

        for(std::size_t j = 0; j < count; j++){
            if(i == j || ! isSurface[j])
                continue;

            const Particle& neighbor = particles[j];

            if(neighbor.m_density <= 0.0f)
                continue;

            const glm::vec2 displacement = particle.m_pos - neighbor.m_pos;
            const float distanceSquared = glm::dot(displacement, displacement);

            if(distanceSquared >= h2 || distanceSquared < minDistanceSquared)
                continue;

            const glm::vec2 gradient = SPHKernel::SpikyGradient(displacement, smoothingLength);
            const float volume = neighbor.m_mass / std::max(neighbor.m_density, densityFloor);

            curvature[i] -= volume * glm::dot(normal[j] - normal[i], gradient);
        }

        curvature[i] = std::clamp(curvature[i], -maxCurvature, maxCurvature);
    }

    // Compute surface tension force
    for(std::size_t i = 0; i < count; i++){
        Particle& particle = particles[i];

        if(particle.m_density <= 0.0f || ! isSurface[i])
            continue;

        const float volume = particle.m_mass / std::max(particle.m_density, densityFloor);

        particle.m_force += volume * surfaceTension * curvature[i] * colorGradient[i];
    }
}

void SPHSolver::ComputeForces(std::vector<Particle>& particles, float smoothingLength, float viscosity, float surfaceTension, const glm::vec2& gravity, float restDensity) const{
    for(Particle& particle : particles)
        particle.m_force = glm::vec2(0.0f);

    ComputePressureForce(particles, smoothingLength);
    ComputeViscosityForce(particles, smoothingLength, viscosity);
    ComputeSurfaceTensionForce(particles, smoothingLength, surfaceTension, restDensity);

    for(Particle& particle : particles){
        particle.m_force += particle.m_mass * gravity;

        const float forceMagnitude = glm::length(particle.m_force);
        if(forceMagnitude > FluidConfig::Numerical::MaxForceMagnitude)
            particle.m_force *= FluidConfig::Numerical::MaxForceMagnitude / forceMagnitude;
    }
}

void SPHSolver::Integrate(std::vector<Particle>& particles, float deltaTime) const{
    for(Particle& particle : particles){
        if(particle.m_mass <= 0.0f)
            continue;

        const glm::vec2 acceleration = particle.m_force / particle.m_mass;

        particle.m_velocity += acceleration * deltaTime;

        const float speed = glm::length(particle.m_velocity);
        if(speed > FluidConfig::Numerical::MaxSpeed)
            particle.m_velocity *= FluidConfig::Numerical::MaxSpeed / speed;

        particle.m_pos += particle.m_velocity * deltaTime;
    }
}

void SPHSolver::ApplyBoundaries(std::vector<Particle>& particles, float minX, float maxX, float minY, float maxY, float restitution) const{
    for(Particle& particle : particles){
        if(particle.m_pos.x < minX){
            particle.m_pos.x = minX;
            if(particle.m_velocity.x < 0.0f)
                particle.m_velocity.x = -restitution * particle.m_velocity.x;
            particle.m_velocity.y *= FluidConfig::Physics::WallFriction;
        }
        else if(particle.m_pos.x > maxX){
            particle.m_pos.x = maxX;
            if(particle.m_velocity.x > 0.0f)
                particle.m_velocity.x = -restitution * particle.m_velocity.x;
            particle.m_velocity.y *= FluidConfig::Physics::WallFriction;
        }

        if(particle.m_pos.y < minY){
            particle.m_pos.y = minY;
            if(particle.m_velocity.y < 0.0f)
                particle.m_velocity.y = -restitution * particle.m_velocity.y;
            particle.m_velocity.x *= FluidConfig::Physics::WallFriction;
        }
        else if(particle.m_pos.y > maxY){
            particle.m_pos.y = maxY;
            if(particle.m_velocity.y > 0.0f)
                particle.m_velocity.y = -restitution * particle.m_velocity.y;
            particle.m_velocity.x *= FluidConfig::Physics::WallFriction;
        }
    }
}
