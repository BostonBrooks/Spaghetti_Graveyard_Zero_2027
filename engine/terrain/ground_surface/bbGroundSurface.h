#ifndef BB_GROUNDSURFACE_H
#define BB_GROUNDSURFACE_H

#include "engine/common/bbHandle.h"
#include "engine/geometry/bbGeometry.h"
#include "engine/geometry/bbHeightMap.h"
#include "engine/graphics/bbGraphics_app.h"

typedef struct bbGroundSurface {
    bbSquareCoords coords;
    bbHandle vertices;
    bbHandle grass;
    bbHandle hillshading;
    bbHandle shaded_grass;
} bbGroundSurface;

typedef struct bbGroundSurfaces {
    bbGraphics_app* graphics_app;
    bbSegmentedPool* pool;
    // Ground surface array
    bbSquareCoords dimensions;
    bbHeightMap height_map;
    bbHandle height_texture;
} bbGroundSurfaces;

bbFlag bbGroundSurfaces_init(
    bbGraphics_app* graphics_app,
    bbGroundSurfaces* surfaces,
    bbSquareCoords dimensions,
    const char* height_map_file);

bbFlag bbGroundSurface_init(
    bbGroundSurfaces* surfaces,
    bbGroundSurface** surface,
    bbSquareCoords square_coords);

#endif //BB_GROUNDSURFACE_H