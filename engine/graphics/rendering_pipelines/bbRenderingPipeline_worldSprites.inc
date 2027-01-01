#include "engine/graphics/batched_rendering/bbRenderingBuffers.h"

typedef struct bbRenderingPipeline_worldBatch_cl {
    bbRenderingBuffers *rendering_buffers;

    bbWorldSpriteBatchBuffer_element current_batch_element;

    bbSquareCoords camera_square_coords;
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


    //TODO first_vertex -> first instance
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
    float i = draw_buffer_element->map_coords.sub_square.i
    + POINTS_PER_SQUARE *(draw_buffer_element->map_coords.square.i - cl->camera_square_coords.i);
    float j = draw_buffer_element->map_coords.sub_square.j
    + POINTS_PER_SQUARE *(draw_buffer_element->map_coords.square.j - cl->camera_square_coords.j);;
    float k = draw_buffer_element->map_coords.sub_square.k;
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

    bbWorldSpriteVertex batch_element = {
        .i = i,
        .j = j,
        .k = k,
        .u0 = u0,
        .v0 = v0,
        .u1 = u1,
        .v1 = v1,
        .layer = layer,
        .binding = binding
    };

    bbAssert(rendering_buffers->world_vertex_buffer_array.length < 200000);
    bbArray_push(&rendering_buffers->world_vertex_buffer_array, batch_element);


    batch->vertex_count++;

    bbAssert(batch->first_vertex + batch->vertex_count
    == rendering_buffers->world_vertex_buffer_array.length);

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
bbFlag bbRenderingPipeline_batchWorldSprites(bbGraphics_app* graphics_app, bbRenderingPipeline* pipeline, bbSquareCoords camera_square_coords)
{

    bbAssert(graphics_app != NULL && pipeline != NULL);
    bbRenderingBuffers* rendering_buffers = &pipeline->rendering_buffers;

    bbAssert(//rendering_buffers->world_vertex_buffer_array.length == 0 &&
        rendering_buffers->world_batch_buffer_array.length == 0);

    bbRenderingPipeline_worldBatch_cl batch_cl = {0};
    batch_cl.camera_square_coords = camera_square_coords;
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
    sizeof(bbWorldSpriteVertex)* rendering_buffers->world_vertex_buffer_array.length,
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


bbFlag bbRenderingPipeline_renderWorldSprites(
    bbGraphics_app* graphics_app,
    bbRenderingPipeline* pipeline,
    bbPixelBuffer* depth_buffer)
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


        glBindTextureUnit(4,depth_buffer->shared_texture);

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
            glDrawArraysInstancedBaseInstance(
                GL_TRIANGLES,
                0,
                6,
                batch->vertex_count,
                batch->first_vertex);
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


