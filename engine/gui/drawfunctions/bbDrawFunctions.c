#include "engine/gui/drawfunctions/bbDrawFunctions.h"

#include "engine/graphics/batched_rendering/bbRenderingBuffers.h"
#include "engine/graphics/rendering_pipelines/bbRenderingPipeline.h"
#include "engine/graphics/world_sprites/bbWorldSprite.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/gui/widgets/bbFrame.h"
#include "engine/gui/widgets/bbWidgets.h"

///Prints the name of the widget
bbFlag bbDrawFunction_printName(bbWidget* widget, bbFrame* frame, bbDrawFunction_cl* target) {

    char key[KEY_LENGTH];
    bbTry(bbDictionary_getKeyN(
        target->gui_app->widgets.dict,
        widget->dict_handle,
        key,KEY_LENGTH));


    printf("%s\n", key);
    return bbSuccess;
}


/// Submit a sprite to be drawn using the rendering pipeline
///

bbFlag bbDrawFunction_widgetSprite(
    bbWidget *widget,
    bbFrame *frame,
    bbDrawFunction_cl *target)

{
    bbGUI_app *app = target->gui_app;
    bbRenderingBuffers* rendering_buffers = &target->window->rendering_pipeline->rendering_buffers;

    bbTextureRect texture_rect;
    bbFlag flag = bbWidgetSprite_getRect(&frame->widget_sprite, &texture_rect);
    if (flag != bbSuccess)
    {
        bbNotHere();
        return bbNotFound;
    }


    float u0 = (float) texture_rect.texture_left / texture_rect.atlas_width;
    float u1 = (float) texture_rect.texture_right / texture_rect.atlas_width;

    float v0 = (float) texture_rect.texture_top / texture_rect.atlas_height;
    float v1 = (float) texture_rect.texture_bottom / texture_rect.atlas_height;

    bbNormalisedRect widget_rect =
            bbScreenPointsRect_getNormalised(widget->rect, target->window->width, target->window->height);

    float x0 = widget_rect.position.x;
    float y0 = widget_rect.position.y;

    float x1 = x0 + widget_rect.size.x;
    float y1 = y0 + widget_rect.size.y;


    // bbDebug("Widget: %d %d %d %d\n", widget->rect.position.x, widget->rect.position.y, widget->rect.size.x, widget->rect.size.y);
    // bbDebug("Position: %f %f %f %f\n", x0, y0, x1, y1);
    // bbDebug("UV: %f %f %f %f\n", u0, v0, u1, v1);
    // bbDebug("Texture: %u, Layer: %u\n",
    //         texture_rect.texture_array,
    //         texture_rect.array_layer);

    bbWidgetDrawBuffer_element draw_buffer_element;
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

    bbTry(bbArray_push(&rendering_buffers->widget_draw_buffer_array,draw_buffer_element));

    //bbDebug("draw call batched\n");
    return bbSuccess;

}

/// Submit a sprite to be drawn using the rendering pipeline
bbFlag bbDrawFunction_worldSprite(
    bbWidget *widget,
    bbFrame *frame,
    bbDrawFunction_cl *target)

{
    /*
    bbGUI_app *app = target->gui_app;
    bbRenderingBuffers* rendering_buffers = &target->window->rendering_pipeline->rendering_buffers;

    bbTextureRect texture_rect;
    bbFlag flag = bbWorldSprite_getRect(&frame->world_sprite, &texture_rect);
    if (flag != bbSuccess)
    {
        bbNotHere();
        return bbNotFound;
    }


    float u0 = (float) texture_rect.texture_left / texture_rect.atlas_width;
    float u1 = (float) texture_rect.texture_right / texture_rect.atlas_width;

    float v0 = (float) texture_rect.texture_top / texture_rect.atlas_height;
    float v1 = (float) texture_rect.texture_bottom / texture_rect.atlas_height;

    bbNormalisedRect widget_rect =
            bbScreenPointsRect_getNormalised(widget->rect, target->window->width, target->window->height);

    float x0 = widget_rect.position.x;
    float y0 = widget_rect.position.y;

    float x1 = x0 + widget_rect.size.x;
    float y1 = y0 + widget_rect.size.y;


    // bbDebug("Widget: %d %d %d %d\n", widget->rect.position.x, widget->rect.position.y, widget->rect.size.x, widget->rect.size.y);
    // bbDebug("Position: %f %f %f %f\n", x0, y0, x1, y1);
    // bbDebug("UV: %f %f %f %f\n", u0, v0, u1, v1);
    // bbDebug("Texture: %u, Layer: %u\n",
    //         texture_rect.texture_array,
    //         texture_rect.array_layer);

    bbWorldDrawBuffer_element draw_buffer_element;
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
    bbHere();
    bbTry(bbArray_push(&rendering_buffers->world_draw_buffer_array,draw_buffer_element));
    bbHere();

    //bbDebug("draw call batched\n");

    */
    return bbSuccess;

}

/// Submit the contents of a pixel buffer to the rendering pipeline.
bbFlag bbDrawFunction_pixelBuffer(
    bbWidget *widget,
    bbFrame *frame,
    bbDrawFunction_cl *target)

{
    bbGUI_app *app = target->gui_app;
    bbRenderingBuffers* rendering_buffers = &target->window->rendering_pipeline->rendering_buffers;

    float u0 = 0.f;
    float u1 = 1.f;

    float v0 = 1.f;
    float v1 = 0.f;


    bbNormalisedRect widget_rect =
            bbScreenPointsRect_getNormalised(widget->rect, target->window->width, target->window->height);

    float x0 = widget_rect.position.x;
    float y0 = widget_rect.position.y;

    float x1 = x0 + widget_rect.size.x;
    float y1 = y0 + widget_rect.size.y;




    bbPixelDrawBuffer_element pixel_buffer_element;
    pixel_buffer_element.x0 = x0;
    pixel_buffer_element.y0 = y0;
    pixel_buffer_element.x1 = x1;
    pixel_buffer_element.y1 = y1;

    pixel_buffer_element.u0 = u0;
    pixel_buffer_element.v0 = v0;
    pixel_buffer_element.u1 = u1;
    pixel_buffer_element.v1 = v1;

    pixel_buffer_element.pixel_buffer = frame->pixel_buffer;
    bbTry(bbArray_push(&rendering_buffers->pixel_buffer_array,pixel_buffer_element));
    return bbSuccess;

}



bbFlag bbDrawFunctions_init(bbDrawFunctions* draw_functions) {
    bbDictionary* dict;
    bbFlag flag = bbDictionary_new(&dict, 127, 4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");
    draw_functions->dictionary = dict;

    bbDrawFunction** functions = calloc(8, sizeof(bbDrawFunction*));
    bbAssert(functions != NULL, "calloc failed\n");

    draw_functions->functions = functions;
    draw_functions->function_capacity = 8;

    draw_functions->functions[0] = bbDrawFunction_printName;
    bbHandle drawfunction_handle = {.u64 = 0};
    flag = bbDictionary_add(dict,"PRINT_NAME",drawfunction_handle,NULL);

    draw_functions->functions[1] = bbDrawFunction_widgetSprite;
    drawfunction_handle = (bbHandle){.u64 = 1};
    flag = bbDictionary_add(dict,"SPRITE",drawfunction_handle,NULL);

    draw_functions->functions[2] = bbDrawFunction_pixelBuffer;
    drawfunction_handle = (bbHandle){.u64 = 2};
    flag = bbDictionary_add(dict,"PIXEL_BUFFER",drawfunction_handle,NULL);


    draw_functions->functions[3] = bbDrawFunction_worldSprite;
    drawfunction_handle = (bbHandle){.u64 = 3};
    flag = bbDictionary_add(dict,"WORLD_SPRITE",drawfunction_handle,NULL);

    draw_functions->used_functions = 4;

    bbAssert(flag == bbSuccess, "bbDictionary_add failed\n");
    return bbSuccess;
}