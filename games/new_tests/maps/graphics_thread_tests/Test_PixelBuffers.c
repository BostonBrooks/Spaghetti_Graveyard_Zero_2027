#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbProfiling.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbDynamicArray.h"
#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_graphics.h"
#include "engine/lua/bbLua_GUI.h"

int main(void) {


    bbProfiling_newClock(load_time);
    bbProfiling_newClock(draw_time);
    bbProfiling_newClock(pixel_buffer_draw_time);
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

    bbAssert(!bbLua_app_init(&lua_app, &graphics_app,&gui_app));
    bbAssert(!bbLuaGraphics_register(&lua_app));
    bbAssert(!bbLuaGUI_register(&lua_app));

    printf("Lua initialised successfully\n");

    bbAssert(!bbGUI_Window_new(
        &gui_app,0,
        720, 480,
        "MAIN"));

    bbAssert(!bbGUI_Window_new(
    &gui_app,1,
    720, 480,
    "SECONDARY"));


    bbHandle widget_handle;
    bbWidget* widget;
    bbAssert(!bbWidget_newEmpty(&gui_app, &widget, &widget_handle, "WIDGET"));
    bbAssert(!bbWidgetHandle_setRoot(&gui_app, 1, widget_handle));

    bbScreenPointsRect rect = {{0,0}, {2880,1920}};
    bbAssert(!bbWidgetHandle_setRect(&gui_app, widget_handle, rect));


    bbHandle pixel_buffer_handle;
    bbAssert(! bbPixelBuffer_new(
        &graphics_app.pixel_buffers,
        NULL,
        &pixel_buffer_handle,
        64, 64,
        GL_RGBA8,
        "PIXEL_BUFFER"));




    bbAssert(!bbWidget_addDrawFunction_pixelBuffer(
        &gui_app.draw_functions,
        widget,
        pixel_buffer_handle));


    bbPixelBuffer_setUnlimited(&graphics_app, 0);
    bbPixelBuffer_setUnlimited(&graphics_app, 1);


    bbLua_doFile(lua_app.L, "lua_scripts/load_graphics.lua");
    //bbLua_doFile(lua_app.L, "lua_scripts/load_manySprites.lua");


    printf("Widget successfully spawned\n");


    bbProfiling_stopClock(load_time);

    while (1)
    //for (U32 i = 0; i < 100; i++)
    {

        //bbProfiling_accumulateCounter(sprites_drawn, 10000);
        bbProfiling_startClock(draw_time);
        bbAssert(!bbGUI_Windows_draw(&gui_app));
        bbProfiling_stopClock(draw_time);


        bbProfiling_startClock(pixel_buffer_draw_time);
        bbAssert(!bbRenderingPipelines_drawPixelBuffers(&graphics_app));
        bbProfiling_stopClock(pixel_buffer_draw_time);

        bbProfiling_startClock(batch_time);
        bbAssert(!bbRenderingPipelines_batchWidgetSprites(&graphics_app));
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbAssert(!bbRenderingPipelines_renderWidgetSprites(&graphics_app));
        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(display_time);
        bbAssert(!bbPixelBuffers_displayWindow(&graphics_app));
        bbProfiling_stopClock(display_time);
    }


    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(load_time);
    bbProfiling_printClock(draw_time);
    bbProfiling_printClock(pixel_buffer_draw_time);
    bbProfiling_printClock(batch_time);
    bbProfiling_printClock(render_time);
    bbProfiling_printClock(display_time);



}
