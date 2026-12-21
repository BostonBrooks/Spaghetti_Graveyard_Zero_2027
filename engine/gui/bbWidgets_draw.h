#ifndef BB_WIDGETS_DRAW_H
#define BB_WIDGETS_DRAW_H
#include "bbWidgets.h"


typedef struct bbGUI_app bbGUI_app;
typedef struct bbBatchedRendering bbBatchedRendering;

typedef struct bbWidgets_draw_cl {
    bbGUI_app* gui_app;
    bbWidgets* widgets;
    sfRenderWindow* window;
    bbBatchedRendering* batched_rendering;
    U32 window_height;
    U32 window_width;
} bbDrawFunction_cl ;


bbFlag bbWidgets_list(bbGUI_app* gui_app, void* render_target);


bbFlag bbWidgets_draw_fn(bbTree* tree, void* element, void* cl);

bbFlag bbWidgets_draw(
    bbGUI_app* gui_app,
    bbTree* tree,
    bbTreeFunction* draw_function,
    bbDrawFunction_cl* render_target);

#endif //BB_WIDGETS_DRAW_H