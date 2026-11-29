#ifndef BB_WIDGETS_DRAW_H
#define BB_WIDGETS_DRAW_H
#include "bbWidgets.h"


typedef struct bbGUI_app bbGUI_app;

typedef struct bbWidgets_draw_fnArgs {
    bbWidgets* widgets;
    void* render_target;
    bbGUI_app* gui_app;
} bbWidgets_draw_fnArgs ;


bbFlag bbWidgets_list(bbWidgets* widgets, void* render_target);


bbFlag bbWidgets_draw_fn(bbTree* tree, void* element, void* cl);

bbFlag bbWidgets_draw(
    bbWidgets* widgets,
    bbTreeFunction* draw_function,
    bbWidgets_draw_fnArgs* render_target);

#endif //BB_WIDGETS_DRAW_H