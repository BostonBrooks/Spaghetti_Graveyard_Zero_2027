#include "engine/gui/bbDrawFunctions.h"

#include <stdlib.h>

#include "engine/common/bbTerminal.h"

bbFlag bbDrawFunction_test(bbWidget* widget, bbFrame* frame, bbWidgets_draw_cl* target) {
    bbDebug("DrawFunction stack works\n");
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
    draw_functions->used_functions = 1;
    bbHandle drawfunction_handle = {.u64 = 0};


    flag = bbDictionary_add(dict,"TEST",drawfunction_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_add failed\n");
    return bbSuccess;
}