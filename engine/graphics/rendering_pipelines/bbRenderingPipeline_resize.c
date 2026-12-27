

#include "engine/graphics/rendering_pipelines/bbRenderingPipeline_resize.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/pixel_buffers/bbPixelBufferWindow.h"

bbFlag bbRenderingPipeline_resize(bbGraphics_app* graphics_app, U32 i, U32 width, U32 height)
{
    bbRenderingPipeline* window = graphics_app->windows[i];
    window->pixel_buffer.width = width;
    window->pixel_buffer.height = height;


    bbTry(bbPixelBuffer_resizeWindow(graphics_app, &window->pixel_buffer, width, height));

    return bbSuccess;
}
