#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbProfiling.h"
#include "engine/graphics/compositor/R32F_to_RGBA8.h"


#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbDynamicArray.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/gui/events/bbGUI_Event.h"
#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_graphics.h"
#include "engine/lua/bbLua_GUI.h"

#define BB_CALLBACK_IMPLEMENTATION
#include "engine/common/bbCallback.h"
#include "engine/geometry/bbHeightMap.h"
#include "engine/graphics/compositor/HeightMap_interpolate.h"
#include "engine/graphics/compositor/HeightMap_shade.h"
#include "engine/graphics/compositor/R32F_multiply_RGBA8.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffer_clear.h"
#include "engine/graphics/vertex_arrays/bbVertexArray_project.h"

int main(void) {


    bbProfiling_newClock(load_time);
    bbProfiling_newClock(draw_time);
    bbProfiling_newClock(batch_time);
    bbProfiling_newClock(render_time);
    bbProfiling_newClock(display_time);

    bbProfiling_newCounter(sprites_drawn);

    bbProfiling_startClock(load_time);

    bbGraphics_app graphics_app;
    bbFlag flag;

    bbAssert(!bbGraphics_init(&graphics_app,
                    1024,
                    4096,
                    2));

    printf("Graphics initialised successfully\n");

    bbGUI_app gui_app;

    bbAssert(!bbGUI_init(&gui_app, &graphics_app));

    printf("GUI initialised successfully\n");

    bbLua_app lua_app;

    gui_app.on_window_resize.func = bbLuaGUI_resizeWidgets_callback;
    gui_app.on_window_resize.arg1.ptr = &lua_app;

    bbAssert(!bbLua_app_init(&lua_app, &graphics_app,&gui_app));
    bbAssert(!bbLuaGraphics_register(&lua_app));
    bbAssert(!bbLuaGUI_register(&lua_app));

    printf("Lua initialised successfully\n");


    bbAssert(!bbGUI_Window_new(
        &gui_app,0,
        720, 480,
        "MAIN"));

    bbPixelBuffer_setUnlimited(&graphics_app, 0);


    bbLua_doFile(lua_app.L, "lua_scripts/load_graphics.lua");
    bbLua_doFile(lua_app.L, "lua_scripts/load_VertexArrays.lua");
    bbLua_dostring(lua_app.L, "resize_widgets2(0, 720, 480)");


    bbLua_dostring(lua_app.L, "graphics.newPixelBuffer('BUFFER1', 720, 480, graphics.RGBA8)");
    //bbLua_dostring(lua_app.L, "gui.addPixelBuffer('CHILD', 'BUFFER1')");

    bbLua_dostring(lua_app.L, "graphics.newPixelBuffer('BUFFER2', 512, 512, graphics.RGBA8)");
    bbLua_dostring(lua_app.L, "gui.addPixelBuffer('ROOT', 'BUFFER2')");


    bbPixelBuffer* buffer1;
    bbHandle buffer1_handle;

    bbDictionary_lookup(graphics_app.pixel_buffers.dict,
        "BUFFER1", &buffer1_handle,NULL);

    bbSegmentedPool_lookup(graphics_app.pixel_buffers.pool,
        buffer1_handle,(void**)&buffer1);

    bbPixelBuffer* buffer2;
    bbHandle buffer2_handle;

    bbDictionary_lookup(graphics_app.pixel_buffers.dict,
        "BUFFER2", &buffer2_handle,NULL);

    bbSegmentedPool_lookup(graphics_app.pixel_buffers.pool,
        buffer2_handle,(void**)&buffer2);

    printf("Widget successfully spawned\n");

    bbHeightMap height_map;
    bbHeightMap_init(&height_map, 6, 6, "graphics/HeightMap.png");
    bbSquareCoords square_coords;
    square_coords.i = 0;
    square_coords.j = 0;
    bbHandle array_handle2;
    bbVertexArray* array2;
    bbVertexArray_newFromHeightMap(&graphics_app, &height_map,square_coords,&array2, &array_handle2);


    bbPixelBuffer* grass_buffer;


    bbPixelBuffer_newFromFile(
        &graphics_app.pixel_buffers,
        "graphics/Grass.png",
        "GRASS",
        &grass_buffer,
        NULL);

    bbPixelBuffer *depth_buffer;
    bbPixelBuffer_new(&graphics_app.pixel_buffers,
        &depth_buffer,NULL,512,512,GL_R32F,"GL_R32F" );

    bbPixelBuffer *hillshading_buffer;
    bbPixelBuffer_new(&graphics_app.pixel_buffers,
        &hillshading_buffer,NULL,512,512,GL_R32F,"HILLSHADING" );

    bbPixelBuffer *output_buffer;
    bbPixelBuffer_new(&graphics_app.pixel_buffers,
        &output_buffer,NULL,512,512,GL_RGBA8,"output buffer" );


    bbCompositor_HeightMap_shade hillshading_compositor;
    bbCompositor_shade_init(
        &hillshading_compositor,
        POINTS_PER_PIXEL,
        PIXELS_PER_TILE,
        TILES_PER_SQUARE,
        HEIGHT_MAP_PADDING
        );

    bbPixelBuffer* heightmap_buffer;
    bbPixelBuffer_newFromFile(
    &graphics_app.pixel_buffers,
    "graphics/HeightMap.png",
    "ANON",
    &heightmap_buffer,
    NULL);

    bbCompose_HeightMap_shade(
        &hillshading_compositor,
        heightmap_buffer,
        hillshading_buffer,
        0,0);

    bbCompositor_R32F_multiply_RGBA8 compositor;

    bbCompositor_R32F_multiply_RGBA8_init(
    &compositor,0.7f, 0.3f);



    bbCompose_R32F_multiply_RGBA8(
        &compositor,
        hillshading_buffer,
        grass_buffer,
         output_buffer);

    bbVertexArray_projection vertex_array_projection;
    bbVertexArray_projection_init(&vertex_array_projection);

    bbVertexArray_project_params params;
    params.scale = 0.4;
    params.camera_sub_square.i = 2048;
    params.camera_sub_square.j = 2048;
    params.camera_sub_square.k = 0;
    params.delta_square_i = 0;
    params.delta_square_j = 0;

    bbVertexArray_projection_setParams(
        &vertex_array_projection,
        &params);



    bbVertexArray_project(
        &vertex_array_projection,
        array2,
        output_buffer,
        buffer2);

    bbProfiling_stopClock(load_time);

    while (1)
    //for (U32 i = 0; i < 100; i++)
    {
        bbGraphicsEvent event;
        while (bbGraphics_pollEvent(&graphics_app, &event) == bbSuccess)
        {
            bbGUI_handleEvent(&gui_app, &event);
        }

        //bbProfiling_accumulateCounter(sprites_drawn, 10000);
        bbProfiling_startClock(draw_time);
        bbGUI_Windows_draw(&gui_app);
        bbProfiling_stopClock(draw_time);


        bbRenderingPipelines_drawPixelBuffers(&graphics_app);


        bbProfiling_startClock(batch_time);
        bbRenderingPipelines_batchSprites(&graphics_app);
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbRenderingPipelines_renderSprites(&graphics_app);
        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(display_time);
        bbPixelBuffers_displayWindow(&graphics_app);
        bbProfiling_stopClock(display_time);
    }


    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(load_time);
    bbProfiling_printClock(draw_time);
    bbProfiling_printClock(batch_time);
    bbProfiling_printClock(render_time);
    bbProfiling_printClock(display_time);



}
