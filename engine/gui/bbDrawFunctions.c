#include "engine/gui/bbDrawFunctions.h"
#include "draw_functions/bbDrawFunction_unbatched.h"
#include <stdlib.h>

#include "batched_rendering/bbRenderingBuffers.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"
#include "engine/gui/draw_functions/bbDrawFunction_batched.h"

bbFlag bbDrawFunction_test(bbWidget* widget, bbFrame* frame, bbDrawFunction_cl* target) {

    sfRectangleShape* rectangle = sfRectangleShape_create();

    sfVector2f size = bbScreenPoints_getV2F(widget->rect.size);
    sfVector2f position = bbScreenPoints_getV2F(widget->rect.position);

    sfRectangleShape_setPosition(rectangle,position);
    sfRectangleShape_setSize(rectangle,size);
    sfRectangleShape_setFillColor(rectangle,widget->color);

    sfRenderWindow_drawRectangleShape(target->window,rectangle,NULL);

    sfRectangleShape_destroy(rectangle);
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

    draw_functions->functions[0] = bbDrawFunction_test;
    bbHandle drawfunction_handle = {.u64 = 0};
    flag = bbDictionary_add(dict,"TEST",drawfunction_handle,NULL);


    draw_functions->functions[1] = bbDrawFunction_unbatched;
    drawfunction_handle = (bbHandle){.u64 = 1};
    flag = bbDictionary_add(dict,"UNBATCHED",drawfunction_handle,NULL);

    draw_functions->functions[2] = bbDrawFunction_batched;
    drawfunction_handle = (bbHandle){.u64 = 2};
    flag = bbDictionary_add(dict,"BATCHED",drawfunction_handle,NULL);

    draw_functions->used_functions = 3;

    bbAssert(flag == bbSuccess, "bbDictionary_add failed\n");
    return bbSuccess;
}