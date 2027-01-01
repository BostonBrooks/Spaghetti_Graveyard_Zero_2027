#include "bbRenderingBuffers.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/bbGraphics_app.h"
#include "engine/graphics/widget_sprites/bbWidgetSprite.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include  "engine/graphics/render_pass/bbShader.h"
#include "engine/graphics/batched_rendering/bbRenderingEnvironment_pixelBuffers.inc"
#include "engine/graphics/batched_rendering/bbRenderingEnvironment_widgets.inc"
#include "engine/graphics/batched_rendering/bbRenderingEnvironment_worldSprites.inc"


bbFlag bbRenderingEnvironment_initPixelBuffer(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment);
bbFlag bbRenderingEnvironment_initWidget(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment);
bbFlag bbRenderingEnvironment_initWorld(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment);




bbFlag bbRenderingEnvironment_init(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment)
{

    bbTry(bbRenderingEnvironment_initPixelBuffer(graphics_app, rendering_environment));
    bbTry(bbRenderingEnvironment_initWidget(graphics_app, rendering_environment));
    bbTry(bbRenderingEnvironment_initWorld(graphics_app, rendering_environment));
    return bbSuccess;
}
