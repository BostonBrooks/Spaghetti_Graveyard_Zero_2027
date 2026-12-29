#ifndef BB_R32F_times_RGBA8
#define BB_R32F_times_RGBA8

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct bbRenderPass bbRenderPass;

typedef struct {

    GLuint shader_program;

    GLuint scale_location;
    GLuint offset_location;

    float scale;
    float offset;

    GLuint vao;
    GLuint vbo;

} bbPass_R32F_multiply_RGBA8_struct;


bbFlag bbPass_R32F_multiply_RGBA8_init(
    bbPass_R32F_multiply_RGBA8_struct *compositor,
    float scale, float offset);

bbFlag bbPass_R32F_multiply_RGBA8(
    bbRenderPass* render_pass,
    bbPixelBuffer* in_r32f,
    bbPixelBuffer* in_rgba,
    bbPixelBuffer* out_buffer);


#endif //BB_R32F_times_RGBA8