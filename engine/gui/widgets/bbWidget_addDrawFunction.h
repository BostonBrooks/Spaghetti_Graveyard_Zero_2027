#ifndef BBWIDGET_ADDDRAWFUNCTION_H
#define BBWIDGET_ADDDRAWFUNCTION_H

#include "engine/gui/drawfunctions/bbDrawFunctions.h"
#include "bbWidgets.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"

bbFlag bbWidget_addDrawFunction_sprite(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWidgetSprite_ref sprite_ref);

bbFlag bbWidget_addDrawFunction_printName(
    bbWidget* widget);


bbFlag bbWidget_addDrawFunction_renderTarget(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbHandle render_target);
#endif // BBWIDGET_