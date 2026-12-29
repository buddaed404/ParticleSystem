#pragma once
/**
 * @file
 * @brief Affector that changes particle scale over time.
 */
#include "Affector.h"

/** @brief Interpolates particle scale from a start to an end size. */
class ScaleAffector : public Affector
{
public:
    ScaleAffector(float, float);
    ~ScaleAffector() override = default;

    void Apply(float dt, Particle *) override;

private:
    float endSize = 0.0f;
    float startSize = 0.0f;
};