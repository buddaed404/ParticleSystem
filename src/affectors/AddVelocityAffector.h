#pragma once
#include "Affector.h"

class AddVelocityAffector : public Affector
{
    public:
    AddVelocityAffector(float, float, float);
    ~AddVelocityAffector() override = default;

    void Apply(float dt, Particle *) override;

    private:
    glm::vec3 velocityOffset;
};