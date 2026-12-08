#include "engine/graphics/textures/bbTextures.h"

#include <pthread.h>
#include <stdalign.h>
#include <SFML/Graphics/Text.h>
#include <SFML/Graphics/Texture.h>

#include "engine/common/bbMutex.h"
#include "engine/common/bbTerminal.h"

static bbFlag bbTexturesPool_init_fn(bbSegmentedPool* pool, void* object, void* cl) {

    bbTexture* bb_texture = (bbTexture*)object;
    *bb_texture = (bbTexture){0};

    return bbSuccess;
}


bbFlag bbTextures_init(bbTextures* textures,
                       bbTextures* parent,
                       char* directory) {
    int flag_int = pthread_mutex_init(&textures->mutex,NULL);
    bbAssert(flag_int == 0, "pthread_mutex_init failed\n");

    bbStr_duplicate(&textures->directory,directory);

    textures->parent = parent;
    bbFlag flag;
    flag = bbSegmentedPool_new(
        &textures->pool,
        sizeof(bbTexture),
        alignof(bbTexture),
        1024,
        1990,
        bbTexturesPool_init_fn,
        NULL);
    bbAssert(flag == bbSuccess, "bbSegmentedPool_new failed\n");

    flag = bbDictionary_new(&textures->filename_dict,2000,8);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");
    flag = bbDictionary_new(&textures->key_dict,2000,8);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");

    return bbSuccess;
}


//TODO free bbTexture->key_dict_handles
//TODO release all textures used by this bbTextures
bbFlag bbTextures_destroy(bbTextures *textures) {
    free(textures->directory);
    bbSegmentedPool_delete(&textures->pool);
    bbDictionary_delete(textures->filename_dict);
    bbDictionary_delete(textures->key_dict);
    pthread_mutex_destroy(&textures->mutex);

    return bbSuccess;
}

static bbFlag bbTexture_lookup(
    bbTextures* textures,
    bbTexture_ref* texture_ref,
    const char* key)
{
    bbTextures* current = textures;

    while (current != NULL) {

        bbMutexLock(&current->mutex);

        bbHandle texture_handle;

        bbFlag flag = bbDictionary_lookup(
            current->key_dict,
            key, &texture_handle, NULL);

        if (flag == bbSuccess) {

            flag = bbSegmentedPool_lookup(
                current->pool,
                texture_handle, (void**)&texture_ref->texture);

            bbAssert(flag == bbSuccess,
                "Texture found in dict but not pool\n");

            texture_ref->owner = current;

            // Deliberately leave the mutex locked.
            return bbSuccess;
        }

        bbMutexUnlock(&current->mutex);

        bbAssert(flag == bbEmpty,
            "Dictionary lookup failed\n");

        current = current->parent;
    }

    texture_ref->texture = NULL;
    texture_ref->owner = NULL;
    return bbEmpty;
}
///The caller must hold textures->mutex to safely call this function
static bbFlag bbTexture_addKey(bbTextures *textures, bbTexture* bb_texture, const char* key) {

    bbHandle texture_handle;
    bbFlag flag = bbSegmentedPool_reverseLookup(textures->pool,bb_texture,&texture_handle);
    bbAssert(flag == bbSuccess, "bb_texture not found in textures->pool\n");
    bbHandle dict_handle;

    bbHandle texture_handle2;
    flag = bbDictionary_lookup(textures->key_dict,key,&texture_handle2,NULL);
    if (flag == bbSuccess) {

        bbAssert(texture_handle.u64 == texture_handle2.u64,
            "key already exists in textures->key_dict\n");
        return bbSuccess;

    }

    if (bb_texture->key_dict_handles == NULL) {
        bbHandle* dict_handles = calloc(4,sizeof(bbHandle));
        bbAssert(dict_handles != NULL, "calloc failed\n");
        bb_texture->key_dict_handles = dict_handles;
        bb_texture->num_key_dict_handles = 0;
        bb_texture->key_dict_handles_capacity = 4;

    } else if (bb_texture->num_key_dict_handles ==
        bb_texture->key_dict_handles_capacity ) {

        bbAssert(
            bb_texture->key_dict_handles_capacity <= UINT32_MAX / 2 &&
            bb_texture->key_dict_handles_capacity <= SIZE_MAX / 2/ sizeof(bbHandle),
            "bbTexture has a huge number of keys\n");

        U32 new_capacity = bb_texture->key_dict_handles_capacity * 2;

        bbHandle* dict_handles = realloc(bb_texture->key_dict_handles,new_capacity*sizeof(bbHandle));
        bbAssert(dict_handles != NULL, "realloc failed\n");

        for (U32 i = bb_texture->key_dict_handles_capacity; i < new_capacity; i++) {
            dict_handles[i] = (bbHandle){ 0 };
        }
        bb_texture->key_dict_handles = dict_handles;
        bb_texture->key_dict_handles_capacity = new_capacity;
    }



    flag = bbDictionary_add(textures->key_dict,key,texture_handle,&dict_handle);
    bbAssert(flag == bbSuccess, "bbDictionary_add failed\n");


    bb_texture->key_dict_handles[bb_texture->num_key_dict_handles] = dict_handle;
    bb_texture->num_key_dict_handles++;

    return bbSuccess;
}

bbFlag bbTexture_register(bbTextures* textures,
                          const char* key,
                          const char* filename,
                          bool smooth) {
    bbMutexLock(&textures->mutex);

    bbHandle existing_handle;
    bbHandle filename_dict_handle;
    bbFlag flag = bbDictionary_lookup(textures->filename_dict,filename,&existing_handle,&filename_dict_handle);

    if (flag == bbSuccess) {
        bbTexture* bb_texture;
        flag = bbSegmentedPool_lookup(textures->pool,existing_handle,(void**)&bb_texture);
        bbAssert(flag == bbSuccess, "bbSegmentedPool_lookup failed\n");
        flag = bbTexture_addKey(textures,bb_texture,key);
        bbAssert(flag == bbSuccess, "bbTexture_addKey failed\n");
        //Dont update bb_texture.smooth
    } else {
        bbTexture* bb_texture;
        bbHandle texture_handle;
        flag = bbSegmentedPool_alloc(textures->pool,&texture_handle,(void**)&bb_texture);
        bbAssert(flag == bbSuccess, "bbSegmentedPool_alloc failed\n");
        flag = bbDictionary_add(textures->filename_dict,filename,texture_handle,&filename_dict_handle);
        bbAssert(flag == bbSuccess, "bbDictionary_add failed\n");
        flag = bbTexture_addKey(textures,bb_texture,key);
        bbAssert(flag == bbSuccess, "bbTexture_addKey failed\n");

        bb_texture->filename_dict_handle = filename_dict_handle;
        bb_texture->smooth = smooth;

    }

    bbMutexUnlock(&textures->mutex);

    return bbSuccess;
}


bbFlag bbTexture_acquire(bbTextures *textures, const char* key) {


    bbTexture* bb_texture;
    bbTexture_ref ref;
    bbFlag flag =  bbTexture_lookup(&textures,key,&bb_texture);

    if (flag != bbSuccess) {return flag;}

    if (bb_texture->reference_count == 0) {
        char filename[1024];
        bbDictionary_getKey(
            textures->filename_dict,
            filename,
            bb_texture->filename_dict_handle);

        char file_path[1024];
        snprintf(file_path,1024,"%s/%s", textures->directory,filename);
        sfTexture* sf_texture =
        sfTexture_createFromFile(file_path, NULL);
        bbAssert(sf_texture != NULL, "sfTexture_createFromFile failed\n");
        if (bb_texture->smooth) {
            sfTexture_setSmooth(sf_texture,sfTrue);
        } else {
            sfTexture_setSmooth(sf_texture,sfFalse);
        }
        bb_texture->texture = sf_texture;
    }

    bbAssert(bb_texture->reference_count < UINT32_MAX,
         "Texture reference count overflow\n");
    bb_texture->reference_count++;

    bbMutexUnlock(&textures->mutex);

    return bbSuccess;
}


bbFlag bbTexture_release(bbTextures *textures, const char* key) {

    bbTexture* bb_texture;
    bbFlag flag =  bbTexture_lookup(&textures,key,&bb_texture);

    if (flag != bbSuccess) {return flag;}

    bbAssert(bb_texture->reference_count > 0,
        "Texture reference count underflow\n");

    bb_texture->reference_count--;
    if (bb_texture->reference_count == 0) {
        sfTexture_destroy(bb_texture->texture);
        bb_texture->texture = NULL;
    }
    bbMutexUnlock(&textures->mutex);

    return bbSuccess;
}

bbFlag bbTexture_get(bbTextures *textures, sfTexture** texture, const char* key) {

    bbTexture* bb_texture;
    bbFlag flag =  bbTexture_lookup(&textures,key,&bb_texture);

    if (flag != bbSuccess) {
        *texture = NULL;
        return flag;
    }
    bbAssert(bb_texture!=NULL,"texture lookup passed but returned NULL\n");
    bbAssert(bb_texture->texture != NULL,"getting a texture not loaded\n");
    *texture = bb_texture->texture;

    bbMutexUnlock(&textures->mutex);

    return bbSuccess;
}

