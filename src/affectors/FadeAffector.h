#pragma once
#include "Affector.h"

class FadeAffector : public Affector
{
    public:
    FadeAffector(unsigned char, unsigned char);
    ~FadeAffector() override = default;

    void Apply(float dt, Particle *) override;

    unsigned char startFade = 0, endFade = 0;
};