#ifndef BB_RENDER_BATCH_H
#define BB_RENDER_BATCH_H
#include "bbRenderingEnvironment.h"
#include "engine/graphics/sprites/bbWidgetSprite.h"
#include "engine/common/bbDynamicArray.h"

typedef struct {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
    GLuint texture_array;
    U32 array_layer;
} bbDrawBuffer_element;

typedef struct {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
    bbHandle source_render_target;
} bbViewportBuffer_element;

// typedef struct {
//     float x0, y0, x1, y1;
//     float u0, v0, u1, v1;
//     GLuint texture_array_binding;
//     U32 array_layer;
// } bbRenderBatch_element;

typedef struct {
    float vertices[24];
} bbVertexBuffer_element;


typedef bbDynamicArray(bbDrawBuffer_element) bbDrawBuffer_Array;
typedef bbDynamicArray(bbViewportBuffer_element) bbViewportBuffer_Array;
typedef bbDynamicArray(bbVertexBuffer_element) bbVertexBuffer_Array;


typedef struct bbRenderingBuffers {
    bbDrawBuffer_Array draw_buffer_array;
    bbViewportBuffer_Array viewport_buffer_array;
    bbVertexBuffer_Array vertex_buffer_array;
} bbRenderingBuffers;

bbFlag bbRenderingBuffers_init(bbRenderingBuffers *rendering_buffers);


bbFlag bbRenderingBuffers_clear(bbRenderingBuffers* rendering_buffers);

#endif