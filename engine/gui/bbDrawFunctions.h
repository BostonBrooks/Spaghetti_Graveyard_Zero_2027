#ifndef BB_DRAWFUNCTIONS_H
#define BB_DRAWFUNCTIONS_H


#include "bbWidgets_draw.h"
#include "engine/gui/bbWidgets.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbIntTypes.h"

typedef struct bbDrawTarget bbDrawTarget;

typedef struct bbFrame {
    bbHandle asset_handle;
    U32 draw_function;
} bbFrame;

typedef bbFlag bbDrawFunction(bbWidget* widget, bbFrame* frame, bbWidgets_draw_cl* cl);

typedef struct bbDrawFunctions {
        bbDictionary* dictionary;
        bbDrawFunction** functions;
        U32 function_capacity;
        U32 used_functions;
} bbDrawFunctions;

bbFlag bbDrawFunctions_init(bbDrawFunctions* draw_functions);

bbFlag bbDrawFunctions_register(
    bbDrawFunctions* draw_functions,
    const char* name,
    bbDrawFunction* function,
    U32* index);

bbFlag bbDrawFunctions_lookup(
    bbDrawFunctions* draw_functions,
    const char* name,
    U32* index);

bbFlag bbDrawFunctions_destroy(
    bbDrawFunctions* draw_functions);


#endif //BB_DRAWFUNCTIONS_H