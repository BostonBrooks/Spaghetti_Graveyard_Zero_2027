#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

bbFlag bbWidget_addDrawFunction_printName(
    bbWidget* widget)  {
    bbFrame frame;
    bbHack("Drawfunction is hard coded\n");
    frame.draw_function = 0;

    bbArray_push(&widget->frames, frame);

    return bbSuccess;
}

bbFlag bbWidget_addDrawFunction_sprite(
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


bbFlag bbWidget_addDrawFunction_renderTarget(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbHandle render_target){

    bbAssert(widget!=NULL);

    bbFrame frame;
    bbHack("Drawfunction is hard coded\n");
    frame.draw_function = 2;
    frame.render_target = render_target;
    bbArray_push(&widget->frames,frame);

    return bbSuccess;

}
