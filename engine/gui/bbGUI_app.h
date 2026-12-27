#ifndef BB_GUI_H
#define BB_GUI_H

#include "engine/gui/windows/bbGUI_Window.h"
#include "engine/gui/widgets/bbWidgets.h"
#include "engine/gui/drawfunctions/bbDrawFunctions.h"
#include "engine/dependencies/CSFML.h"
#include "engine/common/bbCallback.h"

typedef struct bbGUI_Window bbGUI_Window;
typedef struct bbGraphics_app bbGraphics_app;
typedef struct bbLua_app bbLua_app;

#define BB_MAX_WINDOWS 4


typedef struct bbGUI_app {
    bbGUI_Window* windows[BB_MAX_WINDOWS];
    bbWidgets widgets;
    bbDrawFunctions draw_functions;
    bbGraphics_app* graphics_app;

    bbCallback on_window_resize;
} bbGUI_app;

bbFlag bbGUI_init(bbGUI_app* gui, bbGraphics_app* graphics_app);

bbFlag bbGUI_quit(bbGUI_app* gui);

#endif //BB_GUI_H