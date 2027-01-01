#ifndef BB_RENDERING_PIPELINE_H
#define BB_RENDERING_PIPELINE_H
#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/batched_rendering/bbRenderingBuffers.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"

typedef struct bbGraphics_app bbGraphics_app;

typedef struct bbRenderingPipeline {

    bbRenderingBuffers rendering_buffers;
    bbRenderingEnvironment rendering_environment;
    bbHandle pixel_buffer;

} bbRenderingPipeline;

bbFlag bbRenderingPipeline_new(
    bbGraphics_app* graphics_app,
    bbRenderingPipeline** rendering_pipeline,
    bbHandle pixel_buffer_handle);



bbFlag bbRenderingPipeline_newWindow(
    bbGraphics_app* graphics_app,
    bbRenderingPipeline** rendering_pipeline,
    U32 index, U32 width, U32 height, char* name);

bbFlag bbRenderingPipeline_drawPixelBuffers(bbGraphics_app* graphics_app, U32 index);
bbFlag bbRenderingPipelines_drawPixelBuffers(bbGraphics_app* graphics_app);

bbFlag bbRenderingPipeline_batchWidgetSprites(bbGraphics_app* graphics_app, U32 index);
bbFlag bbRenderingPipelines_batchWidgetSprites(bbGraphics_app* graphics_app);

bbFlag bbRenderingPipeline_renderWidgetSprites(bbGraphics_app* graphics_app, U32 index);
bbFlag bbRenderingPipelines_renderWidgetSprites(bbGraphics_app* graphics_app);

bbFlag bbRenderingPipeline_batchWorldSprites(bbGraphics_app* graphics_app,
    bbRenderingPipeline* pipeline, bbSquareCoords camera_square_coords);

//bbFlag bbRenderingPipeline_batchWorldSprites(bbGraphics_app* graphics_app, bbRenderingPipeline* pipeline);
bbFlag bbRenderingPipeline_batchWorldSpritesIndex(bbGraphics_app* graphics_app, U32 index);
bbFlag bbRenderingPipelines_batchWorldSprites(bbGraphics_app* graphics_app);

bbFlag bbRenderingPipeline_renderWorldSprites(
    bbGraphics_app* graphics_app,
    bbRenderingPipeline* pipeline,
    bbPixelBuffer* depth_buffer);

bbFlag bbRenderingPipeline_renderWorldSpritesIndex(bbGraphics_app* graphics_app, U32 index);
bbFlag bbRenderingPipelines_renderWorldSprites(bbGraphics_app* graphics_app);

bbFlag bbPixelBuffer_displayWindow(bbGraphics_app* graphics_app, U32 index);
bbFlag bbPixelBuffers_displayWindow(bbGraphics_app* graphics_app);


bbFlag bbPixelBuffer_setUnlimited(bbGraphics_app* graphics_app, U32 index);
#endif //BB_RENDERING_PIPELINE_H