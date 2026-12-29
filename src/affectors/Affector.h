#pragma once
/**
 * @file
 * @brief Base interface for particle behavior modifiers.
 */
#include "../Particle.h"

/** @brief Applies a behavior change to particles over time. */
class Affector
{
    public:
    Affector(){}

    virtual ~Affector() = default;

    /**
     * @brief Applies the affector to a particle.
     * @param[in] dt Elapsed seconds.
     */
    virtual void apply(float dt, Particle &) = 0;
};