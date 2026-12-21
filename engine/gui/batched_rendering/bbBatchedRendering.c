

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

    bbDebug("draw call batched\n");
    return bbSuccess;

}
