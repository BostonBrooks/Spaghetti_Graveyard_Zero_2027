#ifndef BB_PASS_FOG_H
#define BB_PASS_FOG_H


#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct bbRenderPass bbRenderPass;

typedef struct {

    GLuint shader_program;


    GLuint fog_start_location;
    GLuint fog_end_location;
    GLuint fog_colour_location;

    float fog_start;
    float fog_density;
    GLfloat fog_colour[4];

    GLuint vao;
    GLuint vbo;

} bbPass_fog_struct;


bbFlag bbPass_fog_init(
    bbPass_fog_struct *compositor,
    float fog_start,
    float fog_density,
    const GLfloat fog_colour[4]);


bbFlag bbPass_fog(
    bbRenderPass* render_pass,
    bbPixelBuffer* in_r32f,
    bbPixelBuffer* in_rgba,
    bbPixelBuffer* out_buffer);


#endif //BB_PASS_FOG_H