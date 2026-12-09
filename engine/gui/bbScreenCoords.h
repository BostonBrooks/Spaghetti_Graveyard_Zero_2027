

#ifndef BB_SCREEN_COORDS_H
#define BB_SCREEN_COORDS_H

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbIntTypes.h"

#define BB_SCREEN_POINTS_PER_PIXEL 8

typedef struct {
    I32 x;
    I32 y;
} bbScreenPoints;

typedef struct {
    bbScreenPoints position;
    bbScreenPoints size;
} bbScreenPointsRect;

typedef struct {
    float x;
    float y;
} bbNormalisedCoords;


typedef struct {
    bbNormalisedCoords position;
    bbNormalisedCoords size;
} bbNormalisedRect;

/// Maps screen points onto the interval [0,1]
/// off screen points will map to outside of this range
bbNormalisedCoords bbScreenPoints_getNormalised
    (bbScreenPoints position, U32 target_width, U32 target_height);


/// Maps screen points rectangle onto the interval [0,1]
/// off screen points will map to outside of this range
bbNormalisedRect bbScreenPointsRect_getNormalised
    (bbScreenPointsRect rect, U32 target_width, U32 target_height);

sfVector2f bbScreenPoints_getV2F(bbScreenPoints SP);





#endif