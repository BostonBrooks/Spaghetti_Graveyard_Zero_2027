// Not thread-safe.
// See engine/graphics/README.md for thread ownership rules.

#ifndef BB_TEXTURES_H
#define BB_TEXTURES_H
#include <SFML/Config.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Types.h>

#include "engine/common/bbFlag.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbMutex.h"
#include "engine/common/bbString.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include "engine/storage/dictionary/bbDictionary.h"
#include "engine/storage/segmented/bbSegmentedPool.h"


typedef struct bbTexture {
    bbHandle filename_dict_handle;

    bbHandle* key_dict_handles;
    U32 num_key_dict_handles;
    U32 key_dict_handles_capacity;

    bbHandle texture_heap_handle;
    U32 reference_count;
} bbTexture;

typedef struct bbTextures {
    struct bbTextures* parent;
    bbTextureHeap* texture_heap;
    char* directory;
    bbSegmentedPool* pool;
    bbDictionary* filename_dict;
    bbDictionary* key_dict;
} bbTextures;


typedef struct bbTexture_ref {
    bbTextures* owner;
    bbTexture* texture;
} bbTexture_ref;

bbFlag bbTextures_init(bbTextures* textures,
                       bbTextures* parent,
                       bbTextureHeap* texture_heap,
                       const char* directory);

bbFlag bbTextures_destroy(bbTextures *textures);

bbFlag bbTexture_register(bbTextures* textures,
                          const char* key,
                          const char* filename);

bbFlag bbTexture_acquire(bbTextures *textures, const char* key, bbTexture_ref* ref);


bbFlag bbTexture_acquireRef(bbTexture_ref* ref);
bbFlag bbTexture_release(bbTexture_ref* ref);

bbFlag bbTexture_getRef(bbTextures *textures, bbTexture_ref* texture, const char* key);
bbFlag bbTexture_getRect(bbTexture_ref *ref, bbTextureRect *rect);


#endif // BB_TEXTURES_H