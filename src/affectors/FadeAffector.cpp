#include "FadeAffector.h"

FadeAffector::FadeAffector(unsigned char inStartFade, unsigned char inEndFade)
{
    startFade = inStartFade;
    endFade = inEndFade;
}

void FadeAffector::Apply(float dt, Particle *p)
{
    float currentFade = static_cast<float>(p->getFade());
    float timeAlive = p->getTimeAlive();
    float fadeDiff = static_cast<float>(endFade) - static_cast<float>(startFade);

    currentFade = startFade + (fadeDiff * (timeAlive / p->getLife()));

    if (currentFade < 0)
    {
        currentFade = 0;
    }

    p->setFade(currentFade);
}