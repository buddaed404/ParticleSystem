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

    void apply(float dt, Particle &) override;

    unsigned char m_startFade = 0, m_endFade = 0;
};