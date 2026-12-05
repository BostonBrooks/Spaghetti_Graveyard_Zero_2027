#ifndef BB_TEXTURE_HEAP_H
#define BB_TEXTURE_HEAP_H
#include "engine/common/bbFlag.h"

typedef struct bbTextureHeap bbTextureHeap;

typedef struct bbTextureRegion {
    U32 atlas;
    U32 x;
    U32 y;
    U32 width;
    U32 height;
} bbTextureRegion;

///If atlas_width == 0 && atlas_height == 0
///use maximum sized atlas.
bbFlag bbTextureHeap_new(
    bbTextureHeap** heap,
    U32 atlas_width,
    U32 atlas_height,
    U32 atlas_layers);

bbFlag bbTextureHeap_alloc(
    bbTextureHeap* heap,
    U32 width,
    U32 height,
    bbHandle* handle);

bbFlag bbTextureHeap_free(
    bbTextureHeap* heap,
    bbHandle handle);

bbFlag bbTextureHeap_lookup(
    bbTextureHeap* heap,
    bbHandle handle,
    bbTextureRegion* region);

bbFlag bbTextureHeap_delete(
    bbTextureHeap* heap);

bbFlag bbTextureHeap_upload(
    bbTextureHeap* heap,
    bbHandle handle,
    const void* pixels);

#endif //BB_TEXTURE_HEAP_H