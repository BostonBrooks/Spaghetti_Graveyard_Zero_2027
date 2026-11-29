#include "engine/gui/bbScreenCoords.h"

sfVector2f bbScreenPoints_getV2F(bbScreenPoints SP) {
    sfVector2f v2f;
    v2f.x = (float) SP.x / (float) SCREEN_POINTS_PER_PIXEL;
    v2f.y = (float) SP.y / (float) SCREEN_POINTS_PER_PIXEL;

    return v2f;
}