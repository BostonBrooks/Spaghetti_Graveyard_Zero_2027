#ifndef BB_WIDGETS_DRAW_H
#define BB_WIDGETS_DRAW_H
#include "bbWidgets.h"


typedef struct bbGUI_app bbGUI_app;
typedef struct bbRenderingBuffers bbRenderingBuffers;

// typedef struct bbDrawFunction_cl {
//     bbGUI_app* gui_app;
//     bbWidgets* widgets;
//     sfWindow* window;
//     bbRenderingBuffers* rendering_buffers;
//     U32 window_height;
//     U32 window_width;
// } bbDrawFunction_cl ;


bbFlag bbWidgets_list(bbGUI_app* gui_app, void* render_target);


bbFlag bbWidgets_draw_fn(bbTree* tree, void* element, void* cl);
bbFlag bbWidgets_list_fn(bbTree* tree, void* element, void* cl);
bbFlag bbWidgets_draw(
    bbGUI_app* gui_app,
    bbTree* tree,
    bbTreeFunction* draw_function,
    bbDrawFunction_cl* render_target);

#endif //BB_WIDGETS_DRAW_H