#pragma once
/**
 * @file
 * @brief XML-loaded effect containing one or more emitters.
 */
#include "tinyxml.h"
#include "../wolf/wolf.h"
#include "Emitter.h"
#include <list>
#include <memory>
#include <vector>

/** @brief Groups emitters and updates and renders them together. */
class Effect
{
    public:

    Effect(const std::string&, const glm::vec3&);
    ~Effect() = default;

    void update(float dt, const glm::mat4&);
    void render(const glm::mat4 &, const glm::mat4 &);
    void loadXML(const std::string&);
    
    void setPos(const glm::vec3&);

    private:
    std::vector<std::unique_ptr<Emitter>> emitters;
    glm::mat4 transform;
    glm::vec3 pos;
};