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
    bbHandle* handle,
    bbSquareCoords square_coords){

    bbGroundSurface* new_surface;
    bbHandle new_handle;

    bbTry(bbSegmentedPool_alloc(
        surfaces->pool,
        &new_handle, (void**)&new_surface));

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

    bbHack("surfaces->test_surface is a hack");
    surfaces->test_surface = new_handle;
    if (surface != NULL) *surface = new_surface;
    if (handle != NULL) *handle = new_handle;
    return bbSuccess;
}


bbFlag bbGroundSurface_lookup(
    bbGroundSurfaces* surfaces,
    bbHandle handle,
    bbGroundSurface** surface) {
    return bbSegmentedPool_lookup(surfaces->pool,handle,(void**surface);
}

bbFlag bbGroundSurface_update(
    bbGroundSurfaces* surfaces,
    bbGroundSurface* surface) {


    bbVertexArray vertices;
    bbPixelBuffer grass;
    bbPixelBuffer hillshading;
    bbPixelBuffer shaded_grass;
}