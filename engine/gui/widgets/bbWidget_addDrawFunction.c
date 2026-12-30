#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

bbFlag bbWidget_addDrawFunction_printName(
    bbWidget* widget)  {
    bbFrame frame;
    bbHack("Drawfunction is hard coded\n");
    frame.draw_function = 0;

    bbArray_push(&widget->frames, frame);

    return bbSuccess;
}

bbFlag bbWidget_addDrawFunction_widgetSprite(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWidgetSprite_ref sprite_ref) {


    bbFrame frame;
    bbHack("Drawfunction is hard coded\n");
    frame.draw_function = 1;
    frame.widget_sprite = sprite_ref;

    bbArray_push(&widget->frames,frame);

    return bbSuccess;

}

bbFlag bbWidget_addDrawFunction_worldSprite(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWorldSprite_ref sprite_ref) {


    bbFrame frame;
    bbHack("Drawfunction is hard coded\n");
    frame.draw_function = 3;
    frame.world_sprite = sprite_ref;

    bbArray_push(&widget->frames,frame);

    return bbSuccess;

}


bbFlag bbWidget_addDrawFunction_pixelBuffer(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbHandle pixel_buffer){

    bbAssert(widget!=NULL);

    bbFrame frame;
    bbHack("Drawfunction is hard coded\n");
    frame.draw_function = 2;
    frame.pixel_buffer = pixel_buffer;
    bbArray_push(&widget->frames,frame);

    return bbSuccess;

}
