#include "engine/graphics/sprites/bbWidgetSprite.h"

#include <stdalign.h>

#include "engine/common/bbTerminal.h"


///Initialise pool and dictionary
bbFlag bbWidgetSprites_init(
    bbWidgetSprites* sprites,
    bbWidgetSprites* parent,
    bbTextures* textures) {
    bbFlag flag;
    if (parent == NULL) {
        bbSegmentedPool* pool;
        flag = bbSegmentedPool_new(&pool,sizeof(bbWidgetSprite),alignof(bbWidgetSprite),1024,457,NULL,NULL);
        bbAssert(flag == bbSuccess, "bbSegmentedPool_new failed\n");
        sprites->pool = pool;
    } else {
        sprites->pool = parent->pool;
    }
    sprites->parent = parent;
    sprites->textures = textures;
    flag = bbDictionary_new(&sprites->sprite_name_dict,1024,4);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");

    return bbSuccess;
}

///Resolve a borrowed texture reference and store sprite metadata
bbFlag bbWidgetSprite_register(
    bbWidgetSprites* sprites,
    const char* sprite_name,
    const char* texture_name,

    U32 scale_left,U32 scale_top,U32 scale_height,U32 scale_width,
    U32 draw_left,U32 draw_top,U32 draw_height,U32 draw_width) {

    bbAssert(scale_width > 0 && scale_height > 0 &&
        draw_width > 0 && draw_height > 0,
        "invalid sprite dimensions\n");

    bbHandle dict_handle, existing_sprite_handle;

    bbFlag flag = bbDictionary_lookup(
        sprites->sprite_name_dict,
        sprite_name,
        &existing_sprite_handle,
        &dict_handle);

    bbAssert(flag == bbEmpty,
        "Sprite name collision or dictionary lookup failed\n");

    bbTexture_ref texture_ref;
    flag = bbTexture_getRef(sprites->textures,&texture_ref,texture_name);
    bbAssert(flag == bbSuccess,
        "texture not found: %s\n",texture_name);


    bbWidgetSprite* sprite;
    bbHandle sprite_handle;
    flag = bbSegmentedPool_alloc(sprites->pool,&sprite_handle,(void**)&sprite);
    bbAssert(flag == bbSuccess,"bbSegmentedPool_alloc failed\n");

    bbHandle sprite_name_dict_handle;
    flag = bbDictionary_add(sprites->sprite_name_dict,
        sprite_name,sprite_handle,&sprite_name_dict_handle);
    bbAssert(flag == bbSuccess,"bbDictionary_add failed\n");

    sprite->texture_ref = texture_ref;
    sprite->scale_left = scale_left;
    sprite->scale_top = scale_top;
    sprite->scale_height = scale_height;
    sprite->scale_width = scale_width;

    sprite->draw_left = draw_left;
    sprite->draw_top = draw_top;
    sprite->draw_height = draw_height;
    sprite->draw_width = draw_width;
    sprite->sprite_name_dict_handle = sprite_name_dict_handle;

    return bbSuccess;
}


///Resolve GPU atlas coordinates and apply sprite coordinates
bbFlag bbWidgetSprite_getRect(
    bbWidgetSprite_ref* ref,
    bbTextureRect* rect) {

    bbWidgetSprite* sprite = ref->sprite;

    bbTextureRect texture_rect;
    bbFlag flag = bbTexture_getRect(&sprite->texture_ref, &texture_rect);
    bbAssert(flag == bbSuccess,
        "bbTexture_getRect failed, implement workaround\n");

    U32 width = texture_rect.texture_right
          - texture_rect.texture_left;

    U32 height = texture_rect.texture_bottom
               - texture_rect.texture_top;

    bbAssert(sprite->draw_left <= width &&
             sprite->draw_width <= width - sprite->draw_left &&
             sprite->draw_top <= height &&
             sprite->draw_height <= height - sprite->draw_top,
             "Sprite exceeds texture bounds\n");

    texture_rect.texture_top += sprite->draw_top;
    texture_rect.texture_left += sprite->draw_left;
    texture_rect.texture_bottom = texture_rect.texture_top + sprite->draw_height;
    texture_rect.texture_right = texture_rect.texture_left + sprite->draw_width;

    *rect = texture_rect;
    return bbSuccess;

}

static bbFlag bbWidgetSprite_lookup(
    bbWidgetSprites** sprites,
    const char* sprite_name,
    bbWidgetSprite** sprite) {
    bbWidgetSprites* current = *sprites;
    while (current != NULL) {
        bbHandle sprite_handle;
        bbFlag flag = bbDictionary_lookup(
            current->sprite_name_dict,
            sprite_name,&sprite_handle,NULL);
        if (flag == bbSuccess) {
            flag = bbSegmentedPool_lookup(
                current->pool,
                sprite_handle,
                (void**)sprite);
            bbAssert(flag == bbSuccess,
                "Sprite found in dict but not in pool\n");
            *sprites = current;
            return bbSuccess;
        }
        bbAssert(flag == bbEmpty,
            "Dictionary lookup failed\n");
        current = current->parent;
    }
    return bbEmpty;
}

///Search the local dictionary, then recursively search parents
bbFlag bbWidgetSprite_getRef(
    bbWidgetSprites* sprites,
    bbWidgetSprite_ref* ref,
    const char* sprite_name) {

    bbWidgetSprite_ref sprite_ref;
    sprite_ref.owner = sprites;

    bbFlag flag = bbWidgetSprite_lookup(&sprite_ref.owner, sprite_name, &sprite_ref.sprite);

    if (flag != bbSuccess) {return flag;}

    *ref = sprite_ref;
    return bbSuccess;
}