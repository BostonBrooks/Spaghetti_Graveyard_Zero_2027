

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

