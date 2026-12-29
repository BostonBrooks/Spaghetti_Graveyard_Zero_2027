#ifndef BB_VERTEX_ARRAY_DEPTH_H
#define BB_VERTEX_ARRAY_DEPTH_H

#include "engine/graphics/vertex_arrays/bbVertexArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
typedef struct bbRenderPass  bbRenderPass;

typedef struct {
    float scale;
    bbSubSquareCoords camera_sub_square;
    I32 delta_square_i;
    I32 delta_square_j;
} bbPass_projectVertexArrayDepth_params;

typedef struct {
    GLuint shader_program;
    GLint buffer_size_id;
    GLint viewport_scale_id;
    GLint camera_sub_square_id;
    GLint delta_square_id;
    bbPass_projectVertexArrayDepth_params params;
} bbPass_projectVertexArrayDepth_struct;


bbFlag bbPass_projectVertexArrayDepth_init(
     bbPass_projectVertexArrayDepth_struct *projection);




bbFlag bbPass_projectVertexArrayDepth_setParams(
    bbRenderPass* render_pass,
    bbPass_projectVertexArrayDepth_params *params);


bbFlag bbPass_projectVertexArrayDepth_setDeltaSquare(
    bbRenderPass* render_pass,
    I32 delta_square_i,
    I32 delta_square_j);

bbFlag bbPass_projectVertexArrayDepth(
    bbRenderPass* render_passes,
    bbVertexArray* vertex_array,
    bbPixelBuffer* out_buffer);


#endif //BB_VERTEX_ARRAY_DEPTH_H