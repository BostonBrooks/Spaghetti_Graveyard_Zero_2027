#include "engine/gui/bbWidget_addDrawFunction.h"



bbFlag bbWidget_addDrawFunction_sprite(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWidgetSprite_ref sprite_ref) {

    //U32 drawfunction_index;
    //bbDrawFunctions_lookup(draw_functions,"UNBATCHED",&drawfunction_index);

    bbFrame frame;
    bbHack("Drawfunction is hard coded");
    frame.draw_function = 1;
    frame.widget_sprite = sprite_ref;

    bbArray_push(&widget->frames,frame);

    return bbSuccess;

}

bbFlag bbWidget_addDrawFunction_batched(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWidgetSprite_ref sprite_ref) {

    //U32 drawfunction_index;
    //bbDrawFunctions_lookup(draw_functions,"UNBATCHED",&drawfunction_index);

    bbFrame frame;
    bbHack("Drawfunction is hard coded");
    frame.draw_function = 2;
    frame.widget_sprite = sprite_ref;

    bbArray_push(&widget->frames,frame);

    return bbSuccess;

}