#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbProfiling.h"
#include "engine/graphics/render_pass/bbRenderPass.h"
#include <float.h>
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


#define STBI_ONLY_PNG
#define STB_IMAGE_IMPLEMENTATION
#include "engine/dependencies/stb_image.h"

#include "engine/geometry/bbHeightMap.h"
#include "../../../../engine/graphics/render_pass/HeightMap_interpolate.h"
#include "../../../../engine/graphics/render_pass/HeightMap_shade.h"
#include "engine/game_world/bbGameWorld_submitSprites.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffers.h"
#include "engine/graphics/pixel_buffers/bbPixelBuffer_clear.h"
#include "engine/terrain/ground_surface/bbGroundSurface.h"

bbHeightMap* global_bbHeightMap;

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

    bbLua_dostring(lua_app.L, "graphics.newPixelBuffer('BUFFER2', 720, 480, graphics.RGBA8)");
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



    bbPixelBuffer *shaded_grass;

    bbGroundSurfaces ground_surfaces;
    bbGroundSurface* ground_surface;

    bbGroundSurfaces_init(&graphics_app, &ground_surfaces,
        (bbSquareCoords){6,7},
        "graphics/AmmoniteHeightMap.png");

    bbGroundSurface_init(&ground_surfaces,&ground_surface,
        NULL,(bbSquareCoords){1,1});


    bbGroundSurface_update(
        &ground_surfaces,
        ground_surface) ;


    bbPixelBuffer* depth;
    bbHandle depth_handle;
    bbAssert(!bbPixelBuffer_new(&graphics_app.pixel_buffers,
        &depth,&depth_handle,720,480,GL_R32F,"ANON"));


    bbPixelBuffer* scene_depth;
    bbHandle scene_depth_handle;
    bbAssert(!bbPixelBuffer_new(&graphics_app.pixel_buffers,
        &scene_depth,&scene_depth_handle,720,480,GL_R32F,"ANON"));

    bbPixelBuffer_clear(depth,FLT_MAX, 0.f, 0.f, 1.f);
    //
    // bbAssert(!bbGroundSurface_draw(
    //     &ground_surfaces,
    //     ground_surface,
    //     (bbSquareCoords){0,0},
    //     buffer1_handle,
    //     depth_handle));

    bbMapCoords camera;
    camera.square.i = 1;
    camera.square.j = 1;
    camera.sub_square.i = 0;
    camera.sub_square.j = 0;
    camera.sub_square.k = 0;

    float scale = 1.f;

    bbGroundSurfaces_draw(
        &ground_surfaces,
        camera,
        scale,
        buffer1_handle,
        depth_handle);



    bbPass_fog(
        &graphics_app.render_pass,
        depth,
        buffer1,
        buffer2);

    bbRenderingPipeline* pipeline;
    bbRenderingPipeline_new(
        &graphics_app,
        &pipeline,
        buffer2_handle);

    bbGameWorld_submitSprites(&graphics_app, pipeline);



    bbProfiling_stopClock(load_time);

    while (1)
    //for (U32 i = 0; i < 10000; i++)
    {
        bbGraphicsEvent event;
        while (bbGraphics_pollEvent(&graphics_app, &event) == bbSuccess)
        {

            if (event.event.type == sfEvtKeyPressed) {
                if (event.event.key.code == sfKeyLeft) {
                    bbMapCoords movement = {0};
                    movement.sub_square.i = -64;
                    movement.sub_square.j = -64;
                    camera = bbMapCoords_add(camera,movement);

                } else if (event.event.key.code == sfKeyRight) {
                    bbMapCoords movement = {0};
                    movement.sub_square.i = 64;
                    movement.sub_square.j = 64;
                    camera = bbMapCoords_add(camera,movement);

                } else if (event.event.key.code == sfKeyUp) {
                    bbMapCoords movement = {0};
                    movement.sub_square.i = -64;
                    movement.sub_square.j = 64;
                    camera = bbMapCoords_add(camera,movement);

                } else if (event.event.key.code == sfKeyDown) {
                    bbMapCoords movement = {0};
                    movement.sub_square.i = 64;
                    movement.sub_square.j = -64;
                    camera = bbMapCoords_add(camera,movement);

                } else if (event.event.key.code == sfKeyAdd) {
                    scale *= 1.1;

                } else if (event.event.key.code == sfKeySubtract) {
                    scale /= 1.1;

                }

/* update on change
                bbPixelBuffer_clear(depth,FLT_MAX, 0.f, 0.f, 1.f);
                bbPixelBuffer_clear(buffer1,1.0, 1.0, 0.f, 1.f);

                bbGroundSurfaces_draw(
                    &ground_surfaces,
                    camera,
                    scale,
                    buffer1_handle,
                    depth_handle);



                bbPass_fog(
                    &graphics_app.render_pass,
                    depth,
                    buffer1,
                    buffer2);
*/
            } else {
                bbGUI_handleEvent(&gui_app, &event);
            }
        }

        bbProfiling_startClock(draw_time);
        bbPixelBuffer_clear(depth,FLT_MAX, 0.f, 0.f, 1.f);
        bbPixelBuffer_clear(buffer1,1.0, 1.0, 0.f, 1.f);

        bbGroundSurfaces_draw(
            &ground_surfaces,
            camera,
            scale,
            buffer1_handle,
            depth_handle);


        bbRenderPass_copy(depth, scene_depth);

        bbPass_fog(
            &graphics_app.render_pass,
            scene_depth,
            buffer1,
            buffer2);
        glFinish();
        bbProfiling_stopClock(draw_time);

        //bbProfiling_accumulateCounter(sprites_drawn, 10000);

        bbGUI_Windows_draw(&gui_app);

        //pipeline->rendering_buffers.camera_square_coords = camera.square;
        glProgramUniform1f(pipeline->rendering_environment.world_program, pipeline->rendering_environment.scale_id, scale);
        glProgramUniform3f(pipeline->rendering_environment.world_program, pipeline->rendering_environment.camera_sub_square_id,
            camera.sub_square.i, camera.sub_square.j, camera.sub_square.k);

        bbRenderingPipeline_batchWorldSprites(&graphics_app, pipeline, camera.square);
        bbRenderingPipeline_renderWorldSprites(&graphics_app, pipeline, depth);
        pipeline->rendering_buffers.world_batch_buffer_array.length = 0;
        pipeline->rendering_buffers.world_vertex_buffer_array.length = 0;


        bbRenderingPipelines_drawPixelBuffers(&graphics_app);



        bbProfiling_startClock(batch_time);
        bbRenderingPipelines_batchWidgetSprites(&graphics_app);
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbRenderingPipelines_renderWidgetSprites(&graphics_app);
        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(display_time);
        bbPixelBuffers_displayWindow(&graphics_app);
        bbProfiling_stopClock(display_time);

        for (I32 i = 0; i < BB_MAX_WINDOWS; i++)
        {
            if (graphics_app.windows[i] == NULL) continue;
            bbRenderingBuffers_clear(&graphics_app.windows[i]->rendering_buffers);
        }
    }


    // bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(load_time);
    bbProfiling_printClock(draw_time);
    // bbProfiling_printClock(batch_time);
    // bbProfiling_printClock(render_time);
    // bbProfiling_printClock(display_time);



}
