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
    Continuous,
    Burst
};

/** @brief Defines the shape used to spawn particles. */
enum Type
{
    Point,
    Sphere,
    CircleEdge, //spawns particles on the edge of the circle and leaves middle empty
    Box
};

/** @brief Defines the particle rendering blend mode. */
enum BlendMode
{
    Additive,
    Fade,
    None
};

/** @brief Loads, updates, renders, and manages a particle emitter. */
class Emitter
{
public:
    Emitter(const std::string &);
    ~Emitter() = default;

    void init();
    void update(float dt, const glm::mat4 &);
    void render(const glm::mat4 &, const glm::mat4 &);
    void loadXML(const std::string &);

    void setPos(const glm::vec3 &);
    void setRot(const glm::vec3 &);
    void setParticlePos(const glm::vec3 &);

    void spawnParticle();
    void particleKilled(Particle *);
    void removeFromActive(Particle *);
    Particle *getFreeParticle();

private:
    void _addToFree(Particle *);
    void _addToActive(Particle *);
    void _calcBurstTime();
    void _updateParticles(float, const glm::mat4 &);

    EmissionMode mode = Continuous;
    Type emitterType = Point;
    std::vector<Particle> pParticles;

    Particle *freeListHead = NULL;
    Particle *activeListHead = NULL;
    Particle *activeListTail = NULL;
    std::vector<std::unique_ptr<Affector>> affectors;
    glm::mat4 transform;

    //particle initial properties
    glm::vec3 particlePos = glm::vec3(0, 0, 0);
    glm::vec3 particleRot = glm::vec3(0, 0, 0);
    glm::vec3 color = glm::vec3(1, 0, 0);
    glm::vec3 velocity = glm::vec3(0, 0, 0);

    //emitter properties
    glm::vec3 emitterPos = glm::vec3(0,0,0);
    glm::vec3 emitterRot = glm::vec3(0,0,0);

    std::vector<Vertex> vertices;
    
    std::string matName, texture;

    int NUMPARTICLES = 0;
    int numberOfActiveParticles = 0;
    float duration; // -1 is infinite

    bool randomColor = false, randomVelocity = false, randomScale = false, randomLife = false, randomFade = false; // randomization
    
    glm::vec3 minVelocity, maxVelocity;                           
    int scale = 0, minScale = 0, maxScale = 0;                         
    glm::vec3 minColor, maxColor;
    float lifetime = 0.0f;
    int minLife = 0, maxLife = 0;
    int fade = 0, minFade = 0, maxFade = 0;

    // blending
    BlendMode blending = None;

    // continouos mode varaibles
    int birthRate = 0;
    int minBirthRate = 0, maxBirthRate = 0;
    float toSpawnAccumulator = 0;
    bool randomBirthRate = false;

    // burst mode varaibles
    float timeToBurst = 0.0f, burstTime = 0.0f;
    int burstSpawns = 0;
    int minBurstTime = 0, maxBurstTime = 0, minBurstSpawn = 0, maxBurstSpawn = 0;
    bool randomBurstTime = false, randomBurstSpawn = false, repeatBurst = false;

    // box emitter varaibles
    float boxX = 0.0f, boxY = 0.0f, boxZ = 0.0f;

    // sphere emitter varaibles
    float radius = 0.0f;

    //wolf variables
    std::unique_ptr<wolf::Texture, particle_rendering::detail::TextureDeleter> textureResource;
    std::unique_ptr<wolf::Material, particle_rendering::detail::MaterialDeleter> material;
    std::unique_ptr<wolf::VertexDeclaration> decl;
    std::unique_ptr<wolf::VertexBuffer, particle_rendering::detail::BufferDeleter> vertBuffer;
};