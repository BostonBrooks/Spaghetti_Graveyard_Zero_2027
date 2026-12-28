#ifndef BB_R32F_to_RGBA8
#define BB_R32F_to_RGBA8

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct {

    GLuint shader_program;

    GLuint maximum_location;
    GLuint minimum_location;

    float maximum;
    float minimum;

    GLuint vao;
    GLuint vbo;

} bbCompositor_R32F_to_RGBA8;


bbFlag bbCompositor_R32F_to_RGBA8_init(
    bbCompositor_R32F_to_RGBA8 *compositor,
    float minimum, float maximum);

bbFlag bbCompose_R32F_to_RGBA8(
    bbCompositor_R32F_to_RGBA8 *compositor,
    bbPixelBuffer* in_buffer,
    bbPixelBuffer* out_buffer);


#endif //BB_R32F_to_RGBA8