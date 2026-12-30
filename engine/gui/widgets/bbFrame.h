
#ifndef BB_FRAME_H
#define BB_FRAME_H

#include "engine/common/bbHandle.h"
#include "engine/common/bbIntTypes.h"
#include "engine/graphics/widget_sprites/bbWidgetSprite.h"
#include "engine/common/bbDynamicArray.h"
#include "engine/graphics/world_sprites/bbWorldSprite.h"

typedef struct bbFrame {
    U32 draw_function;
    bbHandle asset_handle;
    bbWidgetSprite_ref widget_sprite;
    bbWorldSprite_ref world_sprite;
    bbHandle pixel_buffer;
} bbFrame;


typedef bbDynamicArray(bbFrame) bbFrames;

#endif // BB_FRAME_H