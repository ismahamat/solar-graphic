#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

class Shader {
public:
    GLuint id = 0;

    bool load(const std::string& vertexPath, const std::string& fragmentPath);
    void use() const;
    void destroy();

    GLint uniform(const std::string& name) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setVec3(const std::string& name, const glm::vec3& value) const;
    void setMat4(const std::string& name, const glm::mat4& value) const;

private:
    static bool readFile(const std::string& path, std::string& out);
    static bool compile(GLuint shader, const std::string& path);
};
