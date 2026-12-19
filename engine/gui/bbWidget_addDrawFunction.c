#include "engine/gui/bbWidget_addDrawFunction.h"



bbFlag bbWidget_addDrawFunction_sprite(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWidgetSprite_ref sprite_ref) {

    U32 drawfunction_index;
    bbDrawFunctions_lookup(draw_functions,"SPRITE",&drawfunction_index);

    widget->frames[0].draw_function = drawfunction_index;
    widget->frames[0].widget_sprite = sprite_ref;

    return bbSuccess;

}