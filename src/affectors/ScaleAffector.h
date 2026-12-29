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

    void apply(float dt, Particle &) override;

private:
    float m_endSize = 0.0f;
    float m_startSize = 0.0f;
};