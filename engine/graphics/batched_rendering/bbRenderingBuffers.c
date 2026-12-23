

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbScreenCoords.h"
#include "engine/gui/batched_rendering/bbRenderingBuffers.h"

#include "engine/graphics/windows/bbGraphicsWindow.h"


bbFlag bbRenderingBuffers_init(bbRenderingBuffers* rendering_buffers) {
    bbArray_init(&rendering_buffers->draw_buffer_array);
    bbArray_init(&rendering_buffers->vertex_buffer_array);
}



bbFlag test_render_func(
    bbDrawBuffer_element* draw_buffer_element,
    bb_rendering_cl* draw_cl);

bbFlag bbRenderingBuffers_render(bbRenderingBuffers *rendering_buffers,
                                 bbRenderingEnvironment *rendering_environment,
                                 bbGUI_app* gui_app, U32 window_index) {
    bbWindow *window = &gui_app->windows[window_index];

    bbDrawFunction_cl draw_cl;

    draw_cl.window = window->graphics_window->window;
    draw_cl.widgets = &gui_app->widgets;
    draw_cl.gui_app = gui_app;
    draw_cl.window_height = window->height;
    draw_cl.window_width = window->width;
    draw_cl.rendering_buffers = rendering_buffers;

    bb_rendering_cl rendering_cl;
    rendering_cl.draw_cl = &draw_cl;
    rendering_cl.rendering_buffers = rendering_buffers;
    rendering_cl.rendering_environment = rendering_environment;

    sfBool active = sfWindow_setActive(window->graphics_window->window, sfTrue);
    //bbDebug("active = %d\n", active);
    glClearColor(0.2f, 0.2f, 0.2f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

//Iterate through draw_buffer_array and draw to screen
    bbArray_forEach(&draw_cl.rendering_buffers->draw_buffer_array, test_render_func, &rendering_cl);

    if (rendering_buffers->vertex_buffer_array.length > 0) {
        glNamedBufferSubData(
         rendering_environment->vbo,
     0,
    sizeof(bbVertexBuffer_element)* rendering_buffers->vertex_buffer_array.length,
    rendering_buffers->vertex_buffer_array.data
    );


        //bbHack("We only use one texture unit and array layer\n");
        glUseProgram(rendering_environment->program);
        glBindTextureUnit(0, draw_cl.rendering_buffers->draw_buffer_array.data[0].texture_array);
        glUniform1i(rendering_environment->layer_location, draw_cl.rendering_buffers->draw_buffer_array.data[0].array_layer);
        glBindVertexArray(rendering_environment->vao);
        glDrawArrays(
            GL_TRIANGLES,
            0,
            6 * rendering_buffers->vertex_buffer_array.length);

        //bbDebug("batched_rendering->render_batch_array.length = %d\n", rendering_buffers->vertex_buffer_array.length);

        //sfRenderWindow_display(window->window);
    }
}


bbFlag bbRenderingBuffers_clear(bbRenderingBuffers* rendering_buffers) {
    rendering_buffers->draw_buffer_array.length = 0;
    rendering_buffers->vertex_buffer_array.length = 0;

    return bbSuccess;
}