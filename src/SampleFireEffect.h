#pragma once
/**
 * @file
 * @brief Sample runner for the fire particle effect.
 */
#include "../wolf/wolf.h"
#include "camera.h"
#include "Effect.h"
#include "Emitter.h"
#include "../samplefw/Sample.h"
#include <memory>

/** @brief Runs initialization, updates, and rendering for the fire sample. */
class SampleFireEffectRunner: public Sample
{
public:
    explicit SampleFireEffectRunner(wolf::App &app) : Sample(app, "Plane") {}
    ~SampleFireEffectRunner() = default;

    void init() override;
    void update(float dt) override;
    void render(int width, int height) override;

private:
    std::unique_ptr<Camera> m_pCamera;
    Emitter* m_pEmitter = nullptr;
    std::unique_ptr<Effect> m_pEffect;
};
