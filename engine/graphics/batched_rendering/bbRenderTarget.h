#ifndef BB_RENDER_ENVIRONMENT_H
#define BB_RENDER_ENVIRONMENT_H

#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/bbGraphics_app.h"

typedef struct bbGraphics_app bbGraphics_app;

typedef struct bbRenderTarget {
    GLuint shared_texture;
    GLuint shared_fbo;
    GLuint local_fbo;
    sfWindow *window;
} bbRenderTarget;

bbFlag bbRenderTarget_init(bbGraphics_app* graphics_app, bbRenderTarget* target, U32 height, U32 width, char* name);

#endif //BB_RENDER_ENVIRONMENT_H