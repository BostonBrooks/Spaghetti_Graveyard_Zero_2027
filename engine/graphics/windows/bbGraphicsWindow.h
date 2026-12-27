#ifndef BB_GRAPHICS_WINDOW_H
#define BB_GRAPHICS_WINDOW_H
#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/batched_rendering/bbRenderingBuffers.h"
#include "engine/graphics/batched_rendering/bbRenderTarget.h"

typedef struct bbGraphics_app bbGraphics_app;

typedef struct bbGraphicsWindow {


    char name[KEY_LENGTH];
    U32 width;
    U32 height;

    bbRenderingBuffers rendering_buffers;
    bbRenderingEnvironment rendering_environment;
    bbOffscreenBuffer render_target;

} bbGraphicsWindow;

bbFlag bbGraphicsWindow_new(
    bbGraphics_app* graphics_app,
    bbGraphicsWindow** graphics_window,
    U32 index, U32 width, U32 height, char* name);

bbFlag bbGraphicsWindow_drawViewport(bbGraphics_app* graphics_app, U32 index);
bbFlag bbGraphicsWindows_drawViewport(bbGraphics_app* graphics_app);

bbFlag bbGraphicsWindow_batch(bbGraphics_app* graphics_app, U32 index);
bbFlag bbGraphicsWindows_batch(bbGraphics_app* graphics_app);

bbFlag bbGraphicsWindow_render(bbGraphics_app* graphics_app, U32 index);
bbFlag bbGraphicsWindows_render(bbGraphics_app* graphics_app);

bbFlag bbGraphicsWindow_display(bbGraphics_app* graphics_app, U32 index);
bbFlag bbGraphicsWindows_display(bbGraphics_app* graphics_app);


bbFlag bbGraphicsWindow_setUnimited(bbGraphics_app* graphics_app, U32 index);
#endif //BB_GRAPHICS_WINDOW_H