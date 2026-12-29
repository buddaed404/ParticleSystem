#include "Camera.h"

/**
 * @brief Initializes the camera and disables the cursor.
 * @param[in] inApp Application that provides input state.
 */
Camera::Camera(wolf::App &inApp)
    : m_app(inApp)
{
    m_cameraPos = glm::vec3(0.0f, 0.0f, 10.0f);
    m_cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
    m_cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
    m_nearPlane = 0.1f;
    m_farPlane = 1000.0f;
    m_fieldOfView = 45.0f;
    glfwSetInputMode(m_app.m_pWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

wolf::App &Camera::getApp()
{
    return m_app;
}

/** @brief Returns the view matrix from the camera position and orientation.
 * @return Camera view matrix.
 */
glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(m_cameraPos, m_cameraPos + m_cameraFront, m_cameraUp);
}

void Camera::setSpeed(float const inSpeed)
{
    m_speedMultiplier = inSpeed;
}

void Camera::setFront(glm::vec3 const target)
{
    m_cameraFront = target;
}
void Camera::setPos(glm::vec3 const pos)
{
    m_cameraPos = pos;
}
void Camera::setFOV(float const fov)
{
    m_fieldOfView = fov;
}
void Camera::setNear(float const near)
{
    m_nearPlane = near;
}
void Camera::setFar(float const far)
{
    m_farPlane = far;
}
void Camera::setCameraUp(glm::vec3 const up)
{
    m_cameraUp = up;
}
glm::vec3 Camera::getPos() const
{
    return m_cameraPos;
}
float Camera::getFOV() const
{
    return m_fieldOfView;
}
float Camera::getNear() const
{
    return m_nearPlane;
}
float Camera::getFar() const
{
    return m_farPlane;
}
glm::vec3 const Camera::getFront()
{
    return m_cameraFront;
}
glm::vec3 const Camera::getCameraUp()
{
    return m_cameraUp;
}
glm::mat4 const Camera::getPersProjection(float const width, float const height)
{
    if (m_persProjMatrix == glm::mat4(1))
    {
        m_persProjMatrix = glm::perspective(glm::radians(this->getFOV()), (float)width / (float)height, this->getNear(), this->getFar());
    }
    return m_persProjMatrix;
}

/** @brief Moves and rotates the camera using keyboard and mouse input.
 * @param[in] dt Elapsed time in seconds.
 */
void Camera::update(float const dt)
{
    glm::vec2 mousePos = m_app.getMousePos();
    float speed = m_speedMultiplier * dt;

    if (m_app.isKeyDown('w'))
    {
        m_cameraPos += m_cameraFront * speed;
    }
    if (m_app.isKeyDown('s'))
    {
        m_cameraPos -= m_cameraFront * speed;
    }
    if (m_app.isKeyDown('a'))
    {
        m_cameraPos -= glm::normalize(glm::cross(m_cameraFront, m_cameraUp)) * speed;
    }
    if (m_app.isKeyDown('d'))
    {
        m_cameraPos += glm::normalize(glm::cross(m_cameraFront, m_cameraUp)) * speed;
    }

    if (m_firstMouse)
    {
        m_lastX = mousePos.x;
        m_lastY = mousePos.y;
        m_firstMouse = false;
    }

    float xoffset = mousePos.x - m_lastX;
    float yoffset = m_lastY - mousePos.y; // reversed since y-coordinates go from bottom to top
    m_lastX = mousePos.x;
    m_lastY = mousePos.y;

    float sensitivity = 0.1f; // change this value to your liking
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    m_yaw += xoffset;
    m_pitch += yoffset;

    // make sure that when pitch is out of bounds, screen doesn't get flipped
    if (m_pitch > 89.0f)
    {
        m_pitch = 89.0f;
    }

    if (m_pitch < -89.0f)
    {
        m_pitch = -89.0f;
    }

    glm::vec3 front;

    front.x = static_cast<float>(cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch)));
    front.y = static_cast<float>(sin(glm::radians(m_pitch)));
    front.z = static_cast<float>(sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch)));

    m_cameraFront = glm::normalize(front);
}