#ifndef BB_GRAPHICS_WINDOW_H
#define BB_GRAPHICS_WINDOW_H
#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"

typedef struct bbGraphicsWindow {

    sfWindow *window;

} bbGraphicsWindow;

bbFlag bbGraphicsWindow_new(bbGraphicsWindow** graphics_window, U32 height, U32 width, char* name);

#endif //BB_GRAPHICS_WINDOW_H