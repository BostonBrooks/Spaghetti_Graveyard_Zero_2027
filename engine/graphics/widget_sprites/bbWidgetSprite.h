// Not thread-safe.
// See engine/graphics/README.md for thread ownership rules.

#ifndef BB_WIDGET_SPRITE_H
#define BB_WIDGET_SPRITE_H

#include "engine/graphics/textures/bbTextures.h"
#include "engine/graphics/bbPixelCoords.h"

// Root database owns the pool.
// Child databases share their parent's pool.
// Each database owns its dictionary and the sprite
// elements registered within it.



typedef struct {
    bbTexture_ref texture_ref;

    //texture pixels
    bbPixelRect draw_by;

    //this rect is fitted to the widget's dimensions
    bbPixelRect scale_by;

    bbHandle sprite_name_dict_handle;
} bbWidgetSprite;


typedef struct bbWidgetSprites{
    struct bbWidgetSprites* parent;
    bbTextures* textures;
    bbSegmentedPool* pool;
    bbDictionary* sprite_name_dict;
} bbWidgetSprites;

typedef struct bbWidgetSpriteDatabases
{

    //Each bbWidgetSprites is a lookup table containing sprite definitions
    //A null pointer is unused and may be overwritten
    bbWidgetSprites** tables;
    //keep track of the number of bbWidgetSprites pointers are allocated
    U32 capacity;
    //each lookup table has a name
    bbDictionary* names;

} bbWidgetSpriteDatabases;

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

    bbPixelRect draw_by,
    bbPixelRect scale_by);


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