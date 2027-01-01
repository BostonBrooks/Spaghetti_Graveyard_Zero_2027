

#include "engine/graphics/rendering_pipelines/bbRenderingPipeline_resizeWindow.h"
#include "engine/common/bbDiagnostics.h"

///set the resolution for a rendering pipeline that has a windowed pixel buffer
bbFlag bbRenderingPipeline_resizeWindow(bbGraphics_app* graphics_app, U32 i, U32 width, U32 height)
{
    bbRenderingPipeline* window = graphics_app->windows[i];


    bbPixelBuffer* pixel_buffer;
    bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        window->pixel_buffer, (void**)&pixel_buffer);

    pixel_buffer->width = width;
    pixel_buffer->height = height;


    bbTry(bbPixelBuffer_resize(graphics_app, pixel_buffer, width, height));

    return bbSuccess;
}
