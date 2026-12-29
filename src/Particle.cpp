#include "Particle.h"

/** @brief Initializes particle state with default values. */
Particle::Particle()
{
    m_life = 5.0f;
    m_timeAlive = 0;
    m_fade = 1;
    m_velocity = glm::vec3(0, 0, 0);
    m_pos = glm::vec3(0, 0, 0);
    m_scale = glm::vec3(10, 10, 10);
    m_next = NULL;
    m_prev = NULL;
}

Vertex *Particle::getVertices()
{
    return m_finalVertices;
}

/**
 * updates all vertices related to the particle
 * @param viewMatrix the view matrix of the camera to construct billboard from
 * */
void Particle::calcVertices(const glm::mat4 &viewMatrix)
{
    glm::mat4 rot = glm::mat4(
        glm::vec4(viewMatrix[0].x, viewMatrix[0].y, viewMatrix[0].z, 0),
        glm::vec4(viewMatrix[1].x, viewMatrix[1].y, viewMatrix[1].z, 0),
        glm::vec4(viewMatrix[2].x, viewMatrix[2].y, viewMatrix[2].z, 0),
        glm::vec4(0, 0, 0, 1));

    rot = glm::transpose(rot);

    rot = glm::rotate(glm::mat4(1.0f), DEG_TO_RAD(m_rotation.x), glm::vec3(1.0f, 0.0f, 0.0f)) * rot;
    rot = glm::rotate(glm::mat4(1.0f), DEG_TO_RAD(m_rotation.y), glm::vec3(0.0f, 1.0f, 0.0f)) * rot;
    rot = glm::rotate(glm::mat4(1.0f), DEG_TO_RAD(m_rotation.z), glm::vec3(0.0f, 0.0f, 1.0f)) * rot;

    glm::vec4 vector = glm::translate(m_pos) * glm::scale(m_scale) * rot * glm::vec4(m_vertices[0].m_x, m_vertices[0].m_y, m_vertices[0].m_z, 1);
    m_finalVertices[0].m_x = vector.x;
    m_finalVertices[0].m_y = vector.y;
    m_finalVertices[0].m_z = vector.z;
    m_finalVertices[0].m_r = static_cast<unsigned char>(m_color.x);
    m_finalVertices[0].m_g = static_cast<unsigned char>(m_color.y);
    m_finalVertices[0].m_b = static_cast<unsigned char>(m_color.z);
    m_finalVertices[0].m_a = static_cast<unsigned char>(m_fade);

    vector = glm::translate(m_pos) * glm::scale(m_scale) * rot * glm::vec4(m_vertices[1].m_x, m_vertices[1].m_y, m_vertices[1].m_z, 1);
    m_finalVertices[1].m_x = vector.x;
    m_finalVertices[1].m_y = vector.y;
    m_finalVertices[1].m_z = vector.z;
    m_finalVertices[1].m_r = static_cast<unsigned char>(m_color.x);
    m_finalVertices[1].m_g = static_cast<unsigned char>(m_color.y);
    m_finalVertices[1].m_b = static_cast<unsigned char>(m_color.z);
    m_finalVertices[1].m_a = static_cast<unsigned char>(m_fade);

    vector = glm::translate(m_pos) * glm::scale(m_scale) * rot * glm::vec4(m_vertices[2].m_x, m_vertices[2].m_y, m_vertices[2].m_z, 1);
    m_finalVertices[2].m_x = vector.x;
    m_finalVertices[2].m_y = vector.y;
    m_finalVertices[2].m_z = vector.z;
    m_finalVertices[2].m_r = static_cast<unsigned char>(m_color.x);
    m_finalVertices[2].m_g = static_cast<unsigned char>(m_color.y);
    m_finalVertices[2].m_b = static_cast<unsigned char>(m_color.z);
    m_finalVertices[2].m_a = static_cast<unsigned char>(m_fade);

    vector = glm::translate(m_pos) * glm::scale(m_scale) * rot * glm::vec4(m_vertices[3].m_x, m_vertices[3].m_y, m_vertices[3].m_z, 1);
    m_finalVertices[3].m_x = vector.x;
    m_finalVertices[3].m_y = vector.y;
    m_finalVertices[3].m_z = vector.z;
    m_finalVertices[3].m_r = static_cast<unsigned char>(m_color.x);
    m_finalVertices[3].m_g = static_cast<unsigned char>(m_color.y);
    m_finalVertices[3].m_b = static_cast<unsigned char>(m_color.z);
    m_finalVertices[3].m_a = static_cast<unsigned char>(m_fade);

    vector = glm::translate(m_pos) * glm::scale(m_scale) * rot * glm::vec4(m_vertices[4].m_x, m_vertices[4].m_y, m_vertices[4].m_z, 1);
    m_finalVertices[4].m_x = vector.x;
    m_finalVertices[4].m_y = vector.y;
    m_finalVertices[4].m_z = vector.z;
    m_finalVertices[4].m_r = static_cast<unsigned char>(m_color.x);
    m_finalVertices[4].m_g = static_cast<unsigned char>(m_color.y);
    m_finalVertices[4].m_b = static_cast<unsigned char>(m_color.z);
    m_finalVertices[4].m_a = static_cast<unsigned char>(m_fade);

    vector = glm::translate(m_pos) * glm::scale(m_scale) * rot * glm::vec4(m_vertices[5].m_x, m_vertices[5].m_y, m_vertices[5].m_z, 1);
    m_finalVertices[5].m_x = vector.x;
    m_finalVertices[5].m_y = vector.y;
    m_finalVertices[5].m_z = vector.z;
    m_finalVertices[5].m_r = static_cast<unsigned char>(m_color.x);
    m_finalVertices[5].m_g = static_cast<unsigned char>(m_color.y);
    m_finalVertices[5].m_b = static_cast<unsigned char>(m_color.z);
    m_finalVertices[5].m_a = static_cast<unsigned char>(m_fade);
}

void Particle::setPos(const glm::vec3 &inPos)
{
    m_pos = inPos;
}

void Particle::setRotation(const glm::vec3 &inRotion)
{
    m_rotation = inRotion;
}

void Particle::setVelocity(const glm::vec3 &inVelocity)
{
    m_velocity = inVelocity;
}

void Particle::setColor(const glm::vec3 &inColor)
{
    m_color = inColor;
}

void Particle::setScale(const glm::vec3 &inScale)
{
    m_scale = inScale;
}

void Particle::setLife(float inLife)
{
    m_life = inLife;
}

void Particle::setFade(float inFade)
{
    m_fade = inFade;
}

void Particle::resetTimeAlive()
{
    m_timeAlive = 0;
}

glm::vec3 Particle::getScale() const
{
    return m_scale;
}

float Particle::getLife() const
{
    return m_life;
}

unsigned char Particle::getFade() const
{
    return static_cast<unsigned char>(m_fade);
}

float Particle::getTimeAlive() const
{
    return m_timeAlive;
}

glm::vec3 Particle::getVelocity() const
{
    return m_velocity;
}

glm::vec3 Particle::getPos() const
{
    return m_pos;
}

/**
 * @brief Advances the particle and updates its billboard vertices.
 * @param[in] dt Elapsed time in seconds.
 * @param[in] viewMatrix Camera view matrix for billboard orientation.
 */
void Particle::update(float dt, const glm::mat4 &viewMatrix)
{
    m_timeAlive += dt;
    m_pos += m_velocity * dt;
    this->calcVertices(viewMatrix);
}