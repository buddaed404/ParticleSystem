#include "Effect.h"

/**
 * @brief Loads an effect and sets its initial position.
 * @param[in] file Effect XML file path.
 * @param[in] inPos Initial effect position.
 */
Effect::Effect(const std::string &file, const glm::vec3 &inPos)
{
    m_pos = inPos;
    loadXML(file);
}

/**
 * @brief Updates each emitter in the effect.
 * @param[in] dt Elapsed time in seconds.
 * @param[in] viewMatrix Camera view matrix.
 */
void Effect::update(float dt, const glm::mat4 &viewMatrix)
{
    for (const std::unique_ptr<Emitter> &emitter : m_emitters)
    {
        emitter->update(dt, viewMatrix);
    }
}

/**
 * @brief Loads emitters and offsets from an effect XML file.
 * @param[in] file Effect XML file path.
 */
void Effect::loadXML(const std::string &file)
{
    const char *path;
    glm::vec3 offset;

    TiXmlDocument doc(file.c_str());

    if (doc.LoadFile() == false)
    {
        printf("error loading xml effect file \n");
    }

    // Look for the root "Effect" node and print error if missing
    TiXmlNode *node = doc.FirstChild("Effect");
    if (node == NULL)
    {
        printf("error loading xml effect file \n");
    }

    TiXmlNode *childNode = node->FirstChild();

    while (childNode)
    {
        if (childNode)
        {
            TiXmlElement *element = childNode->ToElement();
            path = element->Attribute("file");
            element->QueryFloatAttribute("xoffset", &offset.x);
            element->QueryFloatAttribute("yoffset", &offset.y);
            element->QueryFloatAttribute("zoffset", &offset.z);
        }

        m_emitters.push_back(std::make_unique<Emitter>(path));
        m_emitters.back()->setPos(m_pos + offset);

        childNode = childNode->NextSibling();
    }
}

void Effect::setPos(const glm::vec3 &inPos)
{
    m_pos = inPos;
}

/**
 * @brief Renders each emitter in the effect.
 * @param[in] viewMatrix Camera view matrix.
 * @param[in] projMatrix Projection matrix.
 */
void Effect::render(const glm::mat4 &viewMatrix, const glm::mat4 &projMatrix)
{
    for (const std::unique_ptr<Emitter> &emitter : m_emitters)
    {
        emitter->render(viewMatrix, projMatrix);
    }
}
