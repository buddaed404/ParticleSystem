#pragma once
/**
 * @file
 * @brief Particle emitter configuration and runtime management.
 */
#include "tinyxml.h"
#include "affectors/Affector.h"
#include "Particle.h"
#include "../wolf/wolf.h"
#include "resourceDeleters.h"
#include <list>
#include <memory>
#include <vector>

/** @brief Describes whether particles spawn continuously or in bursts. */
enum EmissionMode
{
    kContinuous,
    kBurst
};

/** @brief Defines the shape used to spawn particles. */
enum EmitterType
{
    kPoint,
    kSphere,
    kCircleEdge, //spawns particles on the edge of the circle and leaves middle empty
    kBox
};

/** @brief Defines the particle rendering blend mode. */
enum BlendMode
{
    kAdditive,
    kFade,
    kNone
};

/** @brief Loads, updates, renders, and manages a particle emitter. */
class Emitter
{
public:
    explicit Emitter(const std::string &);
    ~Emitter() = default;

    void init();
    void update(float dt, const glm::mat4 &);
    void render(const glm::mat4 &, const glm::mat4 &);
    void loadXML(const std::string &);

    void setPos(const glm::vec3 &);
    void setRot(const glm::vec3 &);
    void setParticlePos(const glm::vec3 &);

    void spawnParticle();
    void particleKilled(Particle &);
    void removeFromActive(Particle &);
    Particle *getFreeParticle();

private:
    void addToFree(Particle &);
    void addToActive(Particle &);
    void calcBurstTime();
    void updateParticles(float, const glm::mat4 &);

    EmissionMode m_mode = kContinuous;
    EmitterType m_emitterType = kPoint;
    std::vector<Particle> m_particles;

    Particle *m_pFreeListHead = NULL;
    Particle *m_pActiveListHead = NULL;
    Particle *m_pActiveListTail = NULL;
    std::vector<std::unique_ptr<Affector>> m_affectors;
    glm::mat4 m_transform;

    //particle initial properties
    glm::vec3 m_particlePos = glm::vec3(0, 0, 0);
    glm::vec3 m_particleRot = glm::vec3(0, 0, 0);
    glm::vec3 m_color = glm::vec3(1, 0, 0);
    glm::vec3 m_velocity = glm::vec3(0, 0, 0);

    //emitter properties
    glm::vec3 m_emitterPos = glm::vec3(0,0,0);
    glm::vec3 m_emitterRot = glm::vec3(0,0,0);

    std::vector<Vertex> m_vertices;
    
    std::string m_matName, m_texture;

    int m_numParticles = 0;
    int m_numberOfActiveParticles = 0;
    float m_duration; // -1 is infinite

    bool m_randomColor = false, m_randomVelocity = false, m_randomScale = false, m_randomLife = false, m_randomFade = false; // randomization
    
    glm::vec3 m_minVelocity, m_maxVelocity;
    int m_scale = 0, m_minScale = 0, m_maxScale = 0;
    glm::vec3 m_minColor, m_maxColor;
    float m_lifetime = 0.0f;
    int m_minLife = 0, m_maxLife = 0;
    int m_fade = 0, m_minFade = 0, m_maxFade = 0;

    // blending
    BlendMode m_blending = kNone;

    // continouos mode varaibles
    int m_birthRate = 0;
    int m_minBirthRate = 0, m_maxBirthRate = 0;
    float m_toSpawnAccumulator = 0;
    bool m_randomBirthRate = false;

    // burst mode varaibles
    float m_timeToBurst = 0.0f, m_burstTime = 0.0f;
    int m_burstSpawns = 0;
    int m_minBurstTime = 0, m_maxBurstTime = 0, m_minBurstSpawn = 0, m_maxBurstSpawn = 0;
    bool m_randomBurstTime = false, m_randomBurstSpawn = false, m_repeatBurst = false;

    // box emitter varaibles
    float m_boxX = 0.0f, m_boxY = 0.0f, m_boxZ = 0.0f;

    // sphere emitter varaibles
    float m_radius = 0.0f;

    //wolf variables
    std::unique_ptr<wolf::Texture, particle_rendering::detail::TextureDeleter> m_pTextureResource;
    std::unique_ptr<wolf::Material, particle_rendering::detail::MaterialDeleter> m_pMaterial;
    std::unique_ptr<wolf::VertexDeclaration> m_pDecl;
    std::unique_ptr<wolf::VertexBuffer, particle_rendering::detail::BufferDeleter> m_pVertBuffer;
};