

#include <stdlib.h>

#include "engine/dependencies/CSFML.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"
#include "engine/gui/bbWidgets_lua.h"
#include "engine/common/bbTerminal.h"


bbFlag bbGUI_init(bbGUI_app* gui) {
    sfVideoMode mode;
#ifdef BB_CSFML3
    mode.size.x = 720;
    mode.size.y = 480;
    mode.bitsPerPixel = 32;
#endif
#ifndef BB_CSFML3
    mode.height = 480;
    mode.width = 720;
    mode.bitsPerPixel = 32;
#endif

    sfRenderWindow* window;
#ifdef BB_CSFML3
    window = sfRenderWindow_create(mode, "early demo", sfResize | sfClose,sfWindowed, NULL);
#endif
#ifndef BB_CSFML3
    window = sfRenderWindow_create(mode, "early demo", sfResize | sfClose, NULL);
#endif
    bbAssert(window != NULL, "sfRenderWindow_create() failed\n");

    bbWindow* bb_window = malloc(sizeof(bbWindow));
    bbAssert(bb_window != NULL, "malloc failed\n");

    bb_window->window = window;
    gui->window = bb_window;

    bbFlag flag = bbWidgets_init(gui,&gui->widgets);
    bbAssert(flag == bbSuccess, "bbWidgets_init() failed\n");
    flag = bbLuaGui_init(gui, &gui->lua);
    bbAssert(flag == bbSuccess, "bbLuaGui_init() failed\n");
    flag = bbWidgetsLua_init(gui);
    return bbSuccess;
}



bbFlag bbGUI_quit(bbGUI_app* gui)
{
    bbNotImplemented()
}