#include <stdlib.h>
#include <stdio.h>
#include "engine/common/bbDiagnostics.h"
#include "engine/dependencies/CSFML.h"

GLuint bbShader_compileFromString(GLenum type, const char *source, const char* filename) {

    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetShaderInfoLog(shader, sizeof(log), NULL, log);

        bbDebug( "Shader compilation failed:\n%s\n", log);

        if (filename != NULL) {
            bbDebug( "Shader filename = %s\n", filename);
        }

        exit(EXIT_FAILURE);
    }

    return shader;
}

GLuint bbShader_compileFromFile(
    GLenum type,
    const char *filename) {

    FILE *file = fopen(filename, "rb");
    bbAssert(file != NULL, "Could not open file: %s\n", filename);
    if (file == NULL) {
        bbDebug("Failed to open shader file: %s\n", filename);
        abort();
    }
    int result = fseek(file, 0, SEEK_END);
    bbAssert(result == 0);

    long size = ftell(file);
    bbAssert(size >= 0);

    result = fseek(file, 0, SEEK_SET);
    bbAssert(result == 0);

    char *source = malloc((size_t)size + 1);
    bbAssert(source != NULL);

    size_t bytes_read = fread(source, 1, (size_t)size, file);
    bbAssert(bytes_read == (size_t)size);
    source[bytes_read] = '\0';

    fclose(file);

    GLuint return_value = bbShader_compileFromString(type, source, filename);

    free(source);

    return return_value;
}


GLuint bbShader_linkProgram(GLuint vertex, GLuint fragment) {

    GLuint pixel_buffer_program = glCreateProgram();

    glAttachShader(pixel_buffer_program, vertex);
    glAttachShader(pixel_buffer_program, fragment);

    glLinkProgram(pixel_buffer_program);

    GLint success;
    glGetProgramiv(pixel_buffer_program, GL_LINK_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetProgramInfoLog(pixel_buffer_program, sizeof(log), NULL, log);

        bbDebug( "Program linking failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    return pixel_buffer_program;
}