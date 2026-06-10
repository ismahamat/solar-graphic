#pragma once

#include <glm/glm.hpp>

class Camera {
public:
    glm::vec3 position = glm::vec3(0.0f, 4.5f, 15.0f);
    float yaw = -90.0f;
    float pitch = -12.0f;
    bool orbit = false;
    float orbitDistance = 17.0f;
    float orbitAngle = 0.0f;

    glm::mat4 view() const;
    glm::vec3 front() const;
    glm::vec3 right() const;
    void move(char key, float dt);
    void rotate(float dx, float dy);
    void updateOrbit(float dt);
};
