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

    //this is a temporary placeholder
    bbHandle test_surface;

    bbSquareCoords dimensions;
    bbHeightMap height_map;
    bbHandle height_texture;
} bbGroundSurfaces;


static inline bbFlag bbGroundSurface_lookup(
    bbGroundSurfaces* surfaces,
    bbHandle handle,
    bbGroundSurface** surface) {
    return bbSegmentedPool_lookup(surfaces->pool,handle,(void**)surface);
}

bbFlag bbGroundSurfaces_init(
    bbGraphics_app* graphics_app,
    bbGroundSurfaces* surfaces,
    bbSquareCoords dimensions,
    const char* height_map_file);

bbFlag bbGroundSurfaces_draw(
    bbGroundSurfaces* surfaces,
    bbMapCoords camera,
    float scale,
    bbHandle colour_buffer,
    bbHandle depth_buffer);

bbFlag bbGroundSurfaces_free(
    bbGroundSurfaces* surfaces);

bbFlag bbGroundSurface_init(
    bbGroundSurfaces* surfaces,
    bbGroundSurface** surface,
    bbHandle* handle,
    bbSquareCoords square_coords);

bbFlag bbGroundSurface_update(
    bbGroundSurfaces* surfaces,
    bbGroundSurface* surface);

bbFlag bbGroundSurface_draw(
    bbGroundSurfaces* surfaces,
    bbGroundSurface* surface,
    bbSquareCoords delta_square,
    bbHandle colour_buffer,
    bbHandle depth_buffer);

bbFlag bbGroundSurface_free(
    bbGroundSurfaces* surfaces,
    bbHandle handle);


#endif //BB_GROUNDSURFACE_H