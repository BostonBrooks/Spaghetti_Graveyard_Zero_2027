#ifndef BB_RENDER_ENVIRONMENT_H
#define BB_RENDER_ENVIRONMENT_H

#include "engine/dependencies/CSFML.h"

typedef struct bbRenderTarget {
    GLuint shared_texture;
    GLuint shared_fbo;
    GLuint local_fbo;
    sfWindow *window;
} bbRenderTarget;

#endif //BB_RENDER_ENVIRONMENT_H