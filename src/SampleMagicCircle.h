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
    explicit SampleMagicCircle(wolf::App &app) : Sample(app, "Plane") {}
    ~SampleMagicCircle() = default;

    void init() override;
    void update(float dt) override;
    void render(int width, int height) override;

private:
    std::unique_ptr<Camera> m_pCamera;
    Emitter *m_pEmitter = nullptr;
    std::unique_ptr<Effect> m_pEffect;
    std::unique_ptr<Square> m_pSquare;
};
