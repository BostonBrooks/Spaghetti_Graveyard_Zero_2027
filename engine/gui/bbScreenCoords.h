

#ifndef BB_SCREEN_COORDS_H
#define BB_SCREEN_COORDS_H

#include "engine/dependencies/CSFML.h"
#include "engine/common/bbIntTypes.h"

#define SCREEN_POINTS_PER_PIXEL 8

typedef struct {
    I32 x;
    I32 y;
} bbScreenPoints;

typedef struct {
    bbScreenPoints position;
    bbScreenPoints size;
} bbScreenPointsRect;

sfVector2f bbScreenPoints_getV2F(bbScreenPoints SP);


#endif