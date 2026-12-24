#ifndef BB_GUI_H
#define BB_GUI_H

#include "engine/gui/windows/bbWindow.h"
#include "engine/gui/widgets/bbWidgets.h"
#include "engine/gui/drawfunctions/bbDrawFunctions.h"
#include "engine/dependencies/CSFML.h"


typedef struct bbWindow bbWindow;
typedef struct bbGraphics_app bbGraphics_app;
typedef struct bbLua_app bbLua_app;

#define BB_MAX_WINDOWS 4


typedef struct bbGUI_app {
    bbWindow* windows[BB_MAX_WINDOWS];
    bbWidgets widgets;
    bbDrawFunctions draw_functions;
    bbGraphics_app* graphics_app;

    //bbHack("remove this dependency, replace with callback")
    bbLua_app* lua_app;
} bbGUI_app;

bbFlag bbGUI_init(bbGUI_app* gui, bbGraphics_app* graphics_app);

bbFlag bbGUI_quit(bbGUI_app* gui);

#endif //BB_GUI_H