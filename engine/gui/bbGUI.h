#ifndef BB_GUI_H
#define BB_GUI_H


#include "engine/gui/bbLuaGui.h"
#include "engine/dependencies/CSFML.h"
#include "engine/gui/bbWidgets.h"

typedef struct bbWindow
{
    sfRenderWindow *window;
    bbTree widget_tree;
} bbWindow;

typedef struct bbGUI_app {
    sfRenderWindow* window;
    bbWidgets widgets;
    bbLuaGui lua;
} bbGUI_app;

bbFlag bbGUI_init(bbGUI_app* gui);

bbFlag bbGUI_quit(bbGUI_app* gui);

#endif //BB_GUI_H