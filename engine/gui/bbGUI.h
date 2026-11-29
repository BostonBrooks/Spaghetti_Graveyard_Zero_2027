#ifndef BB_GUI_H
#define BB_GUI_H
#include "engine/dependencies/CSFML.h"
#include "engine/gui/bbWidgets.h"

typedef struct bbGUI_app {
    sfRenderWindow* window;
    bbWidgets widgets;
} bbGUI_app;

bbFlag bbGUI_init(bbGUI_app* gui);

#endif //BB_GUI_H