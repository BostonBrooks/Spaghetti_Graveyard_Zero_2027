

#include "engine/graphics/windows/bbGraphicsWindow_resize.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/render_targets/bbRenderTargetWindow.h"

bbFlag bbGraphicsWindow_resize(bbGraphics_app* graphics_app, U32 i, U32 width, U32 height)
{
    bbGraphicsWindow* window = graphics_app->windows[i];
    window->width = width;
    window->height = height;


    bbTry(bbRenderTarget_resizeWindow(graphics_app, &window->render_target, width, height));

    return bbSuccess;
}
