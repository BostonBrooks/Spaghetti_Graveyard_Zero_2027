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

    bbGraphics_app* graphics = surfaces->graphics_app;
    bbPixelBuffers* buffers = &graphics->pixel_buffers;

    bbGroundSurface* new_surface;
    bbHandle new_handle;

    bbTry(bbSegmentedPool_alloc(
        surfaces->pool,
        &new_handle, (void**)&new_surface));

    new_surface->coords = square_coords;

    bbTry(bbVertexArray_newFromHeightMap(
        graphics,
        &surfaces->height_map,
        square_coords,
        NULL,
        &new_surface->vertices));

    bbTry(bbPixelBuffer_newFromFile(
        buffers,
        "graphics/Grass.png",
        "ANON",
        NULL,
        &new_surface->grass));

    bbTry(bbPixelBuffer_new(
        buffers,
        NULL,&new_surface->hillshading,512,512,GL_R32F,"ANON" ));

    bbTry(bbPixelBuffer_new(
        buffers,
    NULL,&new_surface->shaded_grass,512,512,GL_RGBA8,"ANON" ));

    bbHack("surfaces->test_surface is a hack");
    surfaces->test_surface = new_handle;

    if (surface != NULL) *surface = new_surface;
    if (handle != NULL) *handle = new_handle;
    return bbSuccess;
}



bbFlag bbGroundSurface_update(
    bbGroundSurfaces* surfaces,
    bbGroundSurface* surface) {


    bbPixelBuffer* grass;
    bbTry(bbPixelBuffer_lookup(
        &surfaces->graphics_app->pixel_buffers,
        surface->grass,
        &grass));

    bbPixelBuffer* hillshading;
    bbTry(bbPixelBuffer_lookup(
        &surfaces->graphics_app->pixel_buffers,
        surface->hillshading,
        &hillshading));

    bbPixelBuffer* shaded_grass;
    bbTry(bbPixelBuffer_lookup(
        &surfaces->graphics_app->pixel_buffers,
        surface->shaded_grass,
        &shaded_grass));

    bbPixelBuffer* heightmap_buffer;
    bbTry(bbPixelBuffer_lookup(
        &surfaces->graphics_app->pixel_buffers,
        surfaces->height_texture,
        &heightmap_buffer));

    bbTry(bbPass_shadeHeightMap(
        &surfaces->graphics_app->render_pass,
        heightmap_buffer,
        hillshading,
        surface->coords.i,
        surface->coords.j));

    bbTry(bbPass_R32F_multiply_RGBA8(
    &surfaces->graphics_app->render_pass,
    hillshading,
    grass,
     shaded_grass));

    return bbSuccess;
}