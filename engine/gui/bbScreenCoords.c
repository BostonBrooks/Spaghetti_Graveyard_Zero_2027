#include "engine/gui/bbScreenCoords.h"

#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"

sfVector2f bbScreenPoints_getV2F(bbScreenPoints SP) {
    sfVector2f v2f;
    v2f.x = (float) SP.x / (float) BB_SCREEN_POINTS_PER_PIXEL;
    v2f.y = (float) SP.y / (float) BB_SCREEN_POINTS_PER_PIXEL;

    return v2f;
}



bbNormalisedCoords bbScreenPoints_getNormalised
    (bbScreenPoints position, U32 target_width, U32 target_height) {
    bbAssert(target_width > 0 && target_height > 0,
        "target width must be greater than 0\n");
    bbNormalisedCoords result;

    result.x = (float)position.x / (float)target_width / (float)BB_SCREEN_POINTS_PER_PIXEL;
    result.y = (float)position.y / (float)target_height / (float)BB_SCREEN_POINTS_PER_PIXEL;

    // bbDebug("Target: %u x %u\n", target_width, target_height);
    // bbDebug("Points per pixel: %d\n", BB_SCREEN_POINTS_PER_PIXEL);
    // bbDebug("Normalised: %f %f\n", result.x, result.y);

    return result;
}
bbNormalisedRect bbScreenPointsRect_getNormalised
(bbScreenPointsRect rect, U32 target_width, U32 target_height) {
    bbAssert(target_width > 0 && target_height > 0,
        "target width must be greater than 0\n");

    return (bbNormalisedRect){
        .position = bbScreenPoints_getNormalised(rect.position,target_width,target_height),
        .size = bbScreenPoints_getNormalised(rect.size,target_width,target_height)
    };
}