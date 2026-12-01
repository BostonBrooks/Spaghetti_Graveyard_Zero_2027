#ifndef BB_TEXTURES_H
#define BB_TEXTURES_H
#include <SFML/Config.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Types.h>

#include "engine/common/bbFlag.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbMutex.h"
#include "engine/common/bbString.h"
#include "engine/storage/dictionary/bbDictionary.h"
#include "engine/storage/segmented/bbSegmentedPool.h"


typedef struct bbTexture {
    bbHandle filename_dict_handle;

    bbHandle* key_dict_handles;
    U32 num_key_dict_handles;
    U32 key_dict_handles_capacity;

    sfTexture* texture;
    U32 reference_count;
    bool smooth;
} bbTexture;

typedef struct bbTextures {
    struct bbTextures* parent;
    char* directory;
    bbSegmentedPool* pool;
    bbDictionary* filename_dict;
    bbDictionary* key_dict;
    pthread_mutex_t mutex;
} bbTextures;

bbFlag bbTextures_init(bbTextures* textures,
                       bbTextures* parent,
                       char* directory);
bbFlag bbTextures_destroy(bbTextures *textures);

bbFlag bbTexture_register(bbTextures* textures,
                          const char* key,
                          const char* filename,
                          bool smooth);

bbFlag bbTexture_acquire(bbTextures *textures, const char* key);
bbFlag bbTexture_release(bbTextures *textures, const char* key);
bbFlag bbTexture_get(bbTextures *textures, sfTexture** texture, const char* key);


#endif // BB_TEXTURES_H