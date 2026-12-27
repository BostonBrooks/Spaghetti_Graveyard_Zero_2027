#include "engine/graphics/rendering_pipelines/bbRenderingPipeline.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/bbGraphics_app.h"
#include "engine/graphics/pixel_buffers/bbPixelBufferWindow.h"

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

    bbStr_setStr(pipeline->name, name, KEY_LENGTH);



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

typedef struct bbRenderingPipeline_batch_cl {
    bbRenderingBuffers *rendering_buffers;
} bbRenderingPipeline_batch_cl;

bbFlag bbRenderingPipeline_batchSprites_fn (bbDrawBuffer_element* draw_buffer_element, bbRenderingPipeline_batch_cl* cl)
{

    bbRenderingBuffers *rendering_buffers = cl->rendering_buffers;

    float vertices[] = {
        // Position   // UV
        draw_buffer_element->x0, draw_buffer_element->y0, draw_buffer_element->u0, draw_buffer_element->v0,
        draw_buffer_element->x1, draw_buffer_element->y0, draw_buffer_element->u1, draw_buffer_element->v0,
        draw_buffer_element->x0, draw_buffer_element->y1, draw_buffer_element->u0, draw_buffer_element->v1,
        draw_buffer_element->x1, draw_buffer_element->y0, draw_buffer_element->u1, draw_buffer_element->v0,
        draw_buffer_element->x0, draw_buffer_element->y1, draw_buffer_element->u0, draw_buffer_element->v1,
        draw_buffer_element->x1, draw_buffer_element->y1, draw_buffer_element->u1, draw_buffer_element->v1
    };
    bbVertexBuffer_element batch_element;

    memcpy(&batch_element,vertices,sizeof(bbVertexBuffer_element));

    bbArray_push(&rendering_buffers->vertex_buffer_array, batch_element);
    bbAssert(rendering_buffers->vertex_buffer_array.length < 200000);

    return bbSuccess;

}

///convert draw calls into vertex array in preparation for sending to gpu
bbFlag bbRenderingPipeline_batchSprites(bbGraphics_app* graphics_app, U32 index)
{

    bbRenderingPipeline* pipeline = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;


    bbRenderingPipeline_batch_cl batch_cl;
    batch_cl.rendering_buffers = rendering_buffers;

    bbArray_forEach(&rendering_buffers->draw_buffer_array, bbRenderingPipeline_batchSprites_fn, &batch_cl);


    //bbDebug("%u quads batched\n", rendering_buffers->vertex_buffer_array.length);

    return bbSuccess;
}



bbFlag bbRenderingPipelines_batchSprites(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbRenderingPipeline_batchSprites(graphics_app, i);
        }
    }

    return bbSuccess;
}



bbFlag bbRenderingPipeline_renderSprites(bbGraphics_app* graphics_app, U32 index)
{

    bbRenderingPipeline* pipeline = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;
    bbRenderingEnvironment* rendering_environment = &pipeline->rendering_environment;


    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        pipeline->pixel_buffer, (void**)&pixel_buffer));


    sfBool active = sfContext_setActive(graphics_app->default_context, sfTrue);
    bbAssert(active, "Failed to activate graphics context\n");

    glUseProgram(rendering_environment->program);
    glBindFramebuffer(GL_FRAMEBUFFER, pixel_buffer->shared_fbo);
    glViewport(0, 0, pixel_buffer->width, pixel_buffer->height);

    // TODO clear the frame buffer?
    // glClearColor(0.2f, 0.2f, 0.2f, 1.f);
    // glClear(GL_COLOR_BUFFER_BIT);

    if (rendering_buffers->vertex_buffer_array.length > 0) {
        glNamedBufferSubData(
         rendering_environment->vbo,
     0,
    sizeof(bbVertexBuffer_element)* rendering_buffers->vertex_buffer_array.length,
    rendering_buffers->vertex_buffer_array.data
    );




        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        //bbHack("We only use one texture unit and array layer\n");
        glBindTextureUnit(0, rendering_buffers->draw_buffer_array.data[0].texture_array);
        glUniform1i(rendering_environment->layer_location, rendering_buffers->draw_buffer_array.data[0].array_layer);
        glBindVertexArray(rendering_environment->vao);
        glDrawArrays(
            GL_TRIANGLES,
            0,
            6 * rendering_buffers->vertex_buffer_array.length);

        //bbDebug("Rendered to FBO in the shared context\n");
    }
    bbRenderingBuffers_clear(rendering_buffers);

    return bbSuccess;
}



bbFlag bbRenderingPipelines_renderSprites(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbRenderingPipeline_renderSprites(graphics_app, i);
        }
    }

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


typedef struct bbRenderingPipeline_drawPixelBuffer_cl {
    bbGraphics_app* graphics_app;
    bbRenderingPipeline *pipeline;
} bbRenderingPipeline_cl;

bbFlag bbRenderingPipeline_drawPixelBuffer_fn (bbPixelBuffer_element* element, bbRenderingPipeline_cl* cl) {


    bbRenderingPipeline* pipeline = cl->pipeline;
    bbHandle pixel_buffer_handle = element->pixel_buffer;
    bbRenderingEnvironment* rendering_environment = &pipeline->rendering_environment;
    bbGraphics_app* graphics_app = cl->graphics_app;

    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(
        graphics_app->pixel_buffers.pool,
        pixel_buffer_handle,
        (void**)&pixel_buffer));

    float vertices[] = {
        // Position   // UV
        element->x0, element->y0, element->u0, element->v0,
        element->x1, element->y0, element->u1, element->v0,
        element->x0, element->y1, element->u0, element->v1,
        element->x1, element->y0, element->u1, element->v0,
        element->x0, element->y1, element->u0, element->v1,
        element->x1, element->y1, element->u1, element->v1
    };




    //bbHack("Program is expecting a texture array\n");
    glBindTextureUnit(0, pixel_buffer->shared_texture);

    glNamedBufferSubData(
    rendering_environment->vbo,
    0,
    sizeof(vertices),
    vertices);

    glDrawArrays(GL_TRIANGLES,0,6);

    return bbSuccess;
}

bbFlag bbRenderingPipeline_drawPixelBuffers(bbGraphics_app* graphics_app, U32 index)
{
    bbRenderingPipeline* pipeline = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;


    bbRenderingPipeline_cl batch_cl;
    batch_cl.pipeline = pipeline;
    batch_cl.graphics_app = graphics_app;



    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        pipeline->pixel_buffer, (void**)&pixel_buffer));

    bbAssert(sfContext_setActive(graphics_app->default_context, sfTrue));


    glUseProgram(pipeline->rendering_environment.pixel_buffer_program);
    glBindFramebuffer(GL_FRAMEBUFFER, pixel_buffer->shared_fbo);
    glViewport(0, 0, pixel_buffer->width, pixel_buffer->height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindVertexArray(pipeline->rendering_environment.vao);
    bbArray_forEach(&rendering_buffers->pixel_buffer_array, bbRenderingPipeline_drawPixelBuffer_fn, &batch_cl);

    return bbSuccess;
}
bbFlag bbRenderingPipelines_drawPixelBuffers(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbRenderingPipeline_drawPixelBuffers(graphics_app, i);
        }
    }

    return bbSuccess;
}