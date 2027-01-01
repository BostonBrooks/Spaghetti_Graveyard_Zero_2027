#include "engine/game_world/bbGameWorld_submitSprites.h"


bbFlag bbGameWorld_submitSprites(bbGraphics_app* graphics_app, bbRenderingPipeline* rendering_pipeline) {

    //bbGUI_app *app = target->gui_app;
    bbRenderingBuffers* rendering_buffers = &rendering_pipeline->rendering_buffers;

    bbWorldSprites* sprites;
    bbTry(bbGraphics_getWorldSprites(graphics_app, &sprites,NULL,"default"));

    bbWorldSprite_ref sprite;
    bbTry(bbWorldSprite_getRef(sprites, &sprite, "TREE_SPRITE"));


    bbTextureRect texture_rect;
    bbFlag flag = bbWorldSprite_getRect(&sprite, &texture_rect);
    if (flag != bbSuccess)
    {
        bbNotHere();
        return bbNotFound;
    }


    float u0 = (float) texture_rect.texture_left / texture_rect.atlas_width;
    float u1 = (float) texture_rect.texture_right / texture_rect.atlas_width;

    float v0 = (float) texture_rect.texture_top / texture_rect.atlas_height;
    float v1 = (float) texture_rect.texture_bottom / texture_rect.atlas_height;



    float x0 = 0;
    float y0 = 0;

    float x1 = 1;
    float y1 = 1;


    bbWorldDrawBuffer_element draw_buffer_element = {0};

    for (I32 j = 16; j > 0; --j)
    {
        for (I32 i = 0; i < 16; ++i)
        {
            I32 point_i = 1024 * i + rand() % 1024;
            I32 point_j = 1024 * j + rand() % 1024;

            draw_buffer_element.map_coords.square.i = point_i / POINTS_PER_SQUARE;
            draw_buffer_element.map_coords.square.j = point_j / POINTS_PER_SQUARE;

            draw_buffer_element.map_coords.sub_square.i = point_i % POINTS_PER_SQUARE;
            draw_buffer_element.map_coords.sub_square.j = point_j % POINTS_PER_SQUARE;


            I32 height = bbHeightMap_getElevation(global_bbHeightMap, draw_buffer_element.map_coords);

            draw_buffer_element.map_coords.sub_square.k = height;


            draw_buffer_element.u0 = u0;
            draw_buffer_element.v0 = v0;
            draw_buffer_element.u1 = u1;
            draw_buffer_element.v1 = v1;

            draw_buffer_element.texture_array = texture_rect.texture_array;
            draw_buffer_element.array_layer = texture_rect.array_layer;

            bbTry(bbArray_push(&rendering_buffers->world_draw_buffer_array,draw_buffer_element));
        }
    }

    return bbSuccess;
}
