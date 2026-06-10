#pragma once

#include <GL/glew.h>

class Fbo {
public:
    int width = 1;
    int height = 1;
    GLuint fbo = 0;
    GLuint color = 0;
    GLuint depth = 0;
    GLuint quadVbo = 0;

    bool create(int w, int h);
    void bind() const;
    void unbind() const;
    void drawQuad() const;
    void destroy();
};
