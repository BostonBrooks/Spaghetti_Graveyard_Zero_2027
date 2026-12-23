#include "engine/graphics/windows/bbGraphicsWindow.h"


bbFlag bbGraphicsWindow_new(
    bbGraphics_app* graphics_app,
    bbGraphicsWindow** graphics_window,
    U32 index, U32 height, U32 width, char* name) {

    bbAssert(graphics_app != NULL);
    bbAssert(index < BB_MAX_WINDOWS);

    bbAssert(graphics_app->windows[index] == NULL);

    bbGraphicsWindow* window =
        malloc(sizeof(bbGraphicsWindow));

    bbAssert(window != NULL);

    window->height = height;
    window->width = width;
    bbStr_setStr(window->name, name, KEY_LENGTH);


    bbTry( bbRenderingBuffers_init(&window->rendering_buffers));
    bbTry(bbRenderingEnvironment_init(&window->rendering_environment));
    bbTry(
        bbRenderTarget_init(
            graphics_app,
            &window->render_target,
            height,
            width,
            name)
        );

    graphics_app->windows[index] = window;
    if (graphics_window != NULL) {*graphics_window = window;}
    return bbSuccess;
}