#include "Shader.h"

#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

bool Shader::readFile(const std::string& path, std::string& out) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Impossible d'ouvrir le shader: " << path << "\n";
        return false;
    }

    std::ostringstream ss;
    ss << file.rdbuf();
    out = ss.str();
    return true;
}

bool Shader::compile(GLuint shader, const std::string& path) {
    glCompileShader(shader);

    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok == GL_TRUE) {
        return true;
    }

    GLint len = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
    std::vector<char> log(static_cast<size_t>(len) + 1);
    glGetShaderInfoLog(shader, len, nullptr, log.data());
    std::cerr << "Erreur compilation shader " << path << ":\n" << log.data() << "\n";
    return false;
}

bool Shader::load(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vsCode;
    std::string fsCode;
    if (!readFile(vertexPath, vsCode) || !readFile(fragmentPath, fsCode)) {
        return false;
    }

    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);

    const char* vsrc = vsCode.c_str();
    const char* fsrc = fsCode.c_str();
    glShaderSource(vs, 1, &vsrc, nullptr);
    glShaderSource(fs, 1, &fsrc, nullptr);

    if (!compile(vs, vertexPath) || !compile(fs, fragmentPath)) {
        glDeleteShader(vs);
        glDeleteShader(fs);
        return false;
    }

    id = glCreateProgram();
    glAttachShader(id, vs);
    glAttachShader(id, fs);
    glBindAttribLocation(id, 0, "a_position");
    glBindAttribLocation(id, 1, "a_normal");
    glBindAttribLocation(id, 2, "a_texcoord");
    glBindAttribLocation(id, 1, "a_uv");
    glLinkProgram(id);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = GL_FALSE;
    glGetProgramiv(id, GL_LINK_STATUS, &ok);
    if (ok == GL_TRUE) {
        return true;
    }

    GLint len = 0;
    glGetProgramiv(id, GL_INFO_LOG_LENGTH, &len);
    std::vector<char> log(static_cast<size_t>(len) + 1);
    glGetProgramInfoLog(id, len, nullptr, log.data());
    std::cerr << "Erreur linkage programme:\n" << log.data() << "\n";
    return false;
}

void Shader::use() const {
    glUseProgram(id);
}

void Shader::destroy() {
    if (id != 0) {
        glDeleteProgram(id);
        id = 0;
    }
}

GLint Shader::uniform(const std::string& name) const {
    return glGetUniformLocation(id, name.c_str());
}

void Shader::setInt(const std::string& name, int value) const {
    glUniform1i(uniform(name), value);
}

void Shader::setFloat(const std::string& name, float value) const {
    glUniform1f(uniform(name), value);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(uniform(name), 1, glm::value_ptr(value));
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(uniform(name), 1, GL_FALSE, glm::value_ptr(value));
}
