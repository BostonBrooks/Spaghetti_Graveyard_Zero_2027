#ifndef BB_WORLD_SPRITES_H
#define BB_WORLD_SPRITES_H
#include "engine/common/bbHandle.h"
#include "engine/graphics/bbPixelCoords.h"


#include "engine/graphics/textures/bbTextures.h"


typedef struct
{
    bbTexture_ref texture_ref;

    //texture pixels
    bbPixelRect draw_by;

    //projected world units relative to the sprites origin
    bbPixelRect scale_by;

    bbHandle sprite_name_dict_handle;
} bbWorldSprite;

typedef struct bbWorldSprite{
    struct bbWorldSprite* parent;
    bbTextures* textures;
    bbSegmentedPool* pool;
    bbDictionary* sprite_name_dict;
} bbWorldSprites;

typedef struct bbWorldSpriteDatabases
{

    //Each bbWorldSprites is a lookup table containing sprite definitions
    //A null pointer is unused and may be overwritten
    bbWorldSprites** tables;
    //keep track of the number of bbWidgetSprites pointers are allocated
    U32 capacity;
    //each lookup table has a name
    bbDictionary* names;

} bbWorldSpriteDatabases;


typedef struct {
    bbWorldSprites* owner;
    bbWorldSprite* sprite;
} bbWorldSprite_ref;

///Initialise pool and dictionary
bbFlag bbWorldSprites_init(
    bbWorldSprites* sprites,
    bbWorldSprites* parent,
    bbTextures* textures);

///Resolve a borrowed texture reference and store sprite metadata
bbFlag bbWorldSprite_register(
    bbWorldSprites* sprites,
    const char* sprite_name,
    const char* texture_name,

    bbPixelRect draw_by,
    bbPixelRect scale_by);


///Search the local dictionary, then recursively search parents
bbFlag bbWorldSprite_getRef(
    bbWorldSprites* sprites,
    bbWorldSprite_ref* ref,
    const char* sprite_name);

///Resolve GPU atlas coordinates and apply sprite coordinates
bbFlag bbWorldSprite_getRect(
    bbWorldSprite_ref* ref,
    bbTextureRect* rect);

///Destroy local sprite metadata, pool and dictionary
bbFlag bbWorldSprites_destroy(bbWorldSprites* sprites);



#endif //BB_WORLD_SPRITES_H