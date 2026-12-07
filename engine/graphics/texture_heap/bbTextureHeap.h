#ifndef BB_TEXTURE_HEAP_H
#define BB_TEXTURE_HEAP_H

#include  "engine/dependencies/CSFML.h"

#include "engine/common/bbFlag.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbIntTypes.h"


typedef struct bbTextureHeap bbTextureHeap;

typedef struct bbTextureHeap_segment bbTextureHeap_segment;

typedef struct bbTextureHeap_element bbTextureHeap_element;

typedef struct bbTextureRect {
    U32 texture_segment;
    GLuint texture_array;
    U32 array_layer;

    U32 texture_top;
    U32 texture_bottom;
    U32 texture_left;
    U32 texture_right;

    U32 atlas_width;
    U32 atlas_height;
} bbTextureRect;


bbFlag bbTextureHeap_deleteTexture(
    bbTextureHeap *heap,
    bbHandle texture_handle
);



bbFlag bbTextureHeap_new(
    bbTextureHeap **heap,
    U32 atlas_width,
    U32 atlas_height,
    U32 layers_per_segment);

bbFlag bbTextureHeap_destroy(bbTextureHeap *heap);

bbFlag bbTextureHeap_newTexture(
    bbTextureHeap* heap,
    bbHandle* handle,
    U32 height,
    U32 width);

bbFlag bbTextureHeap_deleteTexture(
    bbTextureHeap *heap,
    bbHandle texture_handle
);

bbFlag bbTextureHeap_getTextureRect(
    bbTextureHeap *heap,
    bbHandle texture_handle,
    bbTextureRect *texture_rect);

bbFlag bbTextureHeap_uploadImage(
    bbTextureHeap* heap,
    bbHandle texture_handle,
    U32 height,
    U32 width,
    U8* pixels);

bbFlag bbTextureHeap_integrityCheck(bbTextureHeap *heap);
#endif //BB_TEXTURE_HEAP_H