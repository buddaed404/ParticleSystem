/**
 * @file
 * @brief Entry point for the particle-system samples.
 */
#include <stdio.h>
#include <iostream>
#include <glm/glm.hpp>
#include "../wolf/wolf.h"
#include "../samplefw/SampleRunner.h"
#include "SampleFireEffect.h"
#include "SampleMagicCircle.h"

/** @brief Application that switches between the particle effect samples. */
class Week2: public wolf::App
{
public:
    /** @brief Creates the application and registers its particle samples. */
    Week2() : App("Week 6")
    {
        m_sampleRunner.addSample(std::make_unique<SampleFireEffectRunner>(*this));
        m_sampleRunner.addSample(std::make_unique<SampleMagicCircle>(*this));
    }

    /**
     * @brief Switches samples on a key release and updates the active sample.
     * @param[in] dt Elapsed seconds.
     */
    void update(float dt) override
    {
        if(isKeyDown(' '))
        {
            m_lastDown = true;
        }
        else if(m_lastDown)
        {
            m_sampleRunner.nextSample();
            m_lastDown = false;
        }

        m_sampleRunner.update(dt);
    }

    /** @brief Renders the active particle sample. */
    void render() override
    {
        m_sampleRunner.render(m_width, m_height);
    }

private:
    SampleRunner m_sampleRunner;
    bool m_lastDown = false;
};

/**
 * @brief Starts the particle-system application.
 * @return Process exit status.
 */
int main(int, char**) {
    Week2 week2;
    week2.run();
}