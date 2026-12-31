#include <stdalign.h>
#include <stdlib.h>
#include "engine/dependencies/CSFML.h"

#include "engine/common/bbIntTypes.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/storage/heap/bbHeap.h"
#include "engine/storage/segmented/bbSegmentedPool.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"

typedef struct bbTextureHeap {
    bbSegmentedPool *texture_pool;

    U32 atlas_width;
    U32 atlas_height;
    U32 layers_per_segment;

    struct bbTextureHeap_segment *segments;
    U32 num_segments;
    U32 segment_capacity;
} bbTextureHeap;


typedef struct bbTextureHeap_segment {
    GLuint texture_array;
    U32 largest_slot;
    U32 num_layers;
    struct bbTextureHeap_layer *layers;
} bbTextureHeap_segment;


typedef struct bbTextureHeap_layer {
    bbHeap heap;
} bbTextureHeap_layer;

typedef struct bbTextureHeap_element {
    U32 segment_index;
    U32 array_layer;
    U32 heap_element_index;

    U32 width;
    U32 height;
} bbTextureHeap_element;


static bbFlag bbTextureHeap_expandSegments(bbTextureHeap *heap) {
    U32 old_capacity = heap->segment_capacity;
    U32 new_capacity = old_capacity == 0 ? 8 : old_capacity * 2;

    bbTextureHeap_segment *segments = realloc(heap->segments, new_capacity * sizeof(bbTextureHeap_segment));

    bbAssert(segments != NULL, "realloc failed\n");

    heap->segment_capacity = new_capacity;
    heap->segments = segments;

    return bbSuccess;
}


bbFlag bbTextureHeap_new(
    bbTextureHeap **Heap,
    U32 atlas_width,
    U32 atlas_height,
    U32 layers_per_segment) {
    bbAssert(atlas_width > 0 &&
             atlas_height > 0 &&
             layers_per_segment > 0,
             "Invalid texture array dimensions\n");

    bbTextureHeap *heap = malloc(sizeof(bbTextureHeap));
    bbAssert(heap != NULL, "malloc failed\n");
    *heap = (bbTextureHeap){0};


    bbSegmentedPool *pool;

    bbFlag flag = bbSegmentedPool_new(
        &pool,
        sizeof(bbTextureHeap_element),
        alignof(bbTextureHeap_element),
        1024,
        1527,
        NULL,
        NULL);

    bbAssert(flag == bbSuccess && pool != NULL,
             "bbSegmentedPool_new() failed");

    heap->texture_pool = pool;

    heap->atlas_width = atlas_width;
    heap->atlas_height = atlas_height;
    heap->layers_per_segment = layers_per_segment;

    heap->segments = NULL;
    heap->num_segments = 0;
    heap->segment_capacity = 0;

    *Heap = heap;

    return flag;
}

static bbFlag bbTextureHeap_newSegment(bbTextureHeap *heap, U32 num_layers) {
    bbFlag flag;

    if (heap->num_segments == heap->segment_capacity) {
        flag = bbTextureHeap_expandSegments(heap);
        bbAssert(flag == bbSuccess, "bbTextureHeap_expandSegments failed\n");
    }
    bbTextureHeap_segment *segment = &heap->segments[heap->num_segments];

    *segment = (bbTextureHeap_segment){0};
    //new opengl texture array
    GLint max_texture_size;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE,
                  &max_texture_size);
    bbAssert(heap->atlas_width <= max_texture_size &&
             heap->atlas_height <= max_texture_size,
             "Atlas size exceeds GL_MAX_TEXTURE_SIZE\n");


    GLint max_array_layers;
    glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS,
                  &max_array_layers);
    bbAssert(num_layers <= max_array_layers,
             "segment layers exceeds GL_MAX_ARRAY_TEXTURE_LAYERS\n");


    GLuint texture_array;
    GLenum error;

    while ((error = glGetError()) != GL_NO_ERROR)
    {
        printf("Pre-existing GL error: 0x%x\n", error);
    }

    glCreateTextures(GL_TEXTURE_2D_ARRAY, 1, &texture_array);
    error = glGetError();
    bbAssert(error == GL_NO_ERROR,
             "glCreateTextures failed: 0x%X\n", (unsigned)error);


    glTextureStorage3D(
        texture_array,
        1, // Mipmap levels
        GL_RGBA8, // Internal format
        heap->atlas_width, // Width
        heap->atlas_height, // Height
        num_layers // Number of layers
    );

    error = glGetError();
    bbAssert(error == GL_NO_ERROR,
             "glTextureStorage3D failed: 0x%X\n", (unsigned)error);

    glTextureParameteri(texture_array, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    error = glGetError();
    bbAssert(error == GL_NO_ERROR,
             "glTextureParameteri failed: 0x%X\n", (unsigned)error);

    glTextureParameteri(texture_array, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    error = glGetError();
    bbAssert(error == GL_NO_ERROR,
             "glTextureParameteri failed: 0x%X\n", (unsigned)error);


    U8 colour[4] = {0, 0, 0, 0};

    glClearTexImage(
        texture_array,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        colour
    );

    error = glGetError();
    bbAssert(error == GL_NO_ERROR,
             "glClearTexImage failed: 0x%X\n", (unsigned)error);


    bbTextureHeap_layer *layers =
            calloc(num_layers, sizeof(bbTextureHeap_layer));
    bbAssert(layers != NULL, "calloc failed\n");

    for (U32 i = 0; i < num_layers; i++) {
        flag = bbHeap_init(&layers[i].heap, heap->atlas_height);
        bbAssert(flag == bbSuccess, "bbHeap_init failed\n");
    }


    segment->layers = layers;
    segment->num_layers = num_layers;
    segment->texture_array = texture_array;
    heap->num_segments++;
    return bbSuccess;
}

//TODO Prioritise allocating to segments that are more full
bbFlag bbTextureHeap_newTexture(
    bbTextureHeap *heap,
    bbHandle *handle,
    U32 width,
    U32 height) {

    bbAssert(width > 0 && width <= heap->atlas_width,
             "Invalid texture width\n");

    bbAssert(height > 0 && height <= heap->atlas_height,
             "Invalid texture height\n");

    bbFlag flag;

    bbTextureHeap_segment *segment;
    U32 segment_index;
    for (segment_index = 0; segment_index < heap->num_segments; segment_index++) {
        segment = &heap->segments[segment_index];
        if (segment->largest_slot >= height) break;
    }

    if (segment_index == heap->num_segments) {
        flag = bbTextureHeap_newSegment(heap, heap->layers_per_segment);
        bbAssert(flag == bbSuccess, "bbTextureHeap_newSegment failed\n");
    }
    segment = &heap->segments[segment_index];

    U32 layer_index = UINT32_MAX;
    U32 best_size = UINT32_MAX;

    for (U32 i = 0; i < segment->num_layers; i++) {
        bbTextureHeap_layer *layer = &segment->layers[i];
        U32 size = layer->heap.largest_size;

        if (size < height) continue;

        if (layer_index == UINT32_MAX || size < best_size) {
            layer_index = i;
            best_size = size;

            if (size == height) break;
        }
    }

    bbAssert(layer_index != UINT32_MAX,
             "No suitable texture layer\n");

    bbTextureHeap_layer *layer = &segment->layers[layer_index];


    U32 heap_index;
    flag = bbHeap_alloc(&layer->heap, height, &heap_index);
    bbAssert(flag == bbSuccess, "bbHeap_alloc failed, flag = %d\n", flag);

    U32 largest_size = 0;
    for (U32 i = 0; i < segment->num_layers; i++) {
        U32 size = segment->layers[i].heap.largest_size;
        if (size > largest_size) largest_size = size;
    }
    segment->largest_slot = largest_size;

    bbHandle texture_handle;
    bbTextureHeap_element *texture_element;
    flag = bbSegmentedPool_alloc(heap->texture_pool, &texture_handle, (void **) &texture_element);
    bbAssert(flag == bbSuccess, "bbSegmentedPool_alloc failed\n");
    texture_element->segment_index = segment_index;
    texture_element->array_layer = layer_index;
    texture_element->heap_element_index = heap_index;
    texture_element->width = width;
    texture_element->height = height;

    *handle = texture_handle;

    return bbSuccess;
}

bbFlag bbTextureHeap_freeTexture(
    bbTextureHeap *heap,
    bbHandle texture_handle) {
    bbTextureHeap_element *texture_element;

    bbTry(bbSegmentedPool_lookup(
        heap->texture_pool,
        texture_handle,
        (void **) &texture_element));

    U32 segment_index = texture_element->segment_index;
    U32 array_layer = texture_element->array_layer;
    U32 heap_element_index = texture_element->heap_element_index;

    bbTextureHeap_segment *segment =
            &heap->segments[segment_index];

    bbTextureHeap_layer *layer =
            &segment->layers[array_layer];

    bbHeap_free(&layer->heap, heap_element_index);

    if (layer->heap.largest_size > segment->largest_slot) {
        segment->largest_slot = layer->heap.largest_size;
    }

    bbSegmentedPool_free(heap->texture_pool, texture_handle);

    return bbSuccess;
}

bbFlag bbTextureHeap_getTextureRect(
    bbTextureHeap *heap,
    bbHandle texture_handle,
    bbTextureRect *texture_rect) {
    bbTextureHeap_element *texture_element;

    bbFlag flag = bbSegmentedPool_lookup(
        heap->texture_pool,
        texture_handle,
        (void **) &texture_element);

    bbAssert(flag == bbSuccess, "bbSegmentedPool_lookup failed\n");

    bbTextureHeap_segment *segment = &heap->segments[texture_element->segment_index];
    bbTextureHeap_layer *layer = &segment->layers[texture_element->array_layer];

    U32 top;
    U32 height;
    flag = bbHeap_lookup(
        &layer->heap,
        texture_element->heap_element_index,
        &top,
        &height);
    bbAssert(flag == bbSuccess, "bbHeap_lookup failed\n");

    texture_rect->texture_segment = texture_element->segment_index;
    texture_rect->texture_array = segment->texture_array;
    texture_rect->array_layer = texture_element->array_layer;

    texture_rect->texture_top = top;
    texture_rect->texture_bottom = top + height;
    texture_rect->texture_left = 0;
    texture_rect->texture_right = texture_element->width;

    texture_rect->atlas_width = heap->atlas_width;
    texture_rect->atlas_height = heap->atlas_height;

    return bbSuccess;
}

bbFlag bbTextureHeap_uploadImage(
    bbTextureHeap* heap,
    bbHandle texture_handle,
    const U8* pixels) {
    bbAssert(pixels != NULL, "NULL pixel data\n");

    bbTextureRect texture_rect;

    bbTextureHeap_getTextureRect(heap, texture_handle, &texture_rect);

    glTextureSubImage3D(
    texture_rect.texture_array,
    0,                          // Mipmap level
    texture_rect.texture_left,  // X offset
    texture_rect.texture_top,   // Y offset
    texture_rect.array_layer,   // Layer index
    texture_rect.texture_right - texture_rect.texture_left,// Width
    texture_rect.texture_bottom - texture_rect.texture_top,// Height
    1,                          // Number of layers to upload
    GL_RGBA,
    GL_UNSIGNED_BYTE,
    pixels);


    GLenum error = glGetError();
    bbAssert(error == GL_NO_ERROR,
             "glTextureSubImage3D failed: 0x%X\n", (unsigned)error);

    return bbSuccess;

}


bbFlag bbTextureHeap_destroy(bbTextureHeap *heap) {
    bbNotImplemented();

    return bbStub;
}