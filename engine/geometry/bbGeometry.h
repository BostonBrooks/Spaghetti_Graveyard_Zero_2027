#ifndef BB_GEOMETRY_H
#define BB_GEOMETRY_H

#define POINTS_PER_PIXEL      8
#define PIXELS_PER_TILE       16
#define POINTS_PER_TILE       (POINTS_PER_PIXEL*PIXELS_PER_TILE)
#define TILES_PER_SQUARE      32
#define PIXELS_PER_SQUARE     (PIXELS_PER_TILE * TILES_PER_SQUARE)
#define POINTS_PER_SQUARE     (POINTS_PER_PIXEL * PIXELS_PER_TILE * TILES_PER_SQUARE)


#include "engine/common/bbIntTypes.h"

typedef struct bbSquareCoords {
    I16 i;
    I16 j;
} bbSquareCoords;

typedef struct bbSubSquareCoords {
    I16 i;
    I16 j;
    I16 k;
} bbSubSquareCoords;

typedef struct {
    bbSquareCoords square;
    bbSubSquareCoords sub_square;
} bbMapCoords;

#endif