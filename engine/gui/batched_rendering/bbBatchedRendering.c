

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbScreenCoords.h"
#include "engine/gui/batched_rendering/bbBatchedRendering.h"


bbFlag bbBatchedRendering_init(bbBatchedRendering* batched_rendering) {
    bbArray_init(&batched_rendering->draw_buffer_array);
    bbArray_init(&batched_rendering->render_batch_array);
}

bbFlag bbDrawFunction_batched(
    bbWidget *widget,
    bbFrame *frame,
    bbDrawFunction_cl *target)

{
    bbGUI_app *app = target->gui_app;
    bbBatchedRendering* batched_rendering = target->batched_rendering;

    bbTextureRect texture_rect;
    bbFlag flag = bbWidgetSprite_getRect(&frame->widget_sprite, &texture_rect);
    if (flag != bbSuccess) {return bbNotFound;}

    float u0 = (float) texture_rect.texture_left / texture_rect.atlas_width;
    float u1 = (float) texture_rect.texture_right / texture_rect.atlas_width;

    float v0 = (float) texture_rect.texture_top / texture_rect.atlas_height;
    float v1 = (float) texture_rect.texture_bottom / texture_rect.atlas_height;

    bbNormalisedRect widget_rect =
            bbScreenPointsRect_getNormalised(widget->rect, target->window_width, target->window_height);

    float x0 = widget_rect.position.x;
    float y0 = widget_rect.position.y;

    float x1 = x0 + widget_rect.size.x;
    float y1 = y0 + widget_rect.size.y;

    // typedef struct {
    //     float x0, y0, x1, y1;
    //     float u0, v0, u1, v1;
    //     GLuint texture_array;
    //     U32 array_layer;
    // } bbDrawBuffer_element

    bbDrawBuffer_element draw_buffer_element;
    draw_buffer_element.x0 = x0;
    draw_buffer_element.y0 = y0;
    draw_buffer_element.x1 = x1;
    draw_buffer_element.y1 = y1;

    draw_buffer_element.u0 = u0;
    draw_buffer_element.v0 = v0;
    draw_buffer_element.u1 = u1;
    draw_buffer_element.v1 = v1;

    draw_buffer_element.texture_array = texture_rect.texture_array;
    draw_buffer_element.array_layer = texture_rect.array_layer;

    bbTry(bbArray_push(&batched_rendering->draw_buffer_array,draw_buffer_element));

    //bbDebug("draw call batched\n");
    return bbSuccess;

}



bbFlag test_render_func(
    bbDrawBuffer_element* draw_buffer_element,
    bb_rendering_cl* draw_cl);

bbFlag bbBatchedRendering_render(bbBatchedRendering *batched_rendering,
                                 bbBatchedRenderer *batched_renderer,
                                 bbGUI_app* gui_app, U32 index) {
    bbWindow *window = &gui_app->windows[index];

    bbDrawFunction_cl draw_cl;

    draw_cl.window = window->window;
    draw_cl.widgets = &gui_app->widgets;
    draw_cl.gui_app = gui_app;
    draw_cl.window_height = window->height;
    draw_cl.window_width = window->width;

    bbHack("Where does global_batched_rendering belong?\n");
    draw_cl.batched_rendering = &global_batched_rendering;

    bb_rendering_cl rendering_cl;
    rendering_cl.draw_cl = &draw_cl;
    rendering_cl.batched_rendering = batched_rendering;
    rendering_cl.batched_renderer = batched_renderer;

    sfRenderWindow_setActive(window->window, sfTrue);

    glClearColor(0.2f, 0.2f, 0.2f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

//Iterate through draw_buffer_array and draw to screen
    bbArray_forEach(&draw_cl.batched_rendering->draw_buffer_array, test_render_func, &rendering_cl);

    if (batched_rendering->render_batch_array.length > 0) {
        glNamedBufferSubData(
         batched_renderer->vbo,
     0,
    sizeof(bbRenderBatch_element)* batched_rendering->render_batch_array.length,
    batched_rendering->render_batch_array.data
    );


        bbHack("We only use one texture unit and array layer");
        glUseProgram(batched_renderer->program);
        glBindTextureUnit(0, draw_cl.batched_rendering->draw_buffer_array.data[0].texture_array);
        glUniform1i(batched_renderer->layer_location, draw_cl.batched_rendering->draw_buffer_array.data[0].array_layer);
        glBindVertexArray(batched_renderer->vao);
        glDrawArrays(
            GL_TRIANGLES,
            0,
            6 * batched_rendering->render_batch_array.length);

        bbDebug("batched_rendering->render_batch_array.length = %d\n", batched_rendering->render_batch_array.length);

        sfRenderWindow_display(window->window);
    }
}


bbFlag bbBatchedRendering_clear(bbBatchedRendering* batched_rendering) {
    batched_rendering->draw_buffer_array.length = 0;
    batched_rendering->render_batch_array.length = 0;

    return bbSuccess;
}