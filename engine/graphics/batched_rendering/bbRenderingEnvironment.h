#ifndef BB_RENDERING_ENVIRONMENT_H
#define BB_RENDERING_ENVIRONMENT_H

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbFlag.h"

typedef struct bbWidgetSpriteVertex
{
    GLfloat x,y;
    GLfloat u,v;
    GLuint layer;
    GLuint binding;
} bbWidgetSpriteVertex;

typedef struct {
    bbWidgetSpriteVertex vertices[6];
} bbWidgetSpriteVertexBuffer_element;



typedef struct bbGraphics_app bbGraphics_app;

typedef struct {
    GLuint pixelbuffer_vao;
    GLuint pixelbuffer_vbo;
    GLuint widget_vao;
    GLuint widget_vbo;
    GLuint widget_program;
    //GLint layer_location;
    GLuint pixel_buffer_program;
} bbRenderingEnvironment;

bbFlag bbRenderingEnvironment_init(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment);



#endif //BB_RENDERING_ENVIRONMENT_H