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
    SampleFireEffectRunner(wolf::App* pApp) : Sample(pApp,"Plane") {}
    ~SampleFireEffectRunner() = default;

    void init() override;
    void update(float dt) override;
    void render(int width, int height) override;

private:
    std::unique_ptr<Camera> camera;
    Emitter* emitter = nullptr;
    std::unique_ptr<Effect> effect;
};
