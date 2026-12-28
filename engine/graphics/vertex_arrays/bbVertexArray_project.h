#ifndef BB_VERTEX_ARRAY_PROJECT_H
#define BB_VERTEX_ARRAY_PROJECT_H

#include "bbVertexArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct {
    GLuint shader_program;

} bbVertexArray_projection;

bbFlag bbVertexArray_projection_init(
    bbVertexArray_projection *projection);

bbFlag bbVertexArray_project(
    bbVertexArray_projection* projection,
    bbVertexArray* vertex_array,
    bbPixelBuffer* in_buffer,
    bbPixelBuffer* out_buffer);


#endif//BB_VERTEX_ARRAY_PROJECT_H