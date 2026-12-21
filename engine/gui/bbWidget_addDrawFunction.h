#ifndef BBWIDGET_ADDDRAWFUNCTION_H
#define BBWIDGET_ADDDRAWFUNCTION_H

#include "bbDrawFunctions.h"
#include "bbWidgets.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"

bbFlag bbWidget_addDrawFunction_sprite(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWidgetSprite_ref sprite_ref);

bbFlag bbWidget_addDrawFunction_batched(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWidgetSprite_ref sprite_ref);

#endif // BBWIDGET_ADDDRAWFUNCTION_H