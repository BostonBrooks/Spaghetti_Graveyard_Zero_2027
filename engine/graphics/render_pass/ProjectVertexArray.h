#ifndef BB_PROJECT_VERTEX_ARRAY_H
#define BB_PROJECT_VERTEX_ARRAY_H

#include "engine/graphics/vertex_arrays/bbVertexArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
typedef struct bbRenderPass  bbRenderPass;

typedef struct {
    float scale;
    bbSubSquareCoords camera_sub_square;
    I32 delta_square_i;
    I32 delta_square_j;
} bbPass_projectVertexArray_params;

typedef struct {
    GLuint shader_program;
    GLint buffer_size_id;
    GLint viewport_scale_id;
    GLint camera_sub_square_id;
    GLint delta_square_id;
    bbPass_projectVertexArray_params params;
} bbPass_projectVertexArray_struct;


bbFlag bbPass_projectVertexArray_init(
     bbPass_projectVertexArray_struct *projection);




bbFlag bbPass_projectVertexArray_setParams(
    bbRenderPass* render_pass,
    bbPass_projectVertexArray_params *params);


bbFlag bbPass_projectVertexArray_setDeltaSquare(
    bbRenderPass* render_pass,
    I32 delta_square_i,
    I32 delta_square_j);

bbFlag bbPass_projectVertexArray(
    bbRenderPass* render_passes,
    bbVertexArray* vertex_array,
    bbPixelBuffer* in_buffer,
    bbPixelBuffer* out_buffer);


#endif//BB_PROJECT_VERTEX_ARRAY_H