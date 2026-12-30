#ifndef BB_RENDER_BATCH_H
#define BB_RENDER_BATCH_H
#include "bbRenderingEnvironment.h"
#include "engine/graphics/widget_sprites/bbWidgetSprite.h"
#include "engine/common/bbDynamicArray.h"

typedef struct {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
    GLuint texture_array;
    U32 array_layer;
} bbWidgetDrawBuffer_element;

typedef struct {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
    GLuint texture_array;
    U32 array_layer;
} bbWorldDrawBuffer_element;

typedef struct {
    float x0, y0, x1, y1;
    float u0, v0, u1, v1;
    bbHandle pixel_buffer;
} bbPixelBuffer_element;

// typedef struct {
//     float x0, y0, x1, y1;
//     float u0, v0, u1, v1;
//     GLuint texture_array_binding;
//     U32 array_layer;
// } bbRenderBatch_element;

typedef struct {
    float vertices[24];
} bbVertexBuffer_element;


typedef bbDynamicArray(bbWidgetDrawBuffer_element) bbWidgetDrawBuffer_Array;
typedef bbDynamicArray(bbWorldDrawBuffer_element) bbWorldDrawBuffer_Array;
typedef bbDynamicArray(bbPixelBuffer_element) bbPixelBuffer_Array;
typedef bbDynamicArray(bbVertexBuffer_element) bbVertexBuffer_Array;


typedef struct bbRenderingBuffers {
    bbWidgetDrawBuffer_Array widget_draw_buffer_array;
    bbWorldDrawBuffer_Array world_draw_buffer_array;
    bbPixelBuffer_Array pixel_buffer_array;
    bbVertexBuffer_Array vertex_buffer_array;
} bbRenderingBuffers;

bbFlag bbRenderingBuffers_init(bbRenderingBuffers *rendering_buffers);


bbFlag bbRenderingBuffers_clear(bbRenderingBuffers* rendering_buffers);

#endif