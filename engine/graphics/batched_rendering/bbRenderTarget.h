#ifndef BB_RENDER_ENVIRONMENT_H
#define BB_RENDER_ENVIRONMENT_H

#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/offscreen_buffers/bbOffscreenBuffers.h"

typedef struct bbGraphics_app bbGraphics_app;



bbFlag bbRenderTarget_init(bbGraphics_app* graphics_app, bbOffscreenBuffer* target, U32 width, U32 height, char* name);


bbFlag bbRenderTarget_resize(bbGraphics_app* graphics_app, bbOffscreenBuffer* target, U32 width, U32 height);


#endif //BB_RENDER_ENVIRONMENT_H