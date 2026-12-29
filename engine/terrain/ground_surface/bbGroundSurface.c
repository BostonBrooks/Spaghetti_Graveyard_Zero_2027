#include "engine/terrain/ground_surface/bbGroundSurface.h"

#include <stdalign.h>


bbFlag bbGroundSurfaces_init(bbGraphics_app* graphics_app,
                      bbGroundSurfaces* surfaces,
                      bbSquareCoords dimensions,
                      const char* height_map_file) {

    surfaces->graphics_app = graphics_app;
    surfaces->dimensions = dimensions;

    bbTry(bbSegmentedPool_new(&surfaces->pool,
        sizeof(bbGroundSurface),
        alignof(bbGroundSurface),
        256,
        599,
        NULL,
        NULL));

    bbTry(bbHeightMap_init(
        &surfaces->height_map,
        dimensions.i,
        dimensions.j,
        height_map_file));

    bbTry(bbPixelBuffer_newFromFile(
        &graphics_app->pixel_buffers,
        height_map_file,
    "ANON",
        NULL,
        &surfaces->height_texture));

    return bbSuccess;
}



bbFlag bbGroundSurface_init(
    bbGroundSurfaces* surfaces,
    bbGroundSurface** surface,
    bbSquareCoords square_coords) {

    bbGroundSurface* new_surface;


    bbTry(bbSegmentedPool_alloc(
        surfaces->pool,
        NULL, (void**)&new_surface));

    new_surface->coords = square_coords;

    bbTry(bbVertexArray_newFromHeightMap(
        surfaces->graphics_app,
        &surfaces->height_map,
        square_coords,
        NULL,
        &new_surface->vertices));

    bbTry(bbPixelBuffer_newFromFile(
        &surfaces->graphics_app->pixel_buffers,
        "graphics/Grass.png",
        "ANON",
        NULL,
        &new_surface->grass));

    bbTry(bbPixelBuffer_new(
        &surfaces->graphics_app->pixel_buffers,
        NULL,&new_surface->hillshading,512,512,GL_R32F,"ANON" ));

    bbTry(bbPixelBuffer_new(
    &surfaces->graphics_app->pixel_buffers,
    NULL,&new_surface->shaded_grass,512,512,GL_RGBA8,"ANON" ));

    *surface = new_surface;
    return bbSuccess;
}