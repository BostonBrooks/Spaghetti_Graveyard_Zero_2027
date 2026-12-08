
#include "engine/graphics/textures/bbTextures.h"




typedef struct {
    bbTexture_ref texture_ref;
    U32 left;
    U32 top;
    U32 height;
    U32 width;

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

bbFlag bbWidgetSprites_init(bbWidgetSprites* sprites, bbTextures* textures);

bbFlag bbWidgetSprite_register(...);

bbFlag bbWidgetSprite_getRef(...);

bbFlag bbWidgetSprite_getRect(...);

bbFlag bbWidgetSprites_destroy(...);