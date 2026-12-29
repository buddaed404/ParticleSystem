#include "ScaleAffector.h"

/**
 * @brief Sets the scale interpolation endpoints.
 * @param[in] inStartSize Initial size.
 * @param[in] inEndSize Final size.
 */
ScaleAffector::ScaleAffector(float inStartSize, float inEndSize)
{
    m_endSize = inEndSize;
    m_startSize = inStartSize;
}

/**
 * @brief Sets particle scale based on its age and lifetime.
 * @param[in] dt Unused elapsed-time parameter.
 * @param[in,out] p Particle whose scale is updated.
 */
void ScaleAffector::apply(float dt, Particle &particle)
{
    float timeAlive = particle.getTimeAlive();
    float currentSize = 0;
    float sizeDiff = m_endSize - m_startSize;

    currentSize = m_startSize + sizeDiff * (timeAlive / particle.getLife());

    particle.setScale(glm::vec3(currentSize, currentSize, currentSize));
}