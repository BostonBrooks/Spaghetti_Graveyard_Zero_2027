#ifndef BB_RENDERING_ENVIRONMENT_H
#define BB_RENDERING_ENVIRONMENT_H

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"





typedef struct bbGraphics_app bbGraphics_app;

typedef struct {
    GLuint pixelbuffer_vao;
    GLuint pixelbuffer_vbo;
    GLuint pixel_buffer_program;

    GLuint widget_vao;
    GLuint widget_vbo;
    GLuint widget_program;

    GLuint world_vao;
    GLuint world_vbo;
    GLuint world_program;
    GLint  buffer_size_id;
    GLint  scale_id;
    GLint  camera_sub_square_id;
    GLint  delta_square_id;

} bbRenderingEnvironment;

bbFlag bbRenderingEnvironment_init(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment);



#endif //BB_RENDERING_ENVIRONMENT_H