#ifndef BB_VERTEX_ARRAY_PROJECT_H
#define BB_VERTEX_ARRAY_PROJECT_H

#include "bbVertexArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"


typedef struct {
    float scale;
    bbSubSquareCoords camera_sub_square;
    I32 delta_square_i;
    I32 delta_square_j;
}bbVertexArray_project_params;

typedef struct {
    GLuint shader_program;
    GLint buffer_size_id;
    GLint viewport_scale_id;
    GLint camera_sub_square_id;
    GLint delta_square_id;
    bbVertexArray_project_params params;
} bbVertexArray_projection;


bbFlag bbVertexArray_projection_init(
    bbVertexArray_projection *projection);


bbFlag bbVertexArray_depth_init(
    bbVertexArray_projection *projection);


bbFlag bbVertexArray_projection_setParams(
    bbVertexArray_projection *projection,
    bbVertexArray_project_params *params);


bbFlag bbVertexArray_projection_setDeltaSquare(
    bbVertexArray_projection *projection,
    I32 delta_square_i,
    I32 delta_square_j);

bbFlag bbVertexArray_project(
    bbVertexArray_projection* projection,
    bbVertexArray* vertex_array,
    bbPixelBuffer* in_buffer,
    bbPixelBuffer* out_buffer);


#endif//BB_VERTEX_ARRAY_PROJECT_H