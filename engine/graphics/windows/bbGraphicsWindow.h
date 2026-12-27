#ifndef BB_GRAPHICS_WINDOW_H
#define BB_GRAPHICS_WINDOW_H
#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/batched_rendering/bbRenderingBuffers.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct bbGraphics_app bbGraphics_app;

typedef struct bbGraphicsWindow {


    char name[KEY_LENGTH];
    U32 width;
    U32 height;

    bbRenderingBuffers rendering_buffers;
    bbRenderingEnvironment rendering_environment;
    bbPixelBuffer pixel_buffer;

} bbGraphicsWindow;

bbFlag bbGraphicsWindow_new(
    bbGraphics_app* graphics_app,
    bbGraphicsWindow** graphics_window,
    U32 index, U32 width, U32 height, char* name);

bbFlag bbGraphicsWindow_drawPixelBuffers(bbGraphics_app* graphics_app, U32 index);
bbFlag bbGraphicsWindows_drawPixelBuffers(bbGraphics_app* graphics_app);

bbFlag bbGraphicsWindow_batch(bbGraphics_app* graphics_app, U32 index);
bbFlag bbGraphicsWindows_batch(bbGraphics_app* graphics_app);

bbFlag bbGraphicsWindow_render(bbGraphics_app* graphics_app, U32 index);
bbFlag bbGraphicsWindows_render(bbGraphics_app* graphics_app);

bbFlag bbGraphicsWindow_display(bbGraphics_app* graphics_app, U32 index);
bbFlag bbGraphicsWindows_display(bbGraphics_app* graphics_app);


bbFlag bbGraphicsWindow_setUnimited(bbGraphics_app* graphics_app, U32 index);
#endif //BB_GRAPHICS_WINDOW_H