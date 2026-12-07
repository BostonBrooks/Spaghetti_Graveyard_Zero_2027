
#include <stdalign.h>
#include <stdlib.h>
#include "engine/dependencies/CSFML.h"

#include "engine/common/bbIntTypes.h"
#include "engine/common/bbTerminal.h"
#include "engine/storage/heap/bbHeap.h"
#include "engine/storage/segmented/bbSegmentedPool.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"

typedef struct bbTextureHeap {
    bbSegmentedPool* texture_pool;

    U32 atlas_width;
    U32 atlas_height;
    U32 layers_per_segment;

    struct bbTextureHeap_segment* segments;
    U32 num_segments;
    U32 segment_capacity;

    U32 largest_slot;
} bbTextureHeap;



typedef struct bbTextureHeap_segment {

    GLuint texture_array;
    U32 largest_slot;
    U32 num_layers;
    struct bbTextureHeap_layer* layers;

} bbTextureHeap_segment;


typedef struct bbTextureHeap_layer {
    bbHeap heap;
} bbTextureSegmentLayer;

typedef struct bbTextureHeap_element {
    U32 segment_index;
    U32 array_layer;
    U32 heap_element_index;

    U32 width;
    U32 height;
} bbTextureHeap_element;


static bbFlag bbTextureHeap_expandSegments(bbTextureHeap *heap) {

    U32 old_capacity = heap->segment_capacity;
    U32 new_capacity = old_capacity == 0? 8 : old_capacity * 2;

    bbTextureHeap_segment* segments = realloc(heap->segments, new_capacity * sizeof(bbTextureHeap_segment));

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

    bbAssert(heap->atlas_width > 0 &&
         heap->atlas_height > 0 &&
         num_layers > 0,
         "Invalid texture array dimensions\n");

    bbTextureHeap *heap = malloc(sizeof(bbTextureHeap));
    bbAssert(heap != NULL, "malloc failed\n");
    *heap = (bbTextureHeap){0};


    bbSegmentedPool* pool;

    bbFlag flag = bbSegmentedPool_new(
        &pool,
        sizeof(bbTextureHeap_element),
        alignof(bbTextureHeap_element),
        1024,
        1527,
        NULL,
        NULL );

    bbAssert (flag == bbSuccess && pool != NULL,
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
    bbTextureHeap_segment* segment = &heap->segments[heap->num_segments];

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

    glCreateTextures(GL_TEXTURE_2D_ARRAY, 1, &texture_array);
    error = glGetError();
    bbAssert(error == GL_NO_ERROR,
             "glCreateTextures failed: 0x%X\n", (unsigned)error);



    glTextureStorage3D(
    texture_array,
    1,                       // Mipmap levels
    GL_RGBA8,                // Internal format
    heap->atlas_width,       // Width
    heap->atlas_height,      // Height
    num_layers               // Number of layers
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


    bbTextureSegmentLayer* layers =
        calloc(num_layers, sizeof(bbTextureSegmentLayer));
    bbAssert(layers != NULL, "calloc failed\n");

    for (U32 i = 0; i < num_layers; i++) {
        flag = bbHeap_init(&layers[i].heap,heap->atlas_height);
        bbAssert(flag == bbSuccess, "bbHeap_init failed\n");
    }


    segment->layers = layers;
    segment->num_layers = num_layers;
    segment->texture_array = texture_array;
    heap->num_segments++;
    return bbSuccess;
}

