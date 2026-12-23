#include "engine/gui/drawfunctions/bbDrawFunctions.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/gui/widgets/bbFrame.h"
#include "engine/gui/widgets/bbWidgets.h"

bbFlag bbDrawFunction_test(bbWidget* widget, bbFrame* frame, bbDrawFunction_cl* target) {

    char key[KEY_LENGTH];
    bbTry(bbDictionary_getKeyN(
        target->gui_app->widgets.dict,
        widget->dict_handle,
        key,KEY_LENGTH));


    printf("%s\n", key);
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

    draw_functions->functions[1] = bbDrawFunction_batched;
    drawfunction_handle = (bbHandle){.u64 = 1};
    flag = bbDictionary_add(dict,"BATCHED",drawfunction_handle,NULL);


    draw_functions->used_functions = 2;

    bbAssert(flag == bbSuccess, "bbDictionary_add failed\n");
    return bbSuccess;
}