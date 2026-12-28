#include "engine/geometry/bbHeightMap.h"
#include <stdlib.h>
#include "engine/geometry/bbGeometry.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbFlag.h"

#define STBI_ONLY_PNG
#define STB_IMAGE_IMPLEMENTATION
#include "engine/dependencies/stb_image.h"

bbFlag bbHeightMap_init(
    bbHeightMap* heightMap, U32 squares_i, U32 squares_j, const char* file_name) {


    U32 height_map_padding = HEIGHT_MAP_PADDING;
    U32 height_map_i = squares_i * TILES_PER_SQUARE + 2*HEIGHT_MAP_PADDING +1;
    U32 height_map_j = squares_j * TILES_PER_SQUARE + 2*HEIGHT_MAP_PADDING +1;

    U16* elevations = calloc(height_map_i*height_map_j, sizeof(U16));
    bbAssert(elevations != NULL);

    int width, height, channels;

    stbi_us* samples = stbi_load_16(
        file_name,
        &width,
        &height,
        &channels,
        STBI_grey);

    if (samples == NULL) {
        bbDebug("Image loading failed: %s\n", stbi_failure_reason());
    }

    for (I32 i = 0; i < height_map_i; i++)
    {
        for (I32 j = 0; j < height_map_j; j++)
        {
            if (i >= height || j >= width)
            {
                elevations[i*height_map_j + j] = 0;
            } else
            {

                elevations[i*height_map_j + j]
                = samples[ i * width + j] / 16;
            }
        }
    }

    stbi_image_free(samples);
    heightMap->elevations = elevations;
    heightMap->squares_i = squares_i;
    heightMap->squares_j = squares_j;

    return bbSuccess;
}


I32 bbHeightMap_getTileElevation(
    const bbHeightMap* height_map,
    bbTileCoords tile) {
    I32 i = tile.i + HEIGHT_MAP_PADDING;
    I32 j = tile.j + HEIGHT_MAP_PADDING;


    U32 height_map_i = height_map->squares_i * TILES_PER_SQUARE + 2*HEIGHT_MAP_PADDING +1;
    U32 height_map_j = height_map->squares_j * TILES_PER_SQUARE + 2*HEIGHT_MAP_PADDING +1;

    if (i < 0 || i >= height_map_i) return 0;
    if (j < 0 || j >= height_map_j) return 0;

    return height_map->elevations[i * height_map_j + j];
}


I32 bbHeightMap_getElevation(const bbHeightMap* height_map, bbMapCoords coords) {
    bbTileCoords tile = bbMapCoords_getTileCoords(coords);

    I32 residual_i = coords.sub_square.i % POINTS_PER_TILE;
    I32 residual_j = coords.sub_square.j % POINTS_PER_TILE;

    if (residual_i == 0 && residual_j == 0) {
        return bbHeightMap_getTileElevation(height_map, tile);
    }

    I32 left_elevation, middle_elevation, right_elevation, elevation;

    bbTileCoords tile_coords;
    tile_coords.i = tile.i;
    tile_coords.j = tile.j;
    left_elevation =  bbHeightMap_getTileElevation(height_map, tile_coords);

    tile_coords.i = tile.i+1;
    tile_coords.j = tile.j+1;
    right_elevation =  bbHeightMap_getTileElevation(height_map, tile_coords);


    if (residual_i <= residual_j){  //Upper triangle of tile


        tile_coords.i = tile.i;
        tile_coords.j = tile.j+1;
        middle_elevation = bbHeightMap_getTileElevation(height_map, tile_coords);

        I64 numerator =
            (I64)(right_elevation - middle_elevation) * residual_i
            + (I64)(middle_elevation - left_elevation) * residual_j;

        return left_elevation + bbArith64_div(numerator, POINTS_PER_TILE);

    } else { //Lower triangle of tile

        tile_coords.i = tile.i+1;
        tile_coords.j = tile.j;
        middle_elevation = bbHeightMap_getTileElevation(height_map, tile_coords);

        I64 numerator =
            (I64)(middle_elevation - left_elevation) * residual_i
            + (I64)(right_elevation - middle_elevation) * residual_j;

        return left_elevation + bbArith64_div(numerator, POINTS_PER_TILE);
    }
}

void bbHeightMap_getTileVertices(
    const bbHeightMap* height_map,
    bbTileCoords tile,
    bbTileVertices vertices) {

    bbSubSquareCoords vertex_top, vertex_bottom, vertex_left, vertex_right;
    bbTileCoords tile_top, tile_bottom, tile_left, tile_right;

    I16 sub_square_i = bbArith_mod(tile.i, TILES_PER_SQUARE) * POINTS_PER_TILE;
    I16 sub_square_j = bbArith_mod(tile.j, TILES_PER_SQUARE) * POINTS_PER_TILE;


    tile_top = tile;
    tile_top.j += 1;
    vertex_top.i =sub_square_i;
    vertex_top.j =sub_square_j + POINTS_PER_TILE;

    vertex_top.k =
        bbHeightMap_getTileElevation(height_map, tile_top);

    tile_bottom = tile;
    tile_bottom.i += 1;
    vertex_bottom.i = sub_square_i + POINTS_PER_TILE;
    vertex_bottom.j = sub_square_j;

    vertex_bottom.k =
        bbHeightMap_getTileElevation(height_map, tile_bottom);

    tile_left = tile;
    vertex_left.i = sub_square_i;
    vertex_left.j = sub_square_j;
    vertex_left.k =
        bbHeightMap_getTileElevation(height_map, tile_left);

    tile_right = tile;
    tile_right.i += 1;
    tile_right.j += 1;
    vertex_right.i = sub_square_i + POINTS_PER_TILE;
    vertex_right.j = sub_square_j + POINTS_PER_TILE;
    vertex_right.k =
        bbHeightMap_getTileElevation(height_map, tile_right);

    vertices[0] = vertex_top;
    vertices[1] = vertex_right;
    vertices[2] = vertex_left;
    vertices[3] = vertex_left;
    vertices[4] = vertex_right;
    vertices[5] = vertex_bottom;


}