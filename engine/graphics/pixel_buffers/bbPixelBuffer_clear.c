#include "engine/graphics/pixel_buffers/bbPixelBuffer_clear.h"

bbFlag bbPixelBuffer_clear(bbPixelBuffer *pixelBuffer,
    float R, float G, float B, float A)
{
    GLfloat values[4] = {R, G, B, A};

    glClearNamedFramebufferfv(
        pixelBuffer->shared_fbo,
        GL_COLOR,
        0,
        values);

    return bbSuccess;
}