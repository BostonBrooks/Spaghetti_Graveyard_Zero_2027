#ifndef BB_RENDER_PASS_H
#define BB_RENDER_PASS_H

#include "engine/graphics/render_pass/ProjectVertexArray.h"
#include "engine/graphics/render_pass/VertexArrayDepth.h"

typedef struct bbRenderPass {
    bbPass_projectVertexArray_struct project_vertex_array;
    bbPass_projectVertexArrayDepth_struct vertex_array_depth;
} bbRenderPass;

bbFlag bbRenderPass_init(bbRenderPass* render_passes);

#endif //BB_RENDER_PASS_H