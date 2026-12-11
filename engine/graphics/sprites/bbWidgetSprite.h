// Not thread-safe.
// See engine/graphics/README.md for thread ownership rules.

#ifndef BB_WIDGET_SPRITE_H
#define BB_WIDGET_SPRITE_H

#include "engine/graphics/textures/bbTextures.h"

// Root database owns the pool.
// Child databases share their parent's pool.
// Each database owns its dictionary and the sprite
// elements registered within it.



typedef struct {
    bbTexture_ref texture_ref;
    U32 scale_left;
    U32 scale_top;
    U32 scale_height;
    U32 scale_width;

    U32 draw_left;
    U32 draw_top;
    U32 draw_height;
    U32 draw_width;

    bbHandle sprite_name_dict_handle;
} bbWidgetSprite;


typedef struct bbWidgetSprites{
    struct bbWidgetSprites* parent;
    bbTextures* textures;
    bbSegmentedPool* pool;
    bbDictionary* sprite_name_dict;
} bbWidgetSprites;

typedef struct {
    bbWidgetSprites* owner;
    bbWidgetSprite* sprite;
} bbWidgetSprite_ref;

///Initialise pool and dictionary
bbFlag bbWidgetSprites_init(
    bbWidgetSprites* sprites,
    bbWidgetSprites* parent,
    bbTextures* textures);

///Resolve a borrowed texture reference and store sprite metadata
bbFlag bbWidgetSprite_register(
    bbWidgetSprites* sprites,
    const char* sprite_name,
    const char* texture_name,

    U32 scale_left,U32 scale_top,U32 scale_height,U32 scale_width,
    U32 draw_left,U32 draw_top,U32 draw_height,U32 draw_width);

///Search the local dictionary, then recursively search parents
bbFlag bbWidgetSprite_getRef(
    bbWidgetSprites* sprites,
    bbWidgetSprite_ref* ref,
    const char* sprite_name);

///Resolve GPU atlas coordinates and apply sprite coordinates
bbFlag bbWidgetSprite_getRect(
    bbWidgetSprite_ref* ref,
    bbTextureRect* rect);

///Destroy local sprite metadata, pool and dictionary
bbFlag bbWidgetSprites_destroy(bbWidgetSprites* sprites);

#endif //BB_WIDGET_SPRITE_H