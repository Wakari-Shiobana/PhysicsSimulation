#pragma once

#include "Core/Application.h"
#include "Collision/Ball.h"
#include "Collision/CollisionConfig.h"

#include <vector>

class CollisionApplication: public Application{
    private:
        std::vector<Ball> m_balls;

        float m_ballRestitution = CollisionConfig::Physics::DefaultBallRestitution;
        float m_wallRestitution = CollisionConfig::Physics::DefaultWallRestitution;

        void ResetBalls(int count);

    protected:
        void OnInitialize() override;
        void OnUpdate(float deltaTime) override;
        void OnRender() override;
        void OnUI() override;

    public:
        CollisionApplication();
        ~CollisionApplication() = default;
};