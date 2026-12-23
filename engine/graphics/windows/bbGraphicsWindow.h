#ifndef BB_GRAPHICS_WINDOW_H
#define BB_GRAPHICS_WINDOW_H
#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/gui/batched_rendering/bbRenderingEnvironment.h"

typedef struct bbGraphicsWindow {

    sfWindow *window;
    bbRenderingEnvironment rendering_environment;
} bbGraphicsWindow;

bbFlag bbGraphicsWindow_new(bbGraphicsWindow** graphics_window, U32 height, U32 width, char* name);

#endif //BB_GRAPHICS_WINDOW_H