#ifndef BB_R32F_to_RGBA8
#define BB_R32F_to_RGBA8

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
typedef struct bbRenderPass bbRenderPass;

typedef struct {

    GLuint shader_program;

    GLuint maximum_location;
    GLuint minimum_location;

    float maximum;
    float minimum;

    GLuint vao;
    GLuint vbo;

} bbPass_R32F_to_RGBA8_struct;


bbFlag bbPass_R32F_to_RGBA8_init(
    bbPass_R32F_to_RGBA8_struct *compositor,
    float minimum, float maximum);

bbFlag bbPass_R32F_to_RGBA8(
    bbRenderPass* render_pass,
    bbPixelBuffer* in_buffer,
    bbPixelBuffer* out_buffer);


#endif //BB_R32F_to_RGBA8