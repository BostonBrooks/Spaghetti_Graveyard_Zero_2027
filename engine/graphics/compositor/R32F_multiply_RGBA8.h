#ifndef BB_R32F_times_RGBA8
#define BB_R32F_times_RGBA8

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct {

    GLuint shader_program;

    GLuint scale_location;
    GLuint offset_location;

    float scale;
    float offset;

    GLuint vao;
    GLuint vbo;

} bbCompositor_R32F_multiply_RGBA8;


bbFlag bbCompositor_R32F_multiply_RGBA8_init(
    bbCompositor_R32F_multiply_RGBA8 *compositor,
    float scale, float offset);

bbFlag bbCompose_R32F_multiply_RGBA8(
    bbCompositor_R32F_multiply_RGBA8 *compositor,
    bbPixelBuffer* in_r32f,
    bbPixelBuffer* in_rgba,
    bbPixelBuffer* out_buffer);


#endif //BB_R32F_times_RGBA8