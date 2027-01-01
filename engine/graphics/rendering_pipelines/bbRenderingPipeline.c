#include "engine/graphics/rendering_pipelines/bbRenderingPipeline.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/bbGraphics_app.h"
#include "engine/graphics/rendering_pipelines/bbRenderingPipeline_pixelBuffers.inc"
#include "engine/graphics/rendering_pipelines/bbRenderingPipeline_widgets.inc"
#include "engine/graphics/rendering_pipelines/bbRenderingPipeline_worldSprites.inc"

bbFlag bbRenderingPipeline_newWindow(
    bbGraphics_app* graphics_app,
    bbRenderingPipeline** rendering_pipeline,
    U32 index, U32 width, U32 height, char* name) {

    bbAssert(graphics_app != NULL);
    bbAssert(index < BB_MAX_WINDOWS);

    bbAssert(graphics_app->windows[index] == NULL);

    bbRenderingPipeline* pipeline =
        malloc(sizeof(bbRenderingPipeline));

    bbAssert(pipeline != NULL);

    bbTry( bbRenderingBuffers_init(&pipeline->rendering_buffers));
    bbTry(bbRenderingEnvironment_init(graphics_app, &pipeline->rendering_environment));
    bbTry(
        bbPixelBuffer_newWindow(
            graphics_app,
            &pipeline->pixel_buffer,
            width,
            height,
            name)
        );

    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        pipeline->pixel_buffer, (void**)&pixel_buffer));

    pixel_buffer->width = width;
    pixel_buffer->height = height;

    graphics_app->windows[index] = pipeline;
    if (rendering_pipeline != NULL) {*rendering_pipeline = pipeline;}
    return bbSuccess;
}

bbFlag bbRenderingPipeline_new(
    bbGraphics_app* graphics_app,
    bbRenderingPipeline** rendering_pipeline,
    bbHandle pixel_buffer_handle) {


    bbAssert(graphics_app != NULL && rendering_pipeline != NULL);

    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(
        graphics_app->pixel_buffers.pool,
        pixel_buffer_handle,
        (void**)&pixel_buffer));

    bbRenderingPipeline* pipeline =
    malloc(sizeof(bbRenderingPipeline));

    *pipeline = (bbRenderingPipeline){0};

    bbAssert(pipeline != NULL);

    bbTry( bbRenderingBuffers_init(&pipeline->rendering_buffers));
    bbTry(bbRenderingEnvironment_init(graphics_app, &pipeline->rendering_environment));

    pipeline->pixel_buffer = pixel_buffer_handle;


    *rendering_pipeline = pipeline;

    return bbSuccess;
}



bbFlag bbPixelBuffer_displayWindow(bbGraphics_app* graphics_app, U32 index)
{

    bbRenderingPipeline* pipeline = graphics_app->windows[index];


    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        pipeline->pixel_buffer, (void**)&pixel_buffer));

    sfWindow_setActive(pixel_buffer->window, sfTrue);

    glBlitNamedFramebuffer(
    pixel_buffer->local_fbo, 0,
    0, 0, pixel_buffer->width, pixel_buffer->height,
    0, 0, pixel_buffer->width, pixel_buffer->height,
    GL_COLOR_BUFFER_BIT, GL_NEAREST);

    sfWindow_display(pixel_buffer->window);

    sfContext_setActive(graphics_app->default_context, sfTrue);

    //bbDebug("Rendered to window from the local context\n");

    return bbSuccess;

}
bbFlag bbPixelBuffers_displayWindow(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbPixelBuffer_displayWindow(graphics_app, i);
        }
    }

    return bbSuccess;
}

///Set unlimited framerate for a windowed pixel buffer
bbFlag bbPixelBuffer_setUnlimited(bbGraphics_app* graphics_app, U32 index)
{
    bbRenderingPipeline* pipeline = graphics_app->windows[index];


    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        pipeline->pixel_buffer, (void**)&pixel_buffer));


    sfWindow_setActive(pixel_buffer->window, sfTrue);
    sfWindow_setVerticalSyncEnabled(pixel_buffer->window, sfFalse);
    sfWindow_setFramerateLimit(pixel_buffer->window,0);

    sfContext_setActive(graphics_app->default_context, sfTrue);

    return bbSuccess;
}

