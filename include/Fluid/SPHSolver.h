#pragma once

#include "Fluid/Particle.h"

#include <vector>

class SPHSolver{
    public:
        void ComputeDensity(std::vector<Particle>& particles, float smoothingLength) const;
        float ComputeInitialRestDensity(std::vector<Particle>& particles, float smoothingLength) const;
        void ComputePressure(std::vector<Particle>& particles, float restDensity, float soundSpeed, float gamma) const;

        void ComputePressureForce(std::vector<Particle>& particles, float smoothingLength) const;
        void ComputeViscosityForce(std::vector<Particle>& particles, float smoothingLength, float viscosity) const;
        void ComputeSurfaceTensionForce(std::vector<Particle>& particles, float smoothingLength, float surfaceTension, float restDensity) const;

        void ComputeForces(std::vector<Particle>& particles, float smoothingLength, float viscosity, float surfaceTension, const glm::vec2& gravity, float restDensity) const;

        void Integrate(std::vector<Particle>& particles, float deltaTime) const;

        // Keep every particle inside [minX, maxX] x [minY, maxY], reflecting the velocity on impact.
        void ApplyBoundaries(std::vector<Particle>& particles, float minX, float maxX, float minY, float maxY, float restitution) const;
};
