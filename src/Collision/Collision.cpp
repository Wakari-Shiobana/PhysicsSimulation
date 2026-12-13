#include "Collision/Ball.h"
#include "Collision/Collision.h"

#include <glm/geometric.hpp>
#include <cmath>

void ResolveBallCollision(Ball& a, Ball& b, float restitution, float threshold, float percent, float slop){
    glm::vec2 displacement = b.GetPos() - a.GetPos();
    float distanceSquared = glm::dot(displacement, displacement);
    float radiusSum = a.GetRadius() + b.GetRadius();

    if(distanceSquared >= radiusSum * radiusSum)
        return;

    float distance = std::sqrt(distanceSquared);
    glm::vec2 norm = distance > 1e-6 ? displacement / distance : glm::vec2(1.0f, 0.0f);
    glm::vec2 relativeVelocity = b.GetVelocity() - a.GetVelocity();
    float velocityAlongNorm = glm::dot(relativeVelocity, norm);

    float invMassA = 1.0f / a.GetMass();
    float invMassB = 1.0f / b.GetMass();

    float effectiveRestitution = std::abs(velocityAlongNorm) < threshold ? 0.0f : restitution;

    if(velocityAlongNorm < 0.0f){
        glm::vec2 impulse = -(1.0f + effectiveRestitution) * velocityAlongNorm / (invMassA + invMassB) * norm;
        a.ApplyImpulse(-impulse);
        b.ApplyImpulse(impulse);
    }

    float penetration = radiusSum - distance;
    float correctionMagnitude = percent * std::max(penetration - slop, 0.0f);
    glm::vec2 correction = correctionMagnitude / (invMassA + invMassB) * norm;

    a.Displace(-invMassA * correction);
    b.Displace(invMassB * correction);
}

void ResolveWallCollision(Ball& ball, float x_min, float x_max, float y_min, float y_max, float restitution){  
    float mass = ball.GetMass();
    float radius = ball.GetRadius();

    glm::vec2 pos = ball.GetPos();
    glm::vec2 velocity = ball.GetVelocity();

    if(pos.x < x_min + radius){
        ball.Displace({x_min + radius - pos.x, 0.0f});
        if(velocity.x < 0.0f)
            ball.ApplyImpulse({-(1.0f + restitution) * mass * velocity.x, 0.0f});
    }
    else if(pos.x > x_max - radius){
        ball.Displace({x_max - radius - pos.x, 0.0f});
        if(velocity.x > 0.0f)
            ball.ApplyImpulse({-(1.0f + restitution) * mass * velocity.x, 0.0f});
    }

    pos = ball.GetPos();
    velocity = ball.GetVelocity();

    if(pos.y < y_min + radius){
        ball.Displace({0.0f, y_min + radius - pos.y});
        if(velocity.y < 0.0f)
            ball.ApplyImpulse({0.0f, -(1.0f + restitution) * mass * velocity.y});
    }
    else if(pos.y > y_max - radius){
        ball.Displace({0.0f, y_max - radius - pos.y});
        if(velocity.y > 0.0f)
            ball.ApplyImpulse({0.0f, -(1.0f + restitution) * mass * velocity.y});
    }
}