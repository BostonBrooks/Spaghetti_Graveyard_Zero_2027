#include "engine/graphics/rendering_pipelines/bbRenderingPipeline.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/bbGraphics_app.h"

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


typedef struct bbRenderingPipeline_drawPixelBuffer_cl {
    bbGraphics_app* graphics_app;
    bbRenderingPipeline *pipeline;
} bbRenderingPipeline_cl;

bbFlag bbRenderingPipeline_drawPixelBuffer_fn (bbPixelDrawBuffer_element* element, bbRenderingPipeline_cl* cl) {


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
    rendering_environment->pixelbuffer_vbo,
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

    glBindVertexArray(pipeline->rendering_environment.pixelbuffer_vao);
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


typedef struct bbRenderingPipeline_widgetBatch_cl {
    bbRenderingBuffers *rendering_buffers;

    bbWidgetSpriteBatchBuffer_element current_batch_element;
} bbRenderingPipeline_widgetBatch_cl;

static U32 bbRenderingPipeline_getWidgetBinding(
    bbRenderingPipeline_widgetBatch_cl *cl,
    GLuint texture_array)
{


    bbRenderingBuffers *rendering_buffers = cl->rendering_buffers;

    bbWidgetSpriteBatchBuffer_element *batch =
        &cl->current_batch_element;

    for (U32 i = 0; i < batch->binding_count; i++)
    {
        if (batch->textures[i] == texture_array)
            return i;
    }

    if (batch->binding_count == rendering_buffers->max_bindings)
        return rendering_buffers->max_bindings;

    U32 binding = batch->binding_count++;
    batch->textures[binding] = texture_array;

    return binding;
}

static bbFlag bbRenderingPipeline_flushWidgetBatch(bbRenderingPipeline_widgetBatch_cl *cl)
{
    bbRenderingBuffers* rendering_buffers = cl->rendering_buffers;
    bbWidgetSpriteBatchBuffer_element* batch = &cl->current_batch_element;

    if (batch->vertex_count == 0)
        return bbSuccess;

    U32 first_vertex = batch->first_vertex + batch->vertex_count;

    bbArray_push(&rendering_buffers->widget_batch_buffer_array, *batch);

    *batch = (bbWidgetSpriteBatchBuffer_element){0};

    batch->first_vertex = first_vertex;

    return bbSuccess;
}


bbFlag bbRenderingPipeline_batchWidgetSprites_fn (bbWidgetDrawBuffer_element* draw_buffer_element, bbRenderingPipeline_widgetBatch_cl* cl)
{

    bbRenderingBuffers *rendering_buffers = cl->rendering_buffers;
    bbWidgetSpriteBatchBuffer_element* batch = &cl->current_batch_element;

    float x0 = draw_buffer_element->x0;
    float y0 = draw_buffer_element->y0;
    float x1 = draw_buffer_element->x1;
    float y1 = draw_buffer_element->y1;
    float u0 = draw_buffer_element->u0;
    float v0 = draw_buffer_element->v0;
    float u1 = draw_buffer_element->u1;
    float v1 = draw_buffer_element->v1;
    GLuint texture_array = draw_buffer_element->texture_array;
    U32 layer = draw_buffer_element->array_layer;

    U32 binding = bbRenderingPipeline_getWidgetBinding(cl, texture_array);

    if (binding == rendering_buffers->max_bindings)
    {
        bbRenderingPipeline_flushWidgetBatch(cl);
        binding = bbRenderingPipeline_getWidgetBinding(cl, texture_array);
    }

    bbAssert(binding < rendering_buffers->max_bindings);

    bbWidgetSpriteVertexBuffer_element batch_element = {
        .vertices = {
            {x0, y0, u0, v0, layer, binding},
            {x1, y0, u1, v0, layer, binding},
            {x0, y1, u0, v1, layer, binding},
            {x1, y0, u1, v0, layer, binding},
            {x0, y1, u0, v1, layer, binding},
            {x1, y1, u1, v1, layer, binding}
        }
    };

    bbAssert(rendering_buffers->widget_vertex_buffer_array.length < 200000);
    bbArray_push(&rendering_buffers->widget_vertex_buffer_array, batch_element);


    batch->vertex_count += 6;

    bbAssert(batch->first_vertex + batch->vertex_count
    == rendering_buffers->widget_vertex_buffer_array.length * 6);

    return bbSuccess;
}

/// Convert sprite draw instructions into vertices and texture binding batches.
bbFlag bbRenderingPipeline_batchWidgetSprites(bbGraphics_app* graphics_app, U32 index)
{

    bbRenderingPipeline* pipeline = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;

    bbAssert(rendering_buffers->widget_vertex_buffer_array.length == 0 &&
        rendering_buffers->widget_batch_buffer_array.length == 0);

    bbRenderingPipeline_widgetBatch_cl batch_cl = {0};
    batch_cl.rendering_buffers = rendering_buffers;

    bbArray_forEach(&rendering_buffers->widget_draw_buffer_array, bbRenderingPipeline_batchWidgetSprites_fn, &batch_cl);


    bbRenderingPipeline_flushWidgetBatch(&batch_cl);


    return bbSuccess;
}



bbFlag bbRenderingPipelines_batchWidgetSprites(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbRenderingPipeline_batchWidgetSprites(graphics_app, i);
        }
    }

    return bbSuccess;
}



bbFlag bbRenderingPipeline_renderWidgetSprites(bbGraphics_app* graphics_app, U32 index)
{

    bbRenderingPipeline* pipeline = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;
    bbRenderingEnvironment* rendering_environment = &pipeline->rendering_environment;


    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        pipeline->pixel_buffer, (void**)&pixel_buffer));


    sfBool active = sfContext_setActive(graphics_app->default_context, sfTrue);
    bbAssert(active, "Failed to activate graphics context\n");

    glUseProgram(rendering_environment->widget_program);
    glBindFramebuffer(GL_FRAMEBUFFER, pixel_buffer->shared_fbo);
    glViewport(0, 0, pixel_buffer->width, pixel_buffer->height);


    if (rendering_buffers->widget_vertex_buffer_array.length > 0) {
        glNamedBufferSubData(
         rendering_environment->widget_vbo,
     0,
    sizeof(bbWidgetSpriteVertexBuffer_element)* rendering_buffers->widget_vertex_buffer_array.length,
    rendering_buffers->widget_vertex_buffer_array.data
    );




        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindVertexArray(rendering_environment->widget_vao);

        for (U32 i = 0; i < rendering_buffers->widget_batch_buffer_array.length; i++)
        {
            bbWidgetSpriteBatchBuffer_element *batch =
                &rendering_buffers->widget_batch_buffer_array.data[i];

            for (U32 j = 0; j < batch->binding_count; j++)
            {
                glBindTextureUnit(j, batch->textures[j]);
            }

            glDrawArrays(
                GL_TRIANGLES,
                batch->first_vertex,
                batch->vertex_count);
        }

        //bbDebug("Rendered to FBO in the shared context\n");
    }

    return bbSuccess;
}



bbFlag bbRenderingPipelines_renderWidgetSprites(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbRenderingPipeline_renderWidgetSprites(graphics_app, i);
        }
    }

    return bbSuccess;
}



typedef struct bbRenderingPipeline_worldBatch_cl {
    bbRenderingBuffers *rendering_buffers;

    bbWorldSpriteBatchBuffer_element current_batch_element;
} bbRenderingPipeline_worldBatch_cl;

static U32 bbRenderingPipeline_getWorldBinding(
    bbRenderingPipeline_worldBatch_cl *cl,
    GLuint texture_array)
{


    bbRenderingBuffers *rendering_buffers = cl->rendering_buffers;

    bbWorldSpriteBatchBuffer_element *batch =
        &cl->current_batch_element;

    for (U32 i = 0; i < batch->binding_count; i++)
    {
        if (batch->textures[i] == texture_array)
            return i;
    }

    if (batch->binding_count == rendering_buffers->max_bindings)
        return rendering_buffers->max_bindings;

    U32 binding = batch->binding_count++;
    batch->textures[binding] = texture_array;

    return binding;
}

static bbFlag bbRenderingPipeline_flushWorldBatch(bbRenderingPipeline_worldBatch_cl *cl)
{
    bbRenderingBuffers* rendering_buffers = cl->rendering_buffers;
    bbWorldSpriteBatchBuffer_element* batch = &cl->current_batch_element;

    if (batch->vertex_count == 0)
        return bbSuccess;

    U32 first_vertex = batch->first_vertex + batch->vertex_count;

    bbArray_push(&rendering_buffers->world_batch_buffer_array, *batch);

    *batch = (bbWorldSpriteBatchBuffer_element){0};

    batch->first_vertex = first_vertex;

    return bbSuccess;
}


bbFlag bbRenderingPipeline_batchWorldSprites_fn (bbWorldDrawBuffer_element* draw_buffer_element, bbRenderingPipeline_worldBatch_cl* cl)
{

    bbRenderingBuffers *rendering_buffers = cl->rendering_buffers;
    bbWorldSpriteBatchBuffer_element* batch = &cl->current_batch_element;

    float x0 = draw_buffer_element->x0;
    float y0 = draw_buffer_element->y0;
    float x1 = draw_buffer_element->x1;
    float y1 = draw_buffer_element->y1;
    float u0 = draw_buffer_element->u0;
    float v0 = draw_buffer_element->v0;
    float u1 = draw_buffer_element->u1;
    float v1 = draw_buffer_element->v1;
    GLuint texture_array = draw_buffer_element->texture_array;
    U32 layer = draw_buffer_element->array_layer;

    U32 binding = bbRenderingPipeline_getWorldBinding(cl, texture_array);

    if (binding == rendering_buffers->max_bindings)
    {
        bbRenderingPipeline_flushWorldBatch(cl);
        binding = bbRenderingPipeline_getWorldBinding(cl, texture_array);
    }

    bbAssert(binding < rendering_buffers->max_bindings);

    bbWorldSpriteVertexBuffer_element batch_element = {
        .vertices = {
            {x0, y0, u0, v0, layer, binding},
            {x1, y0, u1, v0, layer, binding},
            {x0, y1, u0, v1, layer, binding},
            {x1, y0, u1, v0, layer, binding},
            {x0, y1, u0, v1, layer, binding},
            {x1, y1, u1, v1, layer, binding}
        }
    };

    bbAssert(rendering_buffers->world_vertex_buffer_array.length < 200000);
    bbArray_push(&rendering_buffers->world_vertex_buffer_array, batch_element);


    batch->vertex_count += 6;

    bbAssert(batch->first_vertex + batch->vertex_count
    == rendering_buffers->world_vertex_buffer_array.length * 6);

    return bbSuccess;
}

/// Convert sprite draw instructions into vertices and texture binding batches.
bbFlag bbRenderingPipeline_batchWorldSpritesIndex(bbGraphics_app* graphics_app, U32 index)
{

    bbRenderingPipeline* pipeline = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;

    bbAssert(rendering_buffers->world_vertex_buffer_array.length == 0 &&
        rendering_buffers->world_batch_buffer_array.length == 0);

    bbRenderingPipeline_worldBatch_cl batch_cl = {0};
    batch_cl.rendering_buffers = rendering_buffers;

    //bbDebug("rendering_buffers->world_draw_buffer_array.length = %u\n",
    //rendering_buffers->world_draw_buffer_array.length);

    bbArray_forEach(&rendering_buffers->world_draw_buffer_array, bbRenderingPipeline_batchWorldSprites_fn, &batch_cl);


    bbRenderingPipeline_flushWorldBatch(&batch_cl);

    //bbDebug("rendering_buffers->world_vertex_buffer_array.length = %u\n",
    //    rendering_buffers->world_vertex_buffer_array.length);

    return bbSuccess;
}


/// Convert sprite draw instructions into vertices and texture binding batches.
bbFlag bbRenderingPipeline_batchWorldSprites(bbGraphics_app* graphics_app, bbRenderingPipeline* pipeline)
{

    bbAssert(graphics_app != NULL && pipeline != NULL);
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;

    bbAssert(//rendering_buffers->world_vertex_buffer_array.length == 0 &&
        rendering_buffers->world_batch_buffer_array.length == 0);

    bbRenderingPipeline_worldBatch_cl batch_cl = {0};
    batch_cl.rendering_buffers = rendering_buffers;

    //bbDebug("rendering_buffers->world_draw_buffer_array.length = %u\n",
    //rendering_buffers->world_draw_buffer_array.length);

    bbArray_forEach(&rendering_buffers->world_draw_buffer_array, bbRenderingPipeline_batchWorldSprites_fn, &batch_cl);


    bbRenderingPipeline_flushWorldBatch(&batch_cl);

    //bbDebug("rendering_buffers->world_vertex_buffer_array.length = %u\n",
    //    rendering_buffers->world_vertex_buffer_array.length);

    return bbSuccess;
}

bbFlag bbRenderingPipelines_batchWorldSprites(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbRenderingPipeline_batchWorldSpritesIndex(graphics_app, i);
        }
    }

    return bbSuccess;
}



bbFlag bbRenderingPipeline_renderWorldSpritesIndex(bbGraphics_app* graphics_app, U32 index)
{

    bbRenderingPipeline* pipeline = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;
    bbRenderingEnvironment* rendering_environment = &pipeline->rendering_environment;

    //bbDebug("rendering_buffers->world_vertex_buffer_array.length = %u\n",
    //    rendering_buffers->world_vertex_buffer_array.length);

    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        pipeline->pixel_buffer, (void**)&pixel_buffer));


    sfBool active = sfContext_setActive(graphics_app->default_context, sfTrue);
    bbAssert(active, "Failed to activate graphics context\n");

    glUseProgram(rendering_environment->world_program);
    glBindFramebuffer(GL_FRAMEBUFFER, pixel_buffer->shared_fbo);
    glViewport(0, 0, pixel_buffer->width, pixel_buffer->height);


    if (rendering_buffers->world_vertex_buffer_array.length > 0) {
        glNamedBufferSubData(
         rendering_environment->world_vbo,
     0,
    sizeof(bbWidgetSpriteVertexBuffer_element)* rendering_buffers->world_vertex_buffer_array.length,
    rendering_buffers->world_vertex_buffer_array.data
    );




        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindVertexArray(rendering_environment->world_vao);

        for (U32 i = 0; i < rendering_buffers->world_batch_buffer_array.length; i++)
        {
            bbWorldSpriteBatchBuffer_element *batch =
                &rendering_buffers->world_batch_buffer_array.data[i];

            for (U32 j = 0; j < batch->binding_count; j++)
            {
                glBindTextureUnit(j, batch->textures[j]);
            }

            glDrawArrays(
                GL_TRIANGLES,
                batch->first_vertex,
                batch->vertex_count);
        }

        //bbDebug("Rendered to FBO in the shared context\n");
    }

    return bbSuccess;
}


bbFlag bbRenderingPipeline_renderWorldSprites(bbGraphics_app* graphics_app, bbRenderingPipeline* pipeline)
{

    bbAssert(graphics_app != NULL && pipeline != NULL);
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;
    bbRenderingEnvironment* rendering_environment = &pipeline->rendering_environment;

    //bbDebug("rendering_buffers->world_vertex_buffer_array.length = %u\n",
    //    rendering_buffers->world_vertex_buffer_array.length);

    bbPixelBuffer* pixel_buffer;
    bbTry(bbSegmentedPool_lookup(graphics_app->pixel_buffers.pool,
        pipeline->pixel_buffer, (void**)&pixel_buffer));


    sfBool active = sfContext_setActive(graphics_app->default_context, sfTrue);
    bbAssert(active, "Failed to activate graphics context\n");

    glUseProgram(rendering_environment->world_program);
    glBindFramebuffer(GL_FRAMEBUFFER, pixel_buffer->shared_fbo);
    glViewport(0, 0, pixel_buffer->width, pixel_buffer->height);


    if (rendering_buffers->world_vertex_buffer_array.length > 0) {
        glNamedBufferSubData(
         rendering_environment->world_vbo,
     0,
    sizeof(bbWidgetSpriteVertexBuffer_element)* rendering_buffers->world_vertex_buffer_array.length,
    rendering_buffers->world_vertex_buffer_array.data
    );




        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glBindVertexArray(rendering_environment->world_vao);

        for (U32 i = 0; i < rendering_buffers->world_batch_buffer_array.length; i++)
        {
            bbWorldSpriteBatchBuffer_element *batch =
                &rendering_buffers->world_batch_buffer_array.data[i];

            for (U32 j = 0; j < batch->binding_count; j++)
            {
                glBindTextureUnit(j, batch->textures[j]);
            }

            glDrawArrays(
                GL_TRIANGLES,
                batch->first_vertex,
                batch->vertex_count);
        }

        //bbDebug("Rendered to FBO in the shared context\n");
    }

    return bbSuccess;
}


bbFlag bbRenderingPipelines_renderWorldSprites(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbRenderingPipeline_renderWorldSpritesIndex(graphics_app, i);
        }
    }

    return bbSuccess;
}


