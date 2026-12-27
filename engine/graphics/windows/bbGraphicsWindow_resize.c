

#include "engine/graphics/windows/bbGraphicsWindow_resize.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/pixel_buffers/bbPixelBufferWindow.h"

bbFlag bbGraphicsWindow_resize(bbGraphics_app* graphics_app, U32 i, U32 width, U32 height)
{
    bbGraphicsWindow* window = graphics_app->windows[i];
    window->width = width;
    window->height = height;


    bbTry(bbPixelBuffer_resizeWindow(graphics_app, &window->pixel_buffer, width, height));

    return bbSuccess;
}
