#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbProfiling.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbDynamicArray.h"

#define STBI_ONLY_PNG
#define STB_IMAGE_IMPLEMENTATION
#include "engine/dependencies/stb_image.h"

#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_graphics.h"
#include "engine/lua/bbLua_GUI.h"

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
                    512,
                    500,
                    1));

    printf("Graphics initialised successfully\n");

    bbGUI_app gui_app;

    bbAssert(!bbGUI_init(&gui_app, &graphics_app));

    printf("GUI initialised successfully\n");

    bbLua_app lua_app;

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
    bbLua_doFile(lua_app.L, "lua_scripts/load_eightSprites.lua");


    printf("Widget successfully spawned\n");


    bbProfiling_stopClock(load_time);

    while (1)
    //for (U32 i = 0; i < 100; i++)
    {

        bbProfiling_accumulateCounter(sprites_drawn, 10000);
        bbProfiling_startClock(draw_time);
        bbGUI_Windows_draw(&gui_app);
        bbProfiling_stopClock(draw_time);


        bbProfiling_startClock(batch_time);
        bbRenderingPipelines_batchWidgetSprites(&graphics_app);
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbRenderingPipelines_renderWidgetSprites(&graphics_app);
        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(batch_time);
        bbRenderingPipelines_batchWorldSprites(&graphics_app);
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbRenderingPipelines_renderWorldSprites(&graphics_app);
        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(display_time);
        bbPixelBuffers_displayWindow(&graphics_app);
        bbProfiling_stopClock(display_time);

        for (I32 i = 0; i < BB_MAX_WINDOWS; i++)
        {
            if (&graphics_app.windows[i]->rendering_buffers == NULL) continue;
            bbRenderingBuffers_clear(&graphics_app.windows[i]->rendering_buffers);
        }
    }


    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(load_time);
    bbProfiling_printClock(draw_time);
    bbProfiling_printClock(batch_time);
    bbProfiling_printClock(render_time);
    bbProfiling_printClock(display_time);



}
