#pragma once
/**
 * @file
 * @brief Sample runner for the magic-circle particle effect.
 */
#include "../wolf/wolf.h"
#include "camera.h"
#include "Effect.h"
#include "Emitter.h"
#include "../samplefw/Square.h"
#include "../samplefw/Sample.h"
#include <memory>

/** @brief Runs initialization, updates, and rendering for the magic-circle sample. */
class SampleMagicCircle : public Sample
{
public:
    SampleMagicCircle(wolf::App *pApp) : Sample(pApp, "Plane") {}
    ~SampleMagicCircle() = default;

    void init() override;
    void update(float dt) override;
    void render(int width, int height) override;

private:
    std::unique_ptr<Camera> camera;
    Emitter *emitter = nullptr;
    std::unique_ptr<Effect> effect;
    std::unique_ptr<Square> square;
};
