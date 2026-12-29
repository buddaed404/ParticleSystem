#pragma once
/**
 * @file
 * @brief Single particle state, geometry, and rendering interface.
 */
#include "../wolf/wolf.h"

/** @brief Stores a particle vertex position, color, and texture coordinates. */
struct Vertex
{
    float m_x, m_y, m_z;
    unsigned char m_r = 255, m_g = 255, m_b = 255, m_a = 255;
    float m_u, m_v;


    Vertex()
    {
    }

    Vertex(float inX, float inY, float inZ, unsigned char inR, unsigned char inG, unsigned char inB, unsigned char inA, float inU, float inV)
    {
        m_x = inX;
        m_y = inY;
        m_z = inZ;
        m_r = inR;
        m_g = inG;
        m_b = inB;
        m_a = inA;
        m_u = inU;
        m_v = inV;
    }
};

/** @brief Represents a particle and updates its rendered geometry over time. */
class Particle
{

public:
    Particle();
    ~Particle() = default;

    void render(const glm::mat4 &, const glm::mat4 &);
    void init();
    void update(float, const glm::mat4 &);

    //setters
    void setPos(const glm::vec3 &);
    void setRotation(const glm::vec3 &);
    void setScale(const glm::vec3 &);
    void setVelocity(const glm::vec3 &);
    void setColor(const glm::vec3 &);
    void setLife(float);
    void setFade(float);
    void resetTimeAlive();
    
    //getters
    float getLife() const;
    float getTimeAlive() const;
    unsigned char getFade() const;
    glm::vec3 getVelocity() const;
    glm::vec3 getScale() const;
    glm::vec3 getPos() const;
    Vertex *getVertices();

    //linked list references
    Particle *m_prev = nullptr;
    Particle *m_next = nullptr;

private:
    void calcVertices(const glm::mat4 &);

    // object space vertices before transformations
    Vertex m_vertices[6] = {
        {-.01f, -.01f, 0.0f, 1, 0, 0, 1, 0.0f, 0.0f}, // bottom left
        {-.01f, .01f, 0.0f, 1, 0, 0, 1, 0.0f, 1.0f},  // top left
        {.01f, -.01f, 0.0f, 1, 0, 0, 1, 1.0f, 0.0f},  // bottom right
        {.01f, -.01f, 0.0f, 1, 0, 0, 1, 1.0f, 0.0f},  // bottom right
        {.01f, .01f, 0.0f, 1, 0, 0, 1, 1.0f, 1.0f},   // top right
        {-.01f, .01f, 0.0f, 1, 0, 0, 1, 0.0f, 1.0f}   // top left
    };

    // object space vertices after transformations
    Vertex m_finalVertices[6] = {
        {-.01f, -.01f, 0.0f, 1, 0, 0, 1, 0.0f, 0.0f}, // bottom left
        {-.01f, .01f, 0.0f, 1, 0, 0, 1, 0.0f, 1.0f},  // top left
        {.01f, -.01f, 0.0f, 1, 0, 0, 1, 1.0f, 0.0f},  // bottom right
        {.01f, -.01f, 0.0f, 1, 0, 0, 1, 1.0f, 0.0f},  // bottom right
        {.01f, .01f, 0.0f, 1, 0, 0, 1, 1.0f, 1.0f},   // top right
        {-.01f, .01f, 0.0f, 1, 0, 0, 1, 0.0f, 1.0f}   // top left
    };

    glm::vec3 m_pos = glm::vec3(0, 0, 0);
    glm::vec3 m_rotation = glm::vec3(0, 0, 0);
    glm::vec3 m_scale = glm::vec3(10, 10, 10);
    glm::vec3 m_color = glm::vec3(1, 0, 0);
    glm::vec3 m_velocity = glm::vec3(0, 0, 0);

    float m_life = 5.0f;
    float m_timeAlive = 0.0f;
    float m_fade = 1.0f;
};