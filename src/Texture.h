#pragma once

#include <GL/glew.h>
#include <string>
#include <vector>

GLuint loadTexture2D(const std::string& path, bool srgb);
GLuint makeColorTexture(unsigned char r, unsigned char g, unsigned char b);
GLuint loadCubemap(const std::vector<std::string>& faces);
