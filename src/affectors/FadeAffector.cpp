#include "FadeAffector.h"

/**
 * @brief Sets the fade interpolation endpoints.
 * @param[in] inStartFade Initial fade value.
 * @param[in] inEndFade Final fade value.
 */
FadeAffector::FadeAffector(unsigned char inStartFade, unsigned char inEndFade)
{
    m_startFade = inStartFade;
    m_endFade = inEndFade;
}

/**
 * @brief Sets particle fade based on its age and lifetime.
 * @param[in] dt Unused elapsed-time parameter.
 * @param[in,out] p Particle whose fade is updated.
 */
void FadeAffector::apply(float dt, Particle &particle)
{
    float currentFade = static_cast<float>(particle.getFade());
    float timeAlive = particle.getTimeAlive();
    float fadeDiff = static_cast<float>(m_endFade) - static_cast<float>(m_startFade);

    currentFade = m_startFade + (fadeDiff * (timeAlive / particle.getLife()));

    if (currentFade < 0)
    {
        currentFade = 0;
    }

    particle.setFade(currentFade);
}