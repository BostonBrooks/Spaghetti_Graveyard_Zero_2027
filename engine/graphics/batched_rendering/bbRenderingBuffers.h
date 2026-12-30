#ifndef BB_RENDER_BATCH_H
#define BB_RENDER_BATCH_H
#include "bbRenderingEnvironment.h"
#include "engine/graphics/widget_sprites/bbWidgetSprite.h"
#include "engine/common/bbDynamicArray.h"

#define BB_MAX_SPRITE_BINDINGS 4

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
} bbPixelDrawBuffer_element;

// typedef struct {
//     float x0, y0, x1, y1;
//     float u0, v0, u1, v1;
//     GLuint texture_array_binding;
//     U32 array_layer;
// } bbRenderBatch_element;

// typedef struct {
//     float vertices[24];
// } bbWidgetVertexBuffer_element;

typedef struct bbWidgetSpriteBatchBuffer_element {
    U32 first_vertex;
    U32 vertex_count;
    U32 binding_count;
    GLuint textures[BB_MAX_SPRITE_BINDINGS];
} bbWidgetSpriteBatchBuffer_element;



typedef struct bbWorldSpriteBatchBuffer_element {
    U32 first_vertex;
    U32 vertex_count;
    U32 binding_count;
    GLuint textures[BB_MAX_SPRITE_BINDINGS];
} bbWorldSpriteBatchBuffer_element;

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

typedef struct bbWorldSpriteVertex
{
    GLfloat x,y;
    GLfloat u,v;
    GLuint layer;
    GLuint binding;
} bbWorldSpriteVertex;

typedef struct {
    bbWorldSpriteVertex vertices[6];
} bbWorldSpriteVertexBuffer_element;

typedef bbDynamicArray(bbPixelDrawBuffer_element) bbPixelDrawBuffer_Array;

typedef bbDynamicArray(bbWidgetDrawBuffer_element) bbWidgetDrawBuffer_Array;
typedef bbDynamicArray(bbWidgetSpriteVertexBuffer_element) bbWidgetVertexBuffer_Array;
typedef bbDynamicArray(bbWidgetSpriteBatchBuffer_element) bbWidgetSpriteBatchBuffer_Array;

typedef bbDynamicArray(bbWorldDrawBuffer_element) bbWorldDrawBuffer_Array;
typedef bbDynamicArray(bbWorldSpriteVertexBuffer_element) bbWorldVertexBuffer_Array;
typedef bbDynamicArray(bbWorldSpriteBatchBuffer_element) bbWorldSpriteBatchBuffer_Array;


typedef struct bbRenderingBuffers {
    bbPixelDrawBuffer_Array pixel_buffer_array;
    bbWidgetDrawBuffer_Array widget_draw_buffer_array;
    bbWidgetVertexBuffer_Array widget_vertex_buffer_array;
    bbWidgetSpriteBatchBuffer_Array widget_batch_buffer_array;

    bbWorldDrawBuffer_Array world_draw_buffer_array;
    bbWorldVertexBuffer_Array world_vertex_buffer_array;
    bbWorldSpriteBatchBuffer_Array world_batch_buffer_array;

    GLint max_bindings;
} bbRenderingBuffers;

bbFlag bbRenderingBuffers_init(bbRenderingBuffers *rendering_buffers);


bbFlag bbRenderingBuffers_clear(bbRenderingBuffers* rendering_buffers);

#endif