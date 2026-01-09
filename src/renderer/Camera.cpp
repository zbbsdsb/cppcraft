﻿#include <renderer/Camera.h>
#include <cmath>

namespace cppcraft {

Camera::Camera(float fov, float aspectRatio, float nearPlane, float farPlane)
    : fov(fov), aspectRatio(aspectRatio), nearPlane(nearPlane), farPlane(farPlane)
    , position(0.0f, 0.0f, 0.0f), yaw(-90.0f), pitch(0.0f)
    , worldUp(0.0f, 1.0f, 0.0f) {
    
    updateCameraVectors();
    updateViewMatrix();
    updateProjectionMatrix();
    viewProjectionMatrix = projectionMatrix * viewMatrix;
}

void Camera::update() {
    updateViewMatrix();
    viewProjectionMatrix = projectionMatrix * viewMatrix;
}

void Camera::move(const glm::vec3& delta) {
    position += delta;
    update();
}

void Camera::setPosition(const glm::vec3& position) {
    this->position = position;
    update();
}

void Camera::rotate(float yawDelta, float pitchDelta) {
    yaw += yawDelta;
    pitch += pitchDelta;
    
    // 闄愬埗淇话瑙掞紝閬垮厤鐩告満缈昏浆
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
    
    updateCameraVectors();
    update();
}

void Camera::setRotation(float yaw, float pitch) {
    this->yaw = yaw;
    this->pitch = pitch;
    
    // 闄愬埗淇话瑙掞紝閬垮厤鐩告満缈昏浆
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
    
    updateCameraVectors();
    update();
}

void Camera::setFov(float fov) {
    this->fov = fov;
    updateProjectionMatrix();
    viewProjectionMatrix = projectionMatrix * viewMatrix;
}

void Camera::setAspectRatio(float aspectRatio) {
    this->aspectRatio = aspectRatio;
    updateProjectionMatrix();
    viewProjectionMatrix = projectionMatrix * viewMatrix;
}

void Camera::setNearPlane(float nearPlane) {
    this->nearPlane = nearPlane;
    updateProjectionMatrix();
    viewProjectionMatrix = projectionMatrix * viewMatrix;
}

void Camera::setFarPlane(float farPlane) {
    this->farPlane = farPlane;
    updateProjectionMatrix();
    viewProjectionMatrix = projectionMatrix * viewMatrix;
}

void Camera::updateCameraVectors() {
    // 璁＄畻鏂扮殑front鍚戦噺
    glm::vec3 newFront;
    newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    newFront.y = sin(glm::radians(pitch));
    newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(newFront);
    
    // 閲嶆柊璁＄畻right鍜寀p鍚戦噺
    right = glm::normalize(glm::cross(front, worldUp));
    up = glm::normalize(glm::cross(right, front));
}

void Camera::updateViewMatrix() {
    viewMatrix = glm::lookAt(position, position + front, up);
}

void Camera::updateProjectionMatrix() {
    projectionMatrix = glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farPlane);
}

} // namespace cppcraft
