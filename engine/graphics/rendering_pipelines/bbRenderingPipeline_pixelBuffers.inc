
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
