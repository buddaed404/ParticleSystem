#pragma once
/**
 * @file
 * @brief First-person camera controller and projection calculation.
 */
#include "../wolf/wolf.h"

/** @brief Controls camera position, orientation, and perspective projection. */
class Camera
{
public:
    Camera(wolf::App *);
    ~Camera() = default;
    void update(float const);
    glm::mat4 getViewMatrix() const;
    void setSpeed(float const);
    void setPos(glm::vec3 const);
    void setFOV(float const);
    void setNear(float const);
    void setFar(float const);
    void setFront(glm::vec3 const);
    void setCameraUp(glm::vec3 const);
    glm::vec3 getPos() const;
    float getFOV() const;
    float getNear() const;
    float getFar() const;
    glm::mat4 const getPersProjection(float const width, float const height);
    glm::vec3 const getFront();
    glm::vec3 const getCameraUp();
    wolf::App* const getApp();

private:
    wolf::App *app = nullptr;

    glm::mat4 persProjMatrix = glm::mat4(1);

    glm::vec3 cameraPos;
    glm::vec3 cameraFront;
    glm::vec3 cameraUp;

    float fieldOfView = 45.0f;
    float nearPlane = 0.1f;
    float farPlane = 1000.0f;
    float camx = 0.0f;
    float camz = 0.0f;
    bool firstMouse = true;
    float yaw = -90.0f; // yaw is initialized to -90.0 degrees since a yaw of 0.0 results in a direction vector pointing to the right so we initially rotate a bit to the left.
    float pitch = 0.0f;
    float lastX = 0.0f;
    float lastY = 0.0f;
    float speedMultiplier = 15;
};