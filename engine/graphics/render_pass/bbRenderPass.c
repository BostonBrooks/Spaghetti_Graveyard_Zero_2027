
#include "bbRenderPass.h"

#include "ProjectVertexArray.h"
#include "engine/graphics/vertex_arrays/bbVertexArray_project.h"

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

    bbPass_VertexArrayDepth_init(
    &render_pass->vertex_array_depth);

    bbPass_VertexArrayDepth_params params2;
    params.scale = 0.4;
    params.camera_sub_square.i = 2048;
    params.camera_sub_square.j = 2048;
    params.camera_sub_square.k = 0;
    params.delta_square_i = 0;
    params.delta_square_j = 0;

    bbPass_VertexArrayDepth_setParams(
        render_pass,&params2);

    return bbSuccess;
}
