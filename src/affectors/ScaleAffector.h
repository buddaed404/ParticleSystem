#pragma once
#include "Affector.h"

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