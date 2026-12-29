#pragma once
/**
 * @file
 * @brief Affector that changes particle fade over time.
 */
#include "Affector.h"

/** @brief Interpolates particle fade from a start to an end value. */
class FadeAffector : public Affector
{
    public:
    FadeAffector(unsigned char, unsigned char);
    ~FadeAffector() override = default;

    void Apply(float dt, Particle *) override;

    unsigned char startFade = 0, endFade = 0;
};