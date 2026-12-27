#ifndef BB_DRAWFUNCTIONS_H
#define BB_DRAWFUNCTIONS_H
#include "engine/gui/widgets/bbWidgets.h"
#include "engine/gui/windows/bbGUI_Window.h"


typedef struct bbDrawTarget bbDrawTarget;

typedef struct bbDrawFunction_cl {
    bbGUI_app* gui_app;
    bbGUI_Window* window;
} bbDrawFunction_cl ;

typedef bbFlag bbDrawFunction(bbWidget* widget, bbFrame* frame, bbDrawFunction_cl* cl);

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