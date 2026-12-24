#ifndef BB_WINDOW_RESIZE_H
#define BB_WINDOW_RESIZE_H
#include "engine/common/bbFlag.h"
#include "engine/gui/bbGUI_app.h"



bbFlag bbWindow_resize(bbGUI_app* gui_app, U32 i, U32 height, U32 width);
bbFlag bbWindow_resizeWidgets(bbGUI_app* gui_app, U32 i, U32 height, U32 width);


#endif //BB_WINDOW_RESIZE_H