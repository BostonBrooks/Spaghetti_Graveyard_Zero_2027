#ifndef BB_RENDERING_PIPELINE_H
#define BB_RENDERING_PIPELINE_H
#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/batched_rendering/bbRenderingBuffers.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct bbGraphics_app bbGraphics_app;

typedef struct bbRenderingPipeline {


    char name[KEY_LENGTH];


    bbRenderingBuffers rendering_buffers;
    bbRenderingEnvironment rendering_environment;
    bbPixelBuffer pixel_buffer;

} bbRenderingPipeline;

bbFlag bbRenderingPipeline_newWindow(
    bbGraphics_app* graphics_app,
    bbRenderingPipeline** rendering_pipeline,
    U32 index, U32 width, U32 height, char* name);

bbFlag bbRenderingPipeline_drawPixelBuffers(bbGraphics_app* graphics_app, U32 index);
bbFlag bbRenderingPipelines_drawPixelBuffers(bbGraphics_app* graphics_app);

bbFlag bbRenderingPipeline_batchSprites(bbGraphics_app* graphics_app, U32 index);
bbFlag bbRenderingPipelines_batchSprites(bbGraphics_app* graphics_app);

bbFlag bbRenderingPipeline_renderSprites(bbGraphics_app* graphics_app, U32 index);
bbFlag bbRenderingPipelines_renderSprites(bbGraphics_app* graphics_app);

bbFlag bbPixelBuffer_displayWindow(bbGraphics_app* graphics_app, U32 index);
bbFlag bbPixelBuffers_displayWindow(bbGraphics_app* graphics_app);


bbFlag bbPixelBuffer_setUnlimited(bbGraphics_app* graphics_app, U32 index);
#endif //BB_RENDERING_PIPELINE_H