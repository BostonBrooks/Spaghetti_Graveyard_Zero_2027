#ifndef BB_GEOMETRY_H
#define BB_GEOMETRY_H

#define POINTS_PER_PIXEL      8
#define PIXELS_PER_TILE       8 // was 16
#define POINTS_PER_TILE       (POINTS_PER_PIXEL*PIXELS_PER_TILE)
#define TILES_PER_SQUARE      64 // was 32
#define PIXELS_PER_SQUARE     (PIXELS_PER_TILE * TILES_PER_SQUARE)
#define POINTS_PER_SQUARE     (POINTS_PER_PIXEL * PIXELS_PER_TILE * TILES_PER_SQUARE)

#include "engine/common/bbArithmetic.h"
#include "engine/common/bbIntTypes.h"

typedef struct bbSquareCoords {
    I16 i;
    I16 j;
} bbSquareCoords;

typedef struct bbSubSquareCoords {
    I16 i;
    I16 j;
    I32 k;
} bbSubSquareCoords;

typedef struct {
    bbSquareCoords square;
    bbSubSquareCoords sub_square;
} bbMapCoords;

typedef struct {
    I32 i;
    I32 j;
} bbTileCoords;

static bbTileCoords bbMapCoords_getTileCoords(bbMapCoords coords) {

    bbTileCoords tile;

    tile.i = TILES_PER_SQUARE * coords.square.i
    + bbArith_div(coords.sub_square.i, POINTS_PER_TILE);

    tile.j = TILES_PER_SQUARE * coords.square.j
    + bbArith_div(coords.sub_square.j, POINTS_PER_TILE);

    return tile;
}

static bbMapCoords bbMapCoords_add(bbMapCoords a, bbMapCoords b) {

    bbMapCoords c;

    c.square.i = a.square.i + b.square.i;
    c.square.j = a.square.j + b.square.j;

    I32 new_i = (I32)a.sub_square.i + (I32)b.sub_square.i;
    I32 new_j = (I32)a.sub_square.j + (I32)b.sub_square.j;

    //divsion and modulus
    c.square.i += bbArith_div(new_i, POINTS_PER_SQUARE);
    c.square.j += bbArith_div(new_j, POINTS_PER_SQUARE);

    c.sub_square.i = bbArith_mod(new_i, POINTS_PER_SQUARE);
    c.sub_square.j = bbArith_mod(new_j, POINTS_PER_SQUARE);

    c.sub_square.k = a.sub_square.k + b.sub_square.k;


    return c;
}

#endif