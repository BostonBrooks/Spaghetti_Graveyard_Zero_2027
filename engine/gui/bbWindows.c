#include "engine/gui/bbWindows.h"

#include "bbGUI.h"
#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbString.h"
#include "engine/common/bbTerminal.h"



#include "engine/gui/bbWindows_lua.inc"

bbFlag bbWindow_init(bbGUI_app *gui, U32 index, U32 height, U32 width, char* name)
{
    bbAssert(index < MAX_WINDOWS, "I've only allocated spase for 4 windows!\n");
    bbAssert(gui->windows[index].window == NULL, "window at index %u already initialized!\n", index);

    sfVideoMode mode;
#ifdef BB_CSFML3
    mode.size.x = width;
    mode.size.y = height;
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

    bbStr_setStr(gui->windows[index].name, name, KEY_LENGTH);
    gui->windows[index].window = window;

    return bbSuccess;
}
