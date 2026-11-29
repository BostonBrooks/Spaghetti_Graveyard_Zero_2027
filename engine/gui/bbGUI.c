#include "engine/gui/bbGUI.h"

#include <stdlib.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Window/VideoMode.h>

#include "bbWidgets_draw.h"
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

    gui->window = window;

    bbFlag flag = bbWidgets_init(&gui->widgets);

    return bbSuccess;
}
