#include "FadeAffector.h"

/**
 * @brief Sets the fade interpolation endpoints.
 * @param[in] inStartFade Initial fade value.
 * @param[in] inEndFade Final fade value.
 */
FadeAffector::FadeAffector(unsigned char inStartFade, unsigned char inEndFade)
{
    startFade = inStartFade;
    endFade = inEndFade;
}

/**
 * @brief Sets particle fade based on its age and lifetime.
 * @param[in] dt Unused elapsed-time parameter.
 * @param[in,out] p Particle whose fade is updated.
 */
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