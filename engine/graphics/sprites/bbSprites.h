#include "engine/graphics/textures/bbTextures.h"

typedef enum {
    widget,
} bbSprite_type;

typedef struct {
    I32 left;
    I32 top;
    I32 width;
    I32 height;
} sprite_dimensions;

typedef struct bbSprite {
    bbSprite_type type;
    sfSprite* sprite;
    bbTextures* textures;
    bbHandle textures_handle;
    sprite_dimensions d;
} bbSprite;

typedef struct bbSprites {
    struct bbSprites* parent;
    bbTextures* textures;
    bbSegmentedPool* pool;
    bbDictionary* dict;
} bbSprites;

