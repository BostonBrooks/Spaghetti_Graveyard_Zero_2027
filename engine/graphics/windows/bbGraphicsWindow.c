#include "engine/graphics/windows/bbGraphicsWindow.h"

#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"

bbFlag bbGraphicsWindow_new(bbGraphicsWindow** Graphics_window, U32 height, U32 width, char* name) {
    bbAssert(Graphics_window != NULL);
    bbGraphicsWindow* graphics_window = malloc(sizeof(bbGraphicsWindow));
    bbAssert(graphics_window != NULL);

    sfVideoMode mode;
#ifdef BB_CSFML3
    mode.size.x = width;
    mode.size.y = height;
    mode.bitsPerPixel = 32;
#endif
#ifndef BB_CSFML3
    mode.height = height;
    mode.width = width;
    mode.bitsPerPixel = 32;
#endif

    sfWindow* window;
#ifdef BB_CSFML3
    window = sfRenderWindow_create(mode, name, sfResize | sfClose,sfWindowed, NULL);
#endif
#ifndef BB_CSFML3

    bbHack();

    sfContextSettings settings = {0};

    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.majorVersion = 4;
    settings.minorVersion = 6;
    settings.attributeFlags = sfContextDefault;


    window = sfWindow_create(mode, name, sfResize | sfClose, &settings);
#endif
    bbAssert(window != NULL, "sfWindow_create() failed\n");

    graphics_window->window = window;
    *Graphics_window = graphics_window;

    return bbSuccess;
}
