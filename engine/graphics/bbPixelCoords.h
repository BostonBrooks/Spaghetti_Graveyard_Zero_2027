#ifndef BB_PIXEL_COORDS_H
#define BB_PIXEL_COORDS_H
#include "engine/common/bbIntTypes.h"

typedef struct {
    U32 x;
    U32 y;
} bbPixelCoords;

typedef struct {
    bbPixelCoords position;
    bbPixelCoords size;
} bbPixelRect;

#endif //BB_PIXEL_COORDS_H