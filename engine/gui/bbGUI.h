#ifndef BB_GUI_H
#define BB_GUI_H

#include "bbDrawFunctions.h"
#include "engine/gui/bbWindow.h"

#include "engine/gui/bbLuaGui.h"
#include "engine/dependencies/CSFML.h"
#include "engine/gui/bbWidgets.h"

typedef struct bbWindow bbWindow;

typedef struct bbGUI_app {
    bbWindow* windows;
    bbWidgets widgets;
    bbLuaGui lua;
    bbDrawFunctions draw_functions;
} bbGUI_app;

bbFlag bbGUI_init(bbGUI_app* gui);

bbFlag bbGUI_quit(bbGUI_app* gui);

#endif //BB_GUI_H