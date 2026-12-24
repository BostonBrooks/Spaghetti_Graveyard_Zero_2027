

#include "engine/graphics/windows/bbGraphicsWindow_resize.h"
#include "engine/common/bbDiagnostics.h"

bbFlag bbGraphicsWindow_resize(bbGraphics_app* graphics_app, U32 i, U32 height, U32 width)
{
    bbGraphicsWindow* window = graphics_app->windows[i];
    window->height = height;
    window->width = width;


    bbTry(bbRenderTarget_resize(graphics_app, &window->render_target, height, width));

    return bbSuccess;
}
