#include "AddVelocityAffector.h"

/**
 * @brief Sets the velocity offset components.
 * @param[in] x X velocity offset.
 * @param[in] y Y velocity offset.
 * @param[in] z Z velocity offset.
 */
AddVelocityAffector::AddVelocityAffector(float x, float y, float z)
{
    m_velocityOffset = glm::vec3(x,y,z);
}

/**
 * @brief Applies the time-scaled velocity offset to a particle.
 * @param[in] dt Elapsed time in seconds.
 * @param[in,out] p Particle whose velocity is updated.
 */
void AddVelocityAffector::apply(float dt, Particle &particle)
{
    glm::vec3 velocity = particle.getVelocity();
    velocity += m_velocityOffset*dt;
    particle.setVelocity(velocity);
}