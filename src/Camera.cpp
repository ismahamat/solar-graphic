#include "Camera.h"

#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

glm::vec3 Camera::front() const {
    float cy = std::cos(glm::radians(yaw));
    float sy = std::sin(glm::radians(yaw));
    float cp = std::cos(glm::radians(pitch));
    float sp = std::sin(glm::radians(pitch));
    return glm::normalize(glm::vec3(cy * cp, sp, sy * cp));
}

glm::vec3 Camera::right() const {
    return glm::normalize(glm::cross(front(), glm::vec3(0.0f, 1.0f, 0.0f)));
}

glm::mat4 Camera::view() const {
    if (orbit) {
        glm::vec3 p(
            std::cos(orbitAngle) * orbitDistance,
            6.0f,
            std::sin(orbitAngle) * orbitDistance
        );
        return glm::lookAt(p, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    }
    return glm::lookAt(position, position + front(), glm::vec3(0.0f, 1.0f, 0.0f));
}

void Camera::move(char key, float dt) {
    float speed = 7.0f * dt;
    if (key == 'w') position += front() * speed;
    if (key == 's') position -= front() * speed;
    if (key == 'a') position -= right() * speed;
    if (key == 'd') position += right() * speed;
    if (key == 'q') position.y -= speed;
    if (key == 'e') position.y += speed;
}

void Camera::rotate(float dx, float dy) {
    float sens = 0.18f;
    yaw += dx * sens;
    pitch -= dy * sens;
    pitch = std::clamp(pitch, -85.0f, 85.0f);
}

void Camera::updateOrbit(float dt) {
    if (orbit) {
        orbitAngle += dt * 0.25f;
    }
}
