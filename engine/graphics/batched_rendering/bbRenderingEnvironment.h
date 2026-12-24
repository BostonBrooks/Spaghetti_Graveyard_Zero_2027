#ifndef BB_BATCHED_RENDERER_H
#define BB_BATCHED_RENDERER_H

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"

typedef struct bbGraphics_app bbGraphics_app;

typedef struct {
    GLuint vao;
    GLuint vbo;
    GLuint program;
    GLint layer_location;
    GLuint viewport_program;
} bbRenderingEnvironment;

bbFlag bbRenderingEnvironment_init(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment);



#endif //BB_BATCHED_RENDERER_H