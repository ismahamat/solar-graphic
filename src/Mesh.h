#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>
#include <vector>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texcoord;
};

struct Material {
    glm::vec3 ambient = glm::vec3(0.05f);
    glm::vec3 diffuse = glm::vec3(0.8f);
    glm::vec3 specular = glm::vec3(0.2f);
    float shininess = 32.0f;
    std::string diffuseTexture;
    bool hasDiffuseTexture = false;
};

class Mesh {
public:
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    Material material;
    GLuint diffuseTex = 0;

    bool upload();
    void draw() const;
    void destroy();

private:
    GLuint vbo = 0;
    GLuint ebo = 0;
};
