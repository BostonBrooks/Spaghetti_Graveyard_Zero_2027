#ifndef BB_GRAPHICS_EVENT
#define BB_GRAPHICS_EVENT

#include "engine/common/bbFlag.h"
#include "engine/dependencies/CSFML.h"
#include "engine/common/bbIntTypes.h"
#include "engine/graphics/bbGraphics_app.h"

typedef struct
{
    U32 window_index;
    sfEvent event;
} bbGraphicsEvent;

bbFlag bbGraphics_pollEvent(bbGraphics_app* graphics_app, bbGraphicsEvent* event);

#endif //BB_GRAPHICS_EVENT