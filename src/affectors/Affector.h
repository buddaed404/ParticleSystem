#pragma once
#include "../Particle.h"

class Affector
{
    public:
    Affector(){}

    virtual ~Affector() = default;

    virtual void Apply(float dt, Particle*) = 0;
};