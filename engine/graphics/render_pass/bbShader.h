#ifndef BB_SHADER_H
#define BB_SHADER_H

#include "engine/dependencies/CSFML.h"

GLuint bbShader_linkProgram(GLuint vertex, GLuint fragment);

GLuint bbShader_compileFromString(
    GLenum type, const char *source, const char* filename);

GLuint bbShader_compileFromFile(
    GLenum type,
    const char *filename);

#endif //BB_SHADER_H