

#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/widget_sprites/bbWidgetSprite.h"
#include "engine/graphics/texture_heap/bbTextureHeap.h"



#include "engine/graphics/rendering_pipelines/bbRenderingPipeline.h"


bbFlag bbRenderingBuffers_init(bbRenderingBuffers* rendering_buffers) {
    bbArray_init(&rendering_buffers->widget_draw_buffer_array);
    bbArray_init(&rendering_buffers->world_draw_buffer_array);
    bbArray_init(&rendering_buffers->pixel_buffer_array);
    bbArray_init(&rendering_buffers->vertex_buffer_array);
    bbArray_init(&rendering_buffers->batch_buffer_array);

    rendering_buffers->max_bindings = 4;

    return bbSuccess;
}


bbFlag bbRenderingBuffers_clear(bbRenderingBuffers* rendering_buffers) {
    rendering_buffers->widget_draw_buffer_array.length = 0;
    rendering_buffers->world_draw_buffer_array.length = 0;
    rendering_buffers->pixel_buffer_array.length = 0;
    rendering_buffers->vertex_buffer_array.length = 0;
    rendering_buffers->batch_buffer_array.length = 0;

    bbAssert(0 < rendering_buffers->max_bindings &&
        rendering_buffers->max_bindings <= BB_MAX_SPRITE_BINDINGS);
    return bbSuccess;
}
