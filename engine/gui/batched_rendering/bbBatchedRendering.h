#ifndef BB_RENDER_BATCH_H
#define BB_RENDER_BATCH_H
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
    GLuint texture_array_binding;
    U32 array_layer;
} bbRenderBatch_element;


typedef bbDynamicArray(bbDrawBuffer_element) bbDrawBuffer_Array;
typedef bbDynamicArray(bbRenderBatch_element) bbRenderBatch_Array;


typedef struct bbBatchedRendering {
    bbDrawBuffer_Array draw_buffer_array;
    bbRenderBatch_Array render_batch_array;
} bbBatchedRendering;

bbFlag bbBatchedRendering_init(bbBatchedRendering* batched_rendering);

bbFlag bbDrawFunction_batched(bbWidget *widget, bbFrame *frame, bbDrawFunction_cl *target);

extern bbBatchedRendering global_batched_rendering;
#endif