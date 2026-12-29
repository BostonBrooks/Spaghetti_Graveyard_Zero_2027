#ifndef BB_RENDER_PASS_H
#define BB_RENDER_PASS_H

#include "HeightMap_interpolate.h"
#include "HeightMap_shade.h"
#include "R32F_multiply_RGBA8.h"
#include "engine/graphics/render_pass/ProjectVertexArray.h"
#include "engine/graphics/render_pass/VertexArrayDepth.h"
#include "engine/graphics/render_pass/R32F_to_RGBA8.h"
#include "engine/graphics/render_pass/R32F_multiply_RGBA8.h"

typedef struct bbRenderPass {
    bbPass_projectVertexArray_struct project_vertex_array;
    bbPass_projectVertexArrayDepth_struct vertex_array_depth;
    bbPass_R32F_to_RGBA8_struct r32f_to_rgba8;
    bbPass_R32F_multiply_RGBA8_struct r32f_multiply_rgba8;
    bbPass_HeightMap_shade_struct height_map_shade;
    bbPass_HeightMap_interpolate_struct height_map_interpolate;
} bbRenderPass;

bbFlag bbRenderPass_init(bbRenderPass* render_passes);

#endif //BB_RENDER_PASS_H