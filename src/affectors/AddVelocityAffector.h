#pragma once
/**
 * @file
 * @brief Affector that adds velocity to particles.
 */
#include "Affector.h"

/** @brief Adds a configured velocity offset to particles each update. */
class AddVelocityAffector : public Affector
{
    public:
    AddVelocityAffector(float, float, float);
    ~AddVelocityAffector() override = default;

    void apply(float dt, Particle &) override;

    private:
    glm::vec3 m_velocityOffset;
};