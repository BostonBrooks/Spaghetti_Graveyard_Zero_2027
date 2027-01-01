#ifndef BB_HEIGHT_MAP_H
#define BB_HEIGHT_MAP_H

#define HEIGHT_MAP_PADDING    16
#include "bbGeometry.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"


typedef struct {
    U32 squares_i;
    U32 squares_j;
    U16* elevations;
} bbHeightMap;


extern bbHeightMap* global_bbHeightMap;

typedef bbSubSquareCoords bbTileVertices[6];

bbFlag bbHeightMap_init(
    bbHeightMap* heightMap, U32 squares_i, U32 squares_j, const char* file_name);


I32 bbHeightMap_getTileElevation(
    const bbHeightMap* height_map,
    bbTileCoords tile);


I32 bbHeightMap_getElevation(const bbHeightMap* height_map, bbMapCoords coords);

void bbHeightMap_getTileVertices(
    const bbHeightMap* height_map,
    bbTileCoords tile,
    bbTileVertices vertices);

#endif //BB_HEIGHT_MAP_H