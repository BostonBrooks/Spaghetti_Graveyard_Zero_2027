#include "engine/graphics/textures/bbTextures.h"
#include <pthread.h>
#include <stdalign.h>

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbMutex.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/texture_heap/bbTextureHeap_loadImage.h"


static bbFlag bbTexturesPool_init_fn(bbSegmentedPool *pool, void *object, void *cl) {
    bbTexture *bb_texture = (bbTexture *) object;
    *bb_texture = (bbTexture){0};

    return bbSuccess;
}


bbFlag bbTextures_init(bbTextures *textures,
                       bbTextures *parent,
                       bbTextureHeap *texture_heap,
                       const char *directory) {

    bbStr_duplicate(&textures->directory, directory);

    textures->parent = parent;
    textures->texture_heap = texture_heap;

    //TODO should textures inherit pool from parent?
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

    flag = bbDictionary_new(&textures->filename_dict, 2000, 8);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");
    flag = bbDictionary_new(&textures->key_dict, 2000, 8);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");

    bbSegmentedList_init(
        &textures->cleanup_list,
        textures->pool,
        offsetof(bbTexture,cleanup_list),
        458,
        NULL);

    return bbSuccess;
}
//TODO free bbTexture->key_dict_handles
bbFlag bbTextures_destroy(bbTextures *textures) {
    free(textures->directory);
    bbSegmentedPool_delete(&textures->pool);
    bbDictionary_delete(textures->filename_dict);
    bbDictionary_delete(textures->key_dict);

    return bbSuccess;
}

///textures is modified by bbTexture_lookup
static bbFlag bbTexture_lookup(
    bbTextures** textures,
    const char* key,
    bbTexture** texture)
{
    bbTextures* current = *textures;
    while (current != NULL) {
        bbHandle texture_handle;
        bbFlag flag = bbDictionary_lookup(
            current->key_dict,
            key, &texture_handle, NULL);
        if (flag == bbSuccess) {
            flag = bbSegmentedPool_lookup(
                current->pool,
                texture_handle, (void**)texture);
            bbAssert(flag == bbSuccess,
                "Texture found in dict but not pool\n");
            *textures = current;
            // Deliberately leave the mutex locked.
            return bbSuccess;
        }

        bbAssert(flag == bbEmpty,
            "Dictionary lookup failed\n");
        current = current->parent;
    }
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
                          const char* filename) {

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
    }

    return bbSuccess;
}



bbFlag bbTexture_acquire(bbTextures *textures, const char* key, bbTexture_ref* ref)
{


    bbTexture* bb_texture;
    bbFlag flag =  bbTexture_lookup(&textures,key,&bb_texture);



    if (flag != bbSuccess) {return flag;}

    if (bb_texture->reference_count == 0) {

        if (bb_texture->cleanup_list.list_id == textures->cleanup_list.list.list_id) {

            bbSegmentedList_remove(&textures->cleanup_list,bb_texture);

        } else {
            char* filename;
            flag = bbDictionary_duplicateKey(
                textures->filename_dict,
                bb_texture->filename_dict_handle,
                &filename);

            bbAssert(flag != bbFull,"file name truncated by bbDictionary_getKeyN\n");

            char file_path[1024];
            int length = snprintf(file_path,1024,"%s/%s", textures->directory,filename);

            free(filename);
            bbAssert(length >= 0, "snprintf failed\n");

            bbAssert((size_t)length < sizeof(file_path),
                     "File path truncated\n");

            bbHandle heap_handle;
            flag = bbTextureHeap_loadImage(
                textures->texture_heap,
                &heap_handle,
                file_path);
            bbAssert(flag == bbSuccess, "bbTextureHeap_loadImage failed\n");

            bb_texture->texture_heap_handle = heap_handle;
        }
    }

    bbAssert(bb_texture->reference_count < UINT32_MAX,
         "Texture reference count overflow\n");
    bb_texture->reference_count++;

    if (ref!=NULL) {
        bbTexture_ref texture_ref;
        texture_ref.owner = textures;
        texture_ref.texture = bb_texture;
        *ref = texture_ref;
    }


    return bbSuccess;
}


bbFlag bbTexture_acquireRef( bbTexture_ref* ref)
{


    bbTexture* bb_texture = ref->texture;
    bbTextures* textures = ref->owner;

    bbFlag flag;

    if (bb_texture->reference_count == 0) {

        if (bb_texture->cleanup_list.list_id == textures->cleanup_list.list.list_id) {

            bbSegmentedList_remove(&textures->cleanup_list,bb_texture);


        } else {
            char* filename;
            flag = bbDictionary_duplicateKey(
                textures->filename_dict,
                bb_texture->filename_dict_handle,
                &filename);

            bbAssert(flag != bbFull,"file name truncated by bbDictionary_getKeyN\n");

            char file_path[1024];
            int length = snprintf(file_path,1024,"%s/%s", textures->directory,filename);

            free(filename);
            bbAssert(length >= 0, "snprintf failed\n");

            bbAssert((size_t)length < sizeof(file_path),
                     "File path truncated\n");

            bbHandle heap_handle;
            flag = bbTextureHeap_loadImage(
                textures->texture_heap,
                &heap_handle,
                file_path);
            bbAssert(flag == bbSuccess, "bbTextureHeap_loadImage failed\n");

            bb_texture->texture_heap_handle = heap_handle;
        }
    }

    bbAssert(bb_texture->reference_count < UINT32_MAX,
         "Texture reference count overflow\n");
    bb_texture->reference_count++;


    return bbSuccess;
}


bbFlag bbTexture_release(bbTexture_ref *ref) {
    bbTextures* textures = ref->owner;
    bbTexture* texture = ref->texture;

    bbAssert(texture->reference_count > 0,
    "Texture reference count underflow\n");

    texture->reference_count--;
    if (texture->reference_count == 0) {
        bbSegmentedList_pushR(&textures->cleanup_list,texture);
    }

    *ref = (bbTexture_ref){0};

    return bbSuccess;
}

bbFlag bbTextures_cleanup(bbTextures* textures) {

    bbTexture* texture;
    bbFlag flag = bbSegmentedList_popL(&textures->cleanup_list,(void**)&texture);
    while (flag == bbSuccess) {

        bbAssert(texture->reference_count == 0,
            "Removing texture with non zero reference count\n");

        bbFlag flag2 = bbTextureHeap_freeTexture(
            textures->texture_heap,
            texture->texture_heap_handle);
        bbAssert(flag2 == bbSuccess, "bbTextureHeap_freeTexture failed\n");

        texture->texture_heap_handle = (bbHandle){0};

        flag = bbSegmentedList_popL(&textures->cleanup_list,(void**)&texture);
    }

    if (flag == bbEmpty) return bbSuccess;
    return flag;
}

bbFlag bbTexture_getRef(bbTextures *textures, bbTexture_ref* texture, const char* key) {


    bbTexture* bb_texture;


    bbFlag flag =  bbTexture_lookup(&textures,key,&bb_texture);

    if (flag != bbSuccess) {return flag;}

    texture->texture = bb_texture;
    texture->owner = textures;


    return bbSuccess;

}


bbFlag bbTexture_getRect(bbTexture_ref *ref, bbTextureRect *rect) {
    bbTexture* texture = ref->texture;
    bbTextures* textures = ref->owner;

    bbAssert(texture->reference_count > 0,
        "Texture is not resident");
    bbTextureHeap* heap = textures->texture_heap;

    bbTextureRect texture_rect;

    bbFlag flag = bbTextureHeap_getTextureRect(
        heap,
        texture->texture_heap_handle,
        &texture_rect);

    bbAssert(flag == bbSuccess, "bbTextureHeap_getTextureRect failed\n");

    *rect = texture_rect;

    return bbSuccess;
}
