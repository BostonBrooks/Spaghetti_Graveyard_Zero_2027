#ifndef BB_RENDER_PASS_H
#define BB_RENDER_PASS_H

#include "engine/graphics/render_pass/HeightMap_interpolate.h"
#include "engine/graphics/render_pass/HeightMap_shade.h"
#include "engine/graphics/render_pass/ProjectVertexArray.h"
#include "engine/graphics/render_pass/VertexArrayDepth.h"
#include "engine/graphics/render_pass/R32F_to_RGBA8.h"
#include "engine/graphics/render_pass/R32F_multiply_RGBA8.h"
#include "engine/graphics/render_pass/bbPass_fog.h"

typedef struct bbRenderPass {
    bbPass_projectVertexArray_struct project_vertex_array;
    bbPass_projectVertexArrayDepth_struct vertex_array_depth;
    bbPass_R32F_to_RGBA8_struct r32f_to_rgba8;
    bbPass_R32F_multiply_RGBA8_struct r32f_multiply_rgba8;
    bbPass_HeightMap_shade_struct height_map_shade;
    bbPass_HeightMap_interpolate_struct height_map_interpolate;
    bbPass_fog_struct fog;
} bbRenderPass;

bbFlag bbRenderPass_init(bbRenderPass* render_passes);

bbFlag bbRenderPass_copy(bbPixelBuffer* source, bbPixelBuffer* destination);
#endif //BB_RENDER_PASS_H