#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace cppcraft {

class Camera {
public:
    Camera(float fov, float aspectRatio, float nearPlane, float farPlane);
    ~Camera() = default;

    // Disable copy and move operations
    Camera(const Camera&) = delete;
    Camera& operator=(const Camera&) = delete;
    Camera(Camera&&) = delete;
    Camera& operator=(Camera&&) = delete;

    // Update camera
    void update();

    // Move camera
    void move(const glm::vec3& delta);
    void setPosition(const glm::vec3& position);

    // Rotate camera
    void rotate(float yawDelta, float pitchDelta);
    void setRotation(float yaw, float pitch);

    // Get camera properties
    const glm::vec3& getPosition() const { return position; }
    float getYaw() const { return yaw; }
    float getPitch() const { return pitch; }
    const glm::vec3& getFront() const { return front; }
    const glm::vec3& getUp() const { return up; }
    const glm::vec3& getRight() const { return right; }
    const glm::mat4& getViewMatrix() const { return viewMatrix; }
    const glm::mat4& getProjectionMatrix() const { return projectionMatrix; }
    const glm::mat4& getViewProjectionMatrix() const { return viewProjectionMatrix; }

    // Set camera properties
    void setFov(float fov);
    void setAspectRatio(float aspectRatio);
    void setNearPlane(float nearPlane);
    void setFarPlane(float farPlane);

private:
    // Update camera vectors
    void updateCameraVectors();
    // Update view matrix
    void updateViewMatrix();
    // Update projection matrix
    void updateProjectionMatrix();

    // Camera properties
    float fov;
    float aspectRatio;
    float nearPlane;
    float farPlane;

    // Camera position and rotation
    glm::vec3 position;
    float yaw;    // Yaw angle (left/right rotation)
    float pitch;  // Pitch angle (up/down rotation)
    // Camera direction vectors
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 worldUp;

    // Matrices
    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;
    glm::mat4 viewProjectionMatrix;
};

} // namespace cppcraft