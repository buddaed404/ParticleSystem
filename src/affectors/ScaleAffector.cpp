#include "ScaleAffector.h"

/**
 * @brief Sets the scale interpolation endpoints.
 * @param[in] inStartSize Initial size.
 * @param[in] inEndSize Final size.
 */
ScaleAffector::ScaleAffector(float inStartSize, float inEndSize)
{
    endSize = inEndSize;
    startSize = inStartSize;
}

/**
 * @brief Sets particle scale based on its age and lifetime.
 * @param[in] dt Unused elapsed-time parameter.
 * @param[in,out] p Particle whose scale is updated.
 */
void ScaleAffector::Apply(float dt, Particle *p)
{
    float timeAlive = p->getTimeAlive();
    float currentSize = 0;
    float sizeDiff = endSize - startSize;

    currentSize = startSize + sizeDiff * (timeAlive / p->getLife());

    p->setScale(glm::vec3(currentSize, currentSize, currentSize));
}