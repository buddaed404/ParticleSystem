#include "Emitter.h"
#include "affectors/ScaleAffector.h"
#include "affectors/FadeAffector.h"
#include "affectors/AddVelocityAffector.h"
#include <iostream>

#define RAND_RANGE(X, Y) ((X) + (rand() % ((Y) + abs(X))))

/**
 * @brief Loads emitter settings and initializes its particles and resources.
 * @param[in] file Emitter XML file path.
 */
Emitter::Emitter(const std::string &file)
{
    this->loadXML(file);

    m_vertices.resize(6 * m_numParticles);

    m_transform = glm::mat4(1);

    if (m_mode == kBurst)
    {
        this->calcBurstTime();
    }

    // init all particles and place them in free list
    m_particles.resize(m_numParticles);
    for (int i = 0; i < m_numParticles; i++)
    {
        addToFree(m_particles[i]);
        m_particles[i].setRotation(m_particleRot);
    }

    this->init();
}

/** @brief Creates the emitter's vertex and material resources. */
void Emitter::init()
{
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    m_pVertBuffer.reset(wolf::BufferManager::CreateVertexBuffer(m_vertices.data(), sizeof(Vertex) * m_numParticles * 6));
    m_pDecl = std::make_unique<wolf::VertexDeclaration>();
    m_pDecl->Begin();
    m_pDecl->AppendAttribute(wolf::AT_Position, 3, wolf::CT_Float);
    m_pDecl->AppendAttribute(wolf::AT_Color, 4, wolf::CT_UByte);
    m_pDecl->AppendAttribute(wolf::AT_TexCoord1, 2, wolf::CT_Float);
    m_pDecl->SetVertexBuffer(m_pVertBuffer.get());
    m_pDecl->End();

    m_pMaterial.reset(wolf::MaterialManager::CreateMaterial(m_matName));
    m_pMaterial->SetProgram("data/particle.vsh", "data/particle.fsh");
    m_pMaterial->SetDepthTest(true);
    m_pMaterial->SetDepthFunc(wolf::DF_LessEqual);
    m_pMaterial->SetDepthWrite(false);

    if (m_blending == kAdditive)
    {
        m_pMaterial->SetBlend(true);
        m_pMaterial->SetBlendMode(wolf::BM_SrcAlpha, wolf::BM_DstAlpha);
    }
    else if (m_blending == kFade)
    {
        m_pMaterial->SetBlend(true);
        m_pMaterial->SetBlendMode(wolf::BM_SrcAlpha, wolf::BM_OneMinusSrcAlpha);
    }

    m_pTextureResource.reset(wolf::TextureManager::CreateTexture(m_texture));
    m_pMaterial->SetTexture("tex", m_pTextureResource.get());
}

void Emitter::addToFree(Particle &particle)
{
    if (m_pFreeListHead == NULL) // first insertion check
    {
        m_pFreeListHead = &particle;
    }
    else
    {
        particle.m_next = m_pFreeListHead;
        particle.m_prev = NULL;
        m_pFreeListHead->m_prev = &particle;
        m_pFreeListHead = &particle; // update head
    }
}

void Emitter::setPos(const glm::vec3 &inPos)
{
    m_emitterPos = inPos;
}

void Emitter::setParticlePos(const glm::vec3 &inPos)
{
    m_particlePos = inPos;
}

void Emitter::setRot(const glm::vec3 &inRot)
{
    m_emitterRot = inRot;
}

/**
 * spawns a particle by removing a particle from the free list and adding it to the empty list
 * also responsible for assigning particles initial values
 * */
void Emitter::spawnParticle()
{
    Particle *particle = getFreeParticle();
    addToActive(*particle);

    // default shape
    if (m_emitterType == kPoint)
    {
        particle->setPos(m_particlePos);
    }
    // render inside a sphere area
    else if (m_emitterType == kSphere)
    {
        float x, y, z;
        x = static_cast<float>(rand());
        y = static_cast<float>(rand());
        z = static_cast<float>(rand());

        float mag = sqrt(x * x + y * y + z * z);
        x /= mag;
        y /= mag;
        z /= mag;

        // Math.cbrt is cube root
        float c = static_cast<float>(cbrt(m_radius));

        int positiveOrNegative = rand() % 2;

        positiveOrNegative == 1 ? x = (m_emitterPos.x + x * c) : x = (m_emitterPos.x - x * c);

        positiveOrNegative = rand() % 2;

        positiveOrNegative == 1 ? y = (m_emitterPos.y + y * c) : y = (m_emitterPos.y - y * c);

        positiveOrNegative = rand() % 2;

        positiveOrNegative == 1 ? z = (m_emitterPos.z + z * c) : z = (m_emitterPos.z - z * c);

        particle->setPos(glm::vec3(x, y, z));
    }
    //  render on the edge of the circle
    else if (m_emitterType == kCircleEdge)
    {
        float x, z;

        int angle = rand();
        x = static_cast<float>(m_radius * cos(angle));
        z = static_cast<float>(m_radius * sin(angle));

        particle->setPos(glm::vec3(m_emitterPos.x + x, m_emitterPos.y, m_emitterPos.z + z));
    }
    // render inside a box area
    else
    {
        float xoffset, yoffset, zoffset;

        // generate a random number from 0.0 to 1
        xoffset = ((float)(rand())) / RAND_MAX;
        yoffset = ((float)(rand())) / RAND_MAX;
        zoffset = ((float)(rand())) / RAND_MAX;

        xoffset = xoffset * m_boxX;
        yoffset = yoffset * m_boxY;
        zoffset = zoffset * m_boxZ;

        int positiveOrNegative = rand() % 2;

        positiveOrNegative == 1 ? xoffset = (m_emitterPos.x + xoffset) : xoffset = (m_emitterPos.x - xoffset);

        positiveOrNegative = rand() % 2;

        positiveOrNegative == 1 ? yoffset = (m_emitterPos.y + yoffset) : yoffset = (m_emitterPos.y - yoffset);

        positiveOrNegative = rand() % 2;

        positiveOrNegative == 1 ? zoffset = (m_emitterPos.z + zoffset) : zoffset = (m_emitterPos.z - zoffset);

        particle->setPos(glm::vec3(xoffset, yoffset, zoffset));
    }

    // color
    if (m_randomColor)
    {
        int r, g, b;

        if (m_minColor.r == m_maxColor.r && m_minColor.r == 0)
        {
            r = 0;
        }
        else
        {
            r = RAND_RANGE((int)m_minColor.r, (int)m_maxColor.r);
        }

        if (m_minColor.g == m_maxColor.g && m_minColor.g == 0)
        {
            g = 0;
        }
        else
        {
            g = RAND_RANGE((int)m_minColor.g, (int)m_maxColor.g);
        }

        if (m_minColor.b == m_maxColor.b && m_minColor.b == 0)
        {
            b = 0;
        }
        else
        {
            b = RAND_RANGE((int)m_minColor.b, (int)m_maxColor.b);
        }

        particle->setColor(glm::vec3(r, g, b));
    }
    else
    {
        particle->setColor(m_color);
    }

    // velocity
    if (m_randomVelocity)
    {
        int x, y, z;

        if (m_minVelocity.x == m_maxVelocity.x && m_minVelocity.x == 0)
        {
            x = 0;
        }
        else
        {
            x = RAND_RANGE((int)m_minVelocity.x, (int)m_maxVelocity.x);
        }

        if (m_minVelocity.y == m_maxVelocity.y && m_minVelocity.y == 0)
        {
            y = 0;
        }
        else
        {
            y = RAND_RANGE((int)m_minVelocity.y, (int)m_maxVelocity.y);
        }

        if (m_minVelocity.z == m_maxVelocity.z && m_minVelocity.z == 0)
        {
            z = 0;
        }
        else
        {
            z = RAND_RANGE((int)m_minVelocity.z, (int)m_maxVelocity.z);
        }

        particle->setVelocity(glm::vec3(x, y, z));
    }
    else
    {
        particle->setVelocity(glm::vec3(0, 0, 0));
    }

    // scale
    if (m_randomScale)
    {
        int scale;

        if (m_minScale == m_maxScale && m_maxScale == 0)
        {
            scale = 0;
        }
        else
        {
            scale = RAND_RANGE(m_minScale, m_maxScale);
        }

        particle->setScale(glm::vec3(scale, scale, scale));
    }
    else
    {
        particle->setScale(glm::vec3(m_scale, m_scale, m_scale));
    }

    // particle lifetime
    if (m_randomLife)
    {
        if (m_minLife == m_maxLife && m_minLife == 0)
        {
            m_lifetime = 0;
        }
        else
        {
            m_lifetime = static_cast<float>(RAND_RANGE(m_minLife, m_maxLife));
        }

        particle->setLife(m_lifetime);
    }
    else
    {
        particle->setLife(m_lifetime);
    }

    // particle fade
    if (m_randomFade)
    {
        if (m_minFade == m_maxFade && m_minFade == 0)
        {
            m_fade = 0;
        }
        else
        {
            m_fade = RAND_RANGE(m_minFade, m_maxFade);
        }

        particle->setFade(static_cast<float>(m_fade));
    }
    else
    {
        particle->setFade(static_cast<float>(m_fade));
    }
}

void Emitter::addToActive(Particle &particle)
{
    if (m_pActiveListHead == NULL) // check for first insertion
    {
        m_pActiveListTail = &particle;
        m_pActiveListHead = &particle;
    }
    else
    {
        particle.m_next = m_pActiveListHead;
        particle.m_prev = NULL;
        m_pActiveListHead->m_prev = &particle;
        m_pActiveListHead = &particle; // update head
    }
    m_numberOfActiveParticles++;
}

/**
 * used when a particle has expired
 * removes particle from active list and places it in free list
 * */
void Emitter::particleKilled(Particle &particle)
{
    removeFromActive(particle);
    addToFree(particle);
    particle.resetTimeAlive();
}

Particle *Emitter::getFreeParticle()
{
    // if free list is emtpy
    if (m_pFreeListHead == NULL)
    {
        particleKilled(*m_pActiveListTail); // kill oldest particle and put it in free list
    }

    Particle *p = m_pFreeListHead;

    if (m_pFreeListHead->m_next != NULL)
    {
        m_pFreeListHead->m_next->m_prev = NULL;
        m_pFreeListHead = m_pFreeListHead->m_next;
    }
    else
    {
        m_pFreeListHead->m_next = NULL;
        m_pFreeListHead->m_prev = NULL;
        m_pFreeListHead = NULL;
    }

    p->m_prev = NULL;
    p->m_next = NULL;

    return p;
}

void Emitter::removeFromActive(Particle &particle)
{
    if (m_pActiveListTail == &particle)
    {
        if (m_pActiveListTail != m_pActiveListHead) // last particle in the list
        {
            m_pActiveListTail = m_pActiveListTail->m_prev;
        }
        else // only particle in the list
        {
            m_pActiveListHead = NULL;
            ;
            m_pActiveListTail = NULL;
        }
    }
    else if (m_pActiveListHead == &particle)
    {
        if (particle.m_next)
        {
            m_pActiveListHead = particle.m_next;
        }
        else
        {
            m_pActiveListHead = NULL;
        }
    }
    else
    {
        particle.m_next->m_prev = particle.m_prev;
        particle.m_prev->m_next = particle.m_next;
    }

    particle.m_next = NULL;
    particle.m_prev = NULL;

    m_numberOfActiveParticles--;
}

/**
 * updates all particles
 * kills particles that have expired
 * applies all affectors
 * @param viewMatrix the view matrix of the camera to construct billboard from
 * */
void Emitter::updateParticles(float dt, const glm::mat4 &viewMatrix)
{
    Particle *particle = m_pActiveListHead;

    int j = 0;
    for (int i = 0; i < m_numberOfActiveParticles; i++)
    {
        if (particle->getTimeAlive() >= particle->getLife())
        {
            Particle *p = particle; // temp variable

            // update current particle before killing it
            if (particle->m_next)
            {
                particle = particle->m_next;
            }

            particleKilled(*p);
        }

        for (const std::unique_ptr<Affector> &affector : m_affectors)
        {
            affector->apply(dt, *particle);
        }

        particle->update(dt, viewMatrix);

        // loop 6 times for each particle
        int k = j + 6;
        while (j < k)
        {
            m_vertices[j] = particle->getVertices()[j % 6];
            j++;
        }

        particle = particle->m_next;
    }
}

/**
 * @brief Spawns and updates particles, then uploads their vertices.
 * @param[in] dt Elapsed time in seconds.
 * @param[in] viewMatrix Camera view matrix for particle billboards.
 */
void Emitter::update(float dt, const glm::mat4 &viewMatrix)
{
    int numOfSpawns = 0;

    if (m_mode == kContinuous)
    {
        if (m_randomBirthRate)
        {
            m_birthRate = RAND_RANGE(m_minBirthRate, m_maxBirthRate);
        }

        m_toSpawnAccumulator += m_birthRate * dt;
        numOfSpawns = int(m_toSpawnAccumulator);
        m_toSpawnAccumulator -= numOfSpawns;
    }
    else if (m_mode == kBurst)
    {
        m_timeToBurst -= dt;

        if (m_timeToBurst <= 0)
        {
            if (m_randomBurstSpawn)
            {
                numOfSpawns = RAND_RANGE(m_minBurstSpawn, m_maxBurstSpawn);
            }
            else
            {
                numOfSpawns = m_burstSpawns;
            }

            if (m_repeatBurst)
            {
                this->calcBurstTime();
            }
            else
            {
                m_timeToBurst = 9999; // infinity
            }
        }
    }

    if (m_duration >= 0 || m_duration == -1)
    {
        for (int i = 0; i < numOfSpawns; i++)
        {
            this->spawnParticle();
        }
    }

    // update remaining life of the emitter
    if (m_duration != -1)
    {
        m_duration -= dt;
    }

    // update vertices, check lifetime, apply affectors
    this->updateParticles(dt, viewMatrix);

    // update vertex buffer
    m_pVertBuffer->Write(m_vertices.data(), sizeof(Vertex) * 6 * m_numberOfActiveParticles);
}

void Emitter::calcBurstTime()
{
    if (m_randomBurstTime)
    {
        m_timeToBurst = static_cast<float>(RAND_RANGE(m_minBurstTime, m_maxBurstTime));
    }
    else
    {
        m_timeToBurst = m_burstTime;
    }
}

/**
 * @brief Renders active particles.
 * @param[in] viewMatrix Camera view matrix.
 * @param[in] projMatrix Projection matrix.
 */
void Emitter::render(const glm::mat4 &viewMatrix, const glm::mat4 &projMatrix)
{
    glm::mat4 worldMatrix = glm::rotate(glm::mat4(1.0f), DEG_TO_RAD(m_emitterRot.x), glm::vec3(1.0f, 0.0f, 0.0f));
    worldMatrix = worldMatrix * glm::rotate(glm::mat4(1.0f), DEG_TO_RAD(m_emitterRot.y), glm::vec3(0.0f, 1.0f, 0.0f));
    worldMatrix = worldMatrix * glm::rotate(glm::mat4(1.0f), DEG_TO_RAD(m_emitterRot.z), glm::vec3(0.0f, 0.0f, 1.0f));
    worldMatrix = worldMatrix * glm::translate(m_emitterPos);

    m_pDecl->Bind();

    m_pMaterial->SetUniform("projection", projMatrix);
    m_pMaterial->SetUniform("view", viewMatrix);
    m_pMaterial->SetUniform("world", worldMatrix);
    m_pMaterial->Apply();

    glDrawArrays(GL_TRIANGLES, 0, 6 * m_numberOfActiveParticles);
}

/**
 * @brief Loads emitter configuration from XML.
 * @param[in] file Emitter XML file path.
 */
void Emitter::loadXML(const std::string &file)
{
    const char *type;

    TiXmlDocument doc(file.c_str());

    if (doc.LoadFile() == false)
    {
        printf("error loading xml emitter file \n");
    }

    // Look for the root "Emitter" node and print error if missing
    TiXmlNode *node = doc.FirstChild("Emitter");
    if (node == NULL)
    {
        printf("error loading xml emitter file \n");
    }

    TiXmlNode *childNode = node->FirstChild();

    if (childNode)
    {
        const char *spawnMode;
        const char *blendMode;

        TiXmlElement *element = childNode->ToElement();

        m_matName = element->Attribute("matName");
        m_texture = element->Attribute("texture");
        blendMode = element->Attribute("blending");

        element->QueryIntAttribute("num_particles", &m_numParticles);
        element->QueryFloatAttribute("duration", &m_duration);
        type = element->Attribute("type");
        spawnMode = element->Attribute("mode");

        element->QueryFloatAttribute("rotationX", &m_emitterRot.x);
        element->QueryFloatAttribute("rotationY", &m_emitterRot.y);
        element->QueryFloatAttribute("rotationZ", &m_emitterRot.z);

        if (strcmp(blendMode, "additive") == 0)
        {
            m_blending = kAdditive;
        }
        else if (strcmp(blendMode, "fade") == 0)
        {
            m_blending = kFade;
        }
        else
        {
            m_blending = kNone;
        }

        if (strcmp(spawnMode, "continuous") == 0)
        {
            m_mode = kContinuous;

            element->QueryBoolAttribute("randomBirthRate", &m_randomBirthRate);

            if (m_randomBirthRate)
            {
                element->QueryIntAttribute("minBirthRate", &m_minBirthRate);
                element->QueryIntAttribute("maxBirthRate", &m_maxBirthRate);
            }
            else
            {
                element->QueryIntAttribute("birthrate", &m_birthRate);
            }
        }
        else
        {
            m_mode = kBurst;

            element->QueryBoolAttribute("randomBurstSpawn", &m_randomBurstSpawn);

            if (m_randomBurstSpawn)
            {
                element->QueryIntAttribute("minBurstSpawn", &m_minBurstSpawn);
                element->QueryIntAttribute("maxBurstSpawn", &m_maxBurstSpawn);
            }
            else
            {
                element->QueryIntAttribute("burstSpawns", &m_burstSpawns);
            }

            element->QueryBoolAttribute("repeatBurst", &m_repeatBurst);

            element->QueryBoolAttribute("randomBurstTime", &m_randomBurstTime);

            if (m_randomBurstTime)
            {
                element->QueryIntAttribute("minBurstTime", &m_minBurstTime);
                element->QueryIntAttribute("maxBurstTime", &m_maxBurstTime);
            }
            else
            {
                element->QueryFloatAttribute("burstTime", &m_burstTime);
            }
        }

        if (strcmp(type, "point") == 0)
        {
            m_emitterType = kPoint;
        }
        else if (strcmp(type, "box") == 0)
        {
            m_emitterType = kBox;
            element->QueryFloatAttribute("width", &m_boxX);
            element->QueryFloatAttribute("height", &m_boxY);
            element->QueryFloatAttribute("depth", &m_boxZ);
        }
        else if (strcmp(type, "circleEdge") == 0)
        {
            m_emitterType = kCircleEdge;
            element->QueryFloatAttribute("radius", &m_radius);
        }
        else
        {
            m_emitterType = kSphere;
            element->QueryFloatAttribute("radius", &m_radius);
        }
    }

    childNode = childNode->NextSibling("spawn_property");

    while (childNode)
    {
        TiXmlElement *element = childNode->ToElement();
        const char *name;

        name = element->Attribute("name");
        // velocity
        if (strcmp(name, "velocity") == 0)
        {
            type = element->Attribute("type");

            if (strcmp(type, "random") == 0)
            {
                m_randomVelocity = true;

                // min
                element->QueryFloatAttribute("minX", &m_minVelocity.x);
                element->QueryFloatAttribute("minY", &m_minVelocity.y);
                element->QueryFloatAttribute("minZ", &m_minVelocity.z);
                // max
                element->QueryFloatAttribute("maxX", &m_maxVelocity.x);
                element->QueryFloatAttribute("maxY", &m_maxVelocity.y);
                element->QueryFloatAttribute("maxZ", &m_maxVelocity.z);
            }
            else
            {
                m_randomVelocity = false;
                element->QueryFloatAttribute("x", &m_velocity.x);
                element->QueryFloatAttribute("y", &m_velocity.y);
                element->QueryFloatAttribute("z", &m_velocity.z);
            }
        }
        //rotation
        else if (strcmp(name, "rotation") == 0)
        {
            element->QueryFloatAttribute("x", &m_particleRot.x);
            element->QueryFloatAttribute("y", &m_particleRot.y);
            element->QueryFloatAttribute("z", &m_particleRot.z);
        }
        // color
        else if (strcmp(name, "color") == 0)
        {
            type = element->Attribute("type");

            // rgb components can have different individual min and max values
            if (strcmp(type, "randomRGB") == 0)
            {
                m_randomColor = true;

                // min
                element->QueryFloatAttribute("minR", &m_minColor.r);
                element->QueryFloatAttribute("minG", &m_minColor.g);
                element->QueryFloatAttribute("minB", &m_minColor.b);
                // max
                element->QueryFloatAttribute("maxR", &m_maxColor.r);
                element->QueryFloatAttribute("maxG", &m_maxColor.g);
                element->QueryFloatAttribute("maxB", &m_maxColor.b);
            }
            else if (strcmp(type, "random") == 0) // rgb components have the same min and max values
            {
                m_randomColor = true;

                // min
                element->QueryFloatAttribute("min", &m_minColor.r);
                element->QueryFloatAttribute("min", &m_minColor.g);
                element->QueryFloatAttribute("min", &m_minColor.b);
                // max
                element->QueryFloatAttribute("max", &m_maxColor.r);
                element->QueryFloatAttribute("max", &m_maxColor.g);
                element->QueryFloatAttribute("max", &m_maxColor.b);
            }
            else
            {
                m_randomColor = false;
                element->QueryFloatAttribute("valueR", &m_color.r);
                element->QueryFloatAttribute("valueG", &m_color.g);
                element->QueryFloatAttribute("valueB", &m_color.b);
            }
        }
        // scale
        else if (strcmp(name, "scale") == 0)
        {
            type = element->Attribute("type");

            if (strcmp(type, "random") == 0)
            {
                m_randomScale = true;

                // min
                element->QueryIntAttribute("min", &m_minScale);
                // max
                element->QueryIntAttribute("max", &m_maxScale);
            }
            else
            {
                m_randomScale = false;
                element->QueryIntAttribute("value", &m_scale);
            }
        }
        // lifetime
        else if (strcmp(name, "life") == 0)
        {
            type = element->Attribute("type");

            if (strcmp(type, "random") == 0)
            {
                m_randomLife = true;

                // min
                element->QueryIntAttribute("min", &m_minLife);
                // max
                element->QueryIntAttribute("max", &m_maxLife);
            }
            else
            {
                m_randomLife = false;
                element->QueryFloatAttribute("value", &m_lifetime);
            }
        }
        // fade
        else
        {
            type = element->Attribute("type");

            if (strcmp(type, "random") == 0)
            {
                m_randomFade = true;
                element->QueryIntAttribute("min", &m_minFade);
                element->QueryIntAttribute("max", &m_maxFade);
            }
            else
            {
                m_randomFade = false;
                element->QueryIntAttribute("value", &m_fade);
            }
        }

        if (!childNode->NextSibling("spawn_property"))
        {
            break;
        }

        childNode = childNode->NextSibling("spawn_property");
    }

    // affectors
    while (childNode)
    {
        childNode = childNode->NextSibling("affector");

        if (!childNode)
        {
            break;
        }

        childNode = childNode->FirstChild();

        TiXmlElement *element = childNode->ToElement();

        type = element->Attribute("type");

        if (strcmp(type, "scale") == 0)
        {
            childNode = childNode->NextSibling();
            element = childNode->ToElement();

            float startValue, endValue;

            element->QueryFloatAttribute("startValue", &startValue);

            childNode = childNode->NextSibling();
            element = childNode->ToElement();

            element->QueryFloatAttribute("endValue", &endValue);

            m_affectors.push_back(std::make_unique<ScaleAffector>(startValue, endValue));
        }

        else if (strcmp(type, "addVelocity") == 0)
        {
            childNode = childNode->NextSibling();
            element = childNode->ToElement();

            float x, y, z;

            element->QueryFloatAttribute("x", &x);

            childNode = childNode->NextSibling();
            element = childNode->ToElement();

            element->QueryFloatAttribute("y", &y);

            childNode = childNode->NextSibling();
            element = childNode->ToElement();

            element->QueryFloatAttribute("z", &z);

            m_affectors.push_back(std::make_unique<AddVelocityAffector>(x, y, z));
        }

        else
        {
            childNode = childNode->NextSibling();
            element = childNode->ToElement();

            float startValue, endValue;

            element->QueryFloatAttribute("startValue", &startValue);

            childNode = childNode->NextSibling();
            element = childNode->ToElement();

            element->QueryFloatAttribute("endValue", &endValue);

            m_affectors.push_back(std::make_unique<FadeAffector>(
                static_cast<unsigned char>(startValue),
                static_cast<unsigned char>(endValue)));
        }

        childNode = childNode->Parent();
    }
}