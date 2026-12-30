// Not thread-safe.
// See engine/graphics/README.md for thread ownership rules.

#ifndef BB_TEXTURES_H
#define BB_TEXTURES_H
#include "engine/dependencies/CSFML.h"

#include "engine/common/bbFlag.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbMutex.h"
#include "engine/common/bbString.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"
#include "engine/storage/dictionary/bbDictionary.h"
#include "engine/storage/segmented/bbSegmentedList.h"
#include "engine/storage/segmented/bbSegmentedPool.h"


typedef struct bbTexture {
    bbHandle filename_dict_handle;

    bbHandle* key_dict_handles;
    U32 num_key_dict_handles;
    U32 key_dict_handles_capacity;

    bbHandle texture_heap_handle;
    U32 reference_count;

    bbList_element cleanup_list;
} bbTexture;


/// Filename uniqueness is local to a single bbTextures collection.
/// Different collections may load the same source file independently.
typedef struct bbTextures {
    struct bbTextures* parent;
    bbTextureHeap* texture_heap;
    char* directory;
    bbSegmentedPool* pool;
    bbDictionary* filename_dict;
    bbDictionary* key_dict;

    bbSegmentedList cleanup_list;
} bbTextures;

typedef struct bbTextureDatabases
{
    //Each bbTextures is a lookup table containing texture filenames
    //A null pointer is unused and may be overwritten
    bbTextures** tables;
    //keep track of the number of bbTextures pointers are allocated
    U32 capacity;
    //each lookup table has a name
    bbDictionary* names;
} bbTextureDatabases;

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


///TODO _release decrements reference count, adds to cleanup list if reference count becomes 0
///TODO _acquire increments reference count, removes from cleanup list if reference count was 0
///TODO _cleanup destroys textures in cleanup list.
bbFlag bbTexture_acquire(bbTextures *textures, const char* key, bbTexture_ref* ref);
bbFlag bbTexture_acquireRef(bbTexture_ref* ref);
bbFlag bbTexture_release(bbTexture_ref* ref);
bbFlag bbTextures_cleanup(bbTextures* textures);

bbFlag bbTexture_getRef(bbTextures *textures, bbTexture_ref* texture, const char* key);
bbFlag bbTexture_getRect(bbTexture_ref *ref, bbTextureRect *rect);


#endif // BB_TEXTURES_H