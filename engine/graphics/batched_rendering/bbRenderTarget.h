#ifndef BB_RENDER_ENVIRONMENT_H
#define BB_RENDER_ENVIRONMENT_H

#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"

typedef struct bbGraphics_app bbGraphics_app;

typedef struct bbRenderTarget {
    GLuint shared_texture;
    GLuint shared_fbo;
    GLenum internal_format;

    U32 width;
    U32 height;

    bbHandle dictionary_handle;

    //Optional window presentation
    sfWindow* window;
    GLuint local_fbo;
} bbRenderTarget;

bbFlag bbRenderTarget_init(bbGraphics_app* graphics_app, bbRenderTarget* target, U32 width, U32 height, char* name);


bbFlag bbRenderTarget_resize(bbGraphics_app* graphics_app, bbRenderTarget* target, U32 width, U32 height);


#endif //BB_RENDER_ENVIRONMENT_H