
#include <GL/gl.h>

#include "engine/common/bbIntTypes.h"
#include "engine/storage/heap/bbHeap.h"
#include "engine/storage/segmented/bbSegmentedPool.h"

typedef struct bbTextureSegmentLayer {
    bbHeap heap;
} bbTextureSegmentLayer;

struct bbTextureHeap {
    bbSegmentedPool* texture_pool;

    U32 atlas_width;
    U32 atlas_height;
    U32 layers_per_segment;

    bbTextureSegment* segments;
    U32 num_segments;
    U32 segment_capacity;
};



typedef struct bbTextureSegment {

    GLuint texture_array;
    U32 num_layers;
    bbTextureSegmentLayer* layers;

} bbTextureSegment;


struct bbTexture {
    U32 segment_index;
    U32 array_layer;
    U32 heap_element_index;

    U32 width;
    U32 height;
} bbTexture;