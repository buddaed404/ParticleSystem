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
    explicit Camera(wolf::App &);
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
    wolf::App &getApp();

private:
    wolf::App &m_app;

    glm::mat4 m_persProjMatrix = glm::mat4(1);

    glm::vec3 m_cameraPos;
    glm::vec3 m_cameraFront;
    glm::vec3 m_cameraUp;

    float m_fieldOfView = 45.0f;
    float m_nearPlane = 0.1f;
    float m_farPlane = 1000.0f;
    float m_camx = 0.0f;
    float m_camz = 0.0f;
    bool m_firstMouse = true;
    float m_yaw = -90.0f; // yaw is initialized to -90.0 degrees since a yaw of 0.0 results in a direction vector pointing to the right so we initially rotate a bit to the left.
    float m_pitch = 0.0f;
    float m_lastX = 0.0f;
    float m_lastY = 0.0f;
    float m_speedMultiplier = 15;
};