#include "engine/graphics/windows/bbGraphicsWindow.h"
#include "engine/graphics/render_targets/bbRenderTargets.h"
#include "engine/graphics/bbGraphics_app.h"
#include "engine/graphics/render_targets/bbRenderTargetWindow.h"

bbFlag bbGraphicsWindow_new(
    bbGraphics_app* graphics_app,
    bbGraphicsWindow** graphics_window,
    U32 index, U32 width, U32 height, char* name) {

    bbAssert(graphics_app != NULL);
    bbAssert(index < BB_MAX_WINDOWS);

    bbAssert(graphics_app->windows[index] == NULL);

    bbGraphicsWindow* window =
        malloc(sizeof(bbGraphicsWindow));

    bbAssert(window != NULL);

    window->width = width;
    window->height = height;
    bbStr_setStr(window->name, name, KEY_LENGTH);



    bbTry( bbRenderingBuffers_init(&window->rendering_buffers));
    bbTry(bbRenderingEnvironment_init(graphics_app, &window->rendering_environment));
    bbTry(
        bbRenderTarget_initWindow(
            graphics_app,
            &window->render_target,
            width,
            height,
            name)
        );

    graphics_app->windows[index] = window;
    if (graphics_window != NULL) {*graphics_window = window;}
    return bbSuccess;
}

typedef struct bbGraphicsWindow_batch_cl {
    bbRenderingBuffers *rendering_buffers;
} bbGraphicsWindow_batch_cl;

bbFlag bbGraphicsWindow_batch_fn (bbDrawBuffer_element* draw_buffer_element, bbGraphicsWindow_batch_cl* cl)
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
bbFlag bbGraphicsWindow_batch(bbGraphics_app* graphics_app, U32 index)
{

    bbGraphicsWindow* window = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &window->rendering_buffers;


    bbGraphicsWindow_batch_cl batch_cl;
    batch_cl.rendering_buffers = rendering_buffers;

    bbArray_forEach(&rendering_buffers->draw_buffer_array, bbGraphicsWindow_batch_fn, &batch_cl);


    //bbDebug("%u quads batched\n", rendering_buffers->vertex_buffer_array.length);

    return bbSuccess;
}



bbFlag bbGraphicsWindows_batch(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbGraphicsWindow_batch(graphics_app, i);
        }
    }

    return bbSuccess;
}



bbFlag bbGraphicsWindow_render(bbGraphics_app* graphics_app, U32 index)
{

    bbGraphicsWindow* window = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &window->rendering_buffers;
    bbRenderingEnvironment* rendering_environment = &window->rendering_environment;
    bbRenderTarget* target = &window->render_target;

    sfBool active = sfContext_setActive(graphics_app->default_context, sfTrue);
    bbAssert(active, "Failed to activate graphics context\n");

    glUseProgram(rendering_environment->program);
    glBindFramebuffer(GL_FRAMEBUFFER, target->shared_fbo);
    glViewport(0, 0, window->width, window->height);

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



bbFlag bbGraphicsWindows_render(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbGraphicsWindow_render(graphics_app, i);
        }
    }

    return bbSuccess;
}


bbFlag bbGraphicsWindow_display(bbGraphics_app* graphics_app, U32 index)
{

    bbGraphicsWindow* window = graphics_app->windows[index];
    bbRenderTarget* target = &window->render_target;

    sfWindow_setActive(target->window, sfTrue);

    glBlitNamedFramebuffer(
    target->local_fbo, 0,
    0, 0, window->width, window->height,
    0, 0, window->width, window->height,
    GL_COLOR_BUFFER_BIT, GL_NEAREST);

    sfWindow_display(window->render_target.window);

    sfContext_setActive(graphics_app->default_context, sfTrue);

    //bbDebug("Rendered to window from the local context\n");

    return bbSuccess;

}
bbFlag bbGraphicsWindows_display(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbGraphicsWindow_display(graphics_app, i);
        }
    }

    return bbSuccess;
}


bbFlag bbGraphicsWindow_setUnimited(bbGraphics_app* graphics_app, U32 index)
{
    bbGraphicsWindow* window = graphics_app->windows[index];

    sfWindow_setActive(window->render_target.window, sfTrue);
    sfWindow_setVerticalSyncEnabled(window->render_target.window, sfFalse);
    sfWindow_setFramerateLimit(window->render_target.window,0);

    sfContext_setActive(graphics_app->default_context, sfTrue);

    return bbSuccess;
}


typedef struct bbGraphicsWindow_viewport_cl {
    bbGraphics_app* graphics_app;
    bbGraphicsWindow *window;
} bbGraphicsWindow_viewport_cl;

bbFlag bbGraphicsWindow_viewport_fn (bbViewportBuffer_element* element, bbGraphicsWindow_viewport_cl* cl) {


    bbGraphicsWindow* window = cl->window;
    bbHandle offscreen_buffer_handle = element->source_render_target;
    bbRenderingEnvironment* rendering_environment = &window->rendering_environment;
    bbGraphics_app* graphics_app = cl->graphics_app;

    bbRenderTarget* offscreen_buffer;
    bbTry(bbSegmentedPool_lookup(
        graphics_app->offscreen_buffers.pool,
        offscreen_buffer_handle,
        (void**)&offscreen_buffer));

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
    glBindTextureUnit(0, offscreen_buffer->shared_texture);

    glNamedBufferSubData(
    rendering_environment->vbo,
    0,
    sizeof(vertices),
    vertices);

    glDrawArrays(GL_TRIANGLES,0,6);

    return bbSuccess;
}

bbFlag bbGraphicsWindow_drawViewport(bbGraphics_app* graphics_app, U32 index)
{
    bbGraphicsWindow* window = graphics_app->windows[index];
    bbRenderingBuffers* rendering_buffers = &window->rendering_buffers;


    bbGraphicsWindow_viewport_cl batch_cl;
    batch_cl.window = window;
    batch_cl.graphics_app = graphics_app;


    bbAssert(sfContext_setActive(graphics_app->default_context, sfTrue));


    glUseProgram(window->rendering_environment.viewport_program);
    glBindFramebuffer(GL_FRAMEBUFFER, window->render_target.shared_fbo);
    glViewport(0, 0, window->width, window->height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindVertexArray(window->rendering_environment.vao);
    bbArray_forEach(&rendering_buffers->viewport_buffer_array, bbGraphicsWindow_viewport_fn, &batch_cl);

    return bbSuccess;
}
bbFlag bbGraphicsWindows_drawViewport(bbGraphics_app* graphics_app)
{
    for(U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        if (graphics_app->windows[i] != NULL)
        {
            bbGraphicsWindow_drawViewport(graphics_app, i);
        }
    }

    return bbSuccess;
}