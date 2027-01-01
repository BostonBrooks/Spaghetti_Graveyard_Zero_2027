
#include "engine/graphics/render_pass/bbRenderPass.h"
#include "engine/graphics/render_pass/R32F_multiply_RGBA8.h"
#include "engine/graphics/render_pass/ProjectVertexArray.h"

bbFlag bbRenderPass_init(bbRenderPass* render_pass) {

    bbPass_projectVertexArray_init(
        &render_pass->project_vertex_array);

    bbPass_projectVertexArray_params params;
        params.scale = 0.4;
        params.camera_sub_square.i = 2048;
        params.camera_sub_square.j = 2048;
        params.camera_sub_square.k = 0;
        params.delta_square_i = 0;
        params.delta_square_j = 0;

    bbPass_projectVertexArray_setParams(
        render_pass,&params);

    bbPass_projectVertexArrayDepth_init(
    &render_pass->vertex_array_depth);

    bbPass_projectVertexArrayDepth_params params2;
        params2.scale = 0.4;
        params2.camera_sub_square.i = 2048;
        params2.camera_sub_square.j = 2048;
        params2.camera_sub_square.k = 0;
        params2.delta_square_i = 0;
        params2.delta_square_j = 0;

    bbPass_projectVertexArrayDepth_setParams(
        render_pass,&params2);

    bbPass_R32F_to_RGBA8_init(
        &render_pass->r32f_to_rgba8,
        -8192.f, 8192.f);

    bbPass_R32F_multiply_RGBA8_init(
        &render_pass->r32f_multiply_rgba8,
        0.7f, 0.3f);

    bbPass_HeightMap_shade_init(
        &render_pass->height_map_shade,
        POINTS_PER_PIXEL,
        PIXELS_PER_TILE,
        TILES_PER_SQUARE,
        HEIGHT_MAP_PADDING);


    bbPass_fog_init(
        &render_pass->fog,
        1024.f,
        0.001f,
        (GLfloat[4]){0.75f, 0.80f, 0.85f, 1.f});



    return bbSuccess;
}


bbFlag bbRenderPass_copy(bbPixelBuffer* source, bbPixelBuffer* destination)
{
    glCopyImageSubData(
    source->shared_texture, GL_TEXTURE_2D, 0,
    0, 0, 0,
    destination->shared_texture, GL_TEXTURE_2D, 0,
    0, 0, 0,
    source->width, source->height, 1);

    return bbSuccess;
}