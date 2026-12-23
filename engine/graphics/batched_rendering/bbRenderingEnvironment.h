#ifndef BB_BATCHED_RENDERER_H
#define BB_BATCHED_RENDERER_H

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbDynamicArray.h"

typedef struct {
    float vertices[24];
} bbVertexBuffer_element;

typedef bbDynamicArray(bbVertexBuffer_element) bbVertexBuffer_Array;


typedef struct {
    GLuint vao;
    GLuint vbo;
    GLuint program;
    GLint layer_location;
    bbVertexBuffer_Array vertex_buffer_array;
} bbRenderingEnvironment;


bbFlag bbRenderingEnvironment_init(bbRenderingEnvironment *rendering_environment);



#endif //BB_BATCHED_RENDERER_H