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

    bbGraphics_app* graphics = surfaces->graphics_app;
    bbPixelBuffers* buffers = &graphics->pixel_buffers;
    bbRenderPass* render_pass = &graphics->render_pass;

    bbPixelBuffer* grass;
    bbTry(bbPixelBuffer_lookup(
        buffers,
        surface->grass,
        &grass));

    bbPixelBuffer* hillshading;
    bbTry(bbPixelBuffer_lookup(
        buffers,
        surface->hillshading,
        &hillshading));

    bbPixelBuffer* shaded_grass;
    bbTry(bbPixelBuffer_lookup(
        buffers,
        surface->shaded_grass,
        &shaded_grass));

    bbPixelBuffer* heightmap_buffer;
    bbTry(bbPixelBuffer_lookup(
        buffers,
        surfaces->height_texture,
        &heightmap_buffer));

    bbTry(bbPass_shadeHeightMap(
        render_pass,
        heightmap_buffer,
        hillshading,
        surface->coords.i,
        surface->coords.j));

    bbTry(bbPass_R32F_multiply_RGBA8(
    render_pass,
    hillshading,
    grass,
     shaded_grass));

    return bbSuccess;
}


bbFlag bbGroundSurface_draw(
    bbGroundSurfaces* surfaces,
    bbGroundSurface* surface,
    bbSquareCoords delta_square,
    bbHandle colour_buffer,
    bbHandle depth_buffer) {

    bbGraphics_app* graphics_app = surfaces->graphics_app;
    bbPixelBuffers* buffers = &graphics_app->pixel_buffers;
    bbRenderPass* render_pass = &graphics_app->render_pass;

    bbPixelBuffer* shaded_grass;
    bbTry(bbPixelBuffer_lookup(buffers,surface->shaded_grass,&shaded_grass));

    bbVertexArray* ground_surface_array;
    bbTry(bbVertexArray_lookup(
        &graphics_app->vertex_arrays,
        surface->vertices,
        &ground_surface_array));

    bbPixelBuffer* colour;
    bbTry(bbPixelBuffer_lookup(buffers,colour_buffer,&colour));

    bbPixelBuffer* depth;
    bbTry(bbPixelBuffer_lookup(buffers,depth_buffer,&depth));

    bbPass_projectVertexArray_setDeltaSquare(
        render_pass,
        delta_square.i,
        delta_square.j);

    bbPass_projectVertexArray(
        &graphics_app->render_pass,
        ground_surface_array,
        shaded_grass,
        colour);

    bbPass_projectVertexArrayDepth_setDeltaSquare(
        render_pass,
        delta_square.i,
        delta_square.j);

    bbPass_projectVertexArrayDepth(
        &graphics_app->render_pass,
        ground_surface_array,
        depth);

    return bbSuccess;
}