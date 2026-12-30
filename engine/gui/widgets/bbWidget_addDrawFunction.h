#ifndef BBWIDGET_ADDDRAWFUNCTION_H
#define BBWIDGET_ADDDRAWFUNCTION_H

#include "engine/gui/drawfunctions/bbDrawFunctions.h"
#include "bbWidgets.h"
#include "engine/common/bbFlag.h"
#include "engine/graphics/widget_sprites/bbWidgetSprite.h"

bbFlag bbWidget_addDrawFunction_widgetSprite(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWidgetSprite_ref sprite_ref);


bbFlag bbWidget_addDrawFunction_worldSprite(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbWorldSprite_ref sprite_ref);

bbFlag bbWidget_addDrawFunction_printName(
    bbWidget* widget);


bbFlag bbWidget_addDrawFunction_pixelBuffer(
    bbDrawFunctions* draw_functions,
    bbWidget* widget,
    bbHandle pixel_buffer);
#endif // BBWIDGET_