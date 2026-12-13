#pragma once

#include "Core/Application.h"
#include "Fluid/Particle.h"
#include "Fluid/SPHSolver.h"

#include <vector>

class FluidApplication: public Application{
    private:
        std::vector<Particle> m_particles;
        SPHSolver m_solver;

        float m_restDensity;

        void ResetParticles(int columns, int rows, int spacing);

    protected:
        void OnInitialize() override;
        void OnUpdate(float deltaTime) override;
        void OnRender() override;
        void OnUI() override;

    public:
        FluidApplication();
        ~FluidApplication() = default;
};