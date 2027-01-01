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

    for (U32 i = 0; i < 3; i++) {
        for (U32 j = 0; j < 3; j++) {
            bbSquareCoords square_coords;
            square_coords.i = i;
            square_coords.j = j;

            bbGroundSurface* surface;

            bbGroundSurface_init(
                surfaces,
                &surface,
                &surfaces->test_surface[i][j],
                square_coords);
            bbGroundSurface_update(
                surfaces,
                surface);

        }
    }

    global_bbHeightMap = &surfaces->height_map;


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

/// Project a ground surface into the colour and/or depth buffers.
/// Pass a null handle to omit the corresponding render pass.
bbFlag bbGroundSurface_draw(
    bbGroundSurfaces* surfaces,
    bbGroundSurface* surface,
    bbSquareCoords delta_square,
    bbHandle colour_buffer,
    bbHandle depth_buffer) {


    bbGraphics_app* graphics_app = surfaces->graphics_app;
    bbPixelBuffers* buffers = &graphics_app->pixel_buffers;
    bbRenderPass* render_pass = &graphics_app->render_pass;

    bbPixelBuffer* colour;
    bbFlag colour_flag = bbErr(
        bbPixelBuffer_lookup(buffers,colour_buffer,&colour));

    bbPixelBuffer* depth;
    bbFlag depth_flag = bbErr(
        bbPixelBuffer_lookup(buffers,depth_buffer,&depth));

    if (depth_flag != bbSuccess && colour_flag != bbSuccess) {
        return bbSuccess;
    }


    bbVertexArray* ground_surface_array;
    bbTry(bbVertexArray_lookup(
        &graphics_app->vertex_arrays,
        surface->vertices,
        &ground_surface_array));

    if (colour_flag == bbSuccess) {

        bbPixelBuffer* shaded_grass;
        bbTry(bbPixelBuffer_lookup(buffers,surface->shaded_grass,&shaded_grass));


        bbPass_projectVertexArray_setDeltaSquare(
            render_pass,
            delta_square.i,
            delta_square.j);

        bbPass_projectVertexArray(
            &graphics_app->render_pass,
            ground_surface_array,
            shaded_grass,
            colour);
    }

    if (depth_flag == bbSuccess) {
        bbPass_projectVertexArrayDepth_setDeltaSquare(
            render_pass,
            delta_square.i,
            delta_square.j);

        bbPass_projectVertexArrayDepth(
            &graphics_app->render_pass,
            ground_surface_array,
            depth);
    }

    return bbSuccess;
}

bbFlag bbGroundSurfaces_draw(
    bbGroundSurfaces* surfaces,
    bbMapCoords camera,
    float scale,
    bbHandle colour_buffer,
    bbHandle depth_buffer) {

    bbRenderPass* render_pass = &surfaces->graphics_app->render_pass;
    bbSubSquareCoords sub_square = camera.sub_square;
    bbSquareCoords square_coords = camera.square;

    bbPass_projectVertexArrayDepth_params depth_params;
    depth_params.camera_sub_square = camera.sub_square;
    depth_params.scale = scale;
    depth_params.delta_square_i = 0;
    depth_params.delta_square_j = 0;

    bbPass_projectVertexArrayDepth_setParams(&surfaces->graphics_app->render_pass,
        &depth_params);

    bbPass_projectVertexArray_params project_params;
    project_params.camera_sub_square = camera.sub_square;
    project_params.scale = scale;
    project_params.delta_square_i = 0;
    project_params.delta_square_j = 0;

    bbPass_projectVertexArray_setParams(&surfaces->graphics_app->render_pass,
        &project_params);
    //render_pass set coordinates

    for (I32 j = 2; j > -1; j--) {
        for (I32 i = 0; i < 3; i++) {
            bbGroundSurface* surface;
            bbGroundSurface_lookup(surfaces,surfaces->test_surface[i][j],&surface);

            //delta square = square_coords - square.coords
            bbSquareCoords delta_square;
            delta_square.i = surface->coords.i - square_coords.i;
            delta_square.j = surface->coords.j - square_coords.j;

            bbGroundSurface_draw(
                surfaces,
                surface,
                delta_square,
                colour_buffer,
                depth_buffer);


        }
    }

    return bbSuccess;
}