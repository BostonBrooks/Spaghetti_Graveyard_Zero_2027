#ifndef BB_BATCHED_RENDERER_H
#define BB_BATCHED_RENDERER_H

#include "engine/gui/bbGUI.h"
#include "engine/gui/bbScreenCoords.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"

typedef struct {
    GLuint vao;
    GLuint vbo;
    GLuint program;
    GLint layer_location;
} bbRenderingEnvironment;


bbFlag bbRenderingEnvironment_init(bbRenderingEnvironment *rendering_environment);



#endif //BB_BATCHED_RENDERER_H