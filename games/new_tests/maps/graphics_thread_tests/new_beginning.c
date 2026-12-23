#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"


#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbDynamicArray.h"
#include "engine/graphics/batched_rendering/bbRenderTarget.h"
#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_graphics.h"
#include "engine/lua/bbLua_GUI.h"

int main(void) {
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


    bbAssert(!bbWindow_new(
        &gui_app,0,
        480, 720,
        "MAIN"));


    bbLua_doFile(lua_app.L, "lua_scripts/load_graphics.lua");
    bbLua_doFile(lua_app.L, "lua_scripts/load_widgets.lua");


    printf("Widget successfully spawned\n");

    bbWindows_draw(&gui_app);
    bbGraphicsWindows_batch(&graphics_app);

    bbGraphicsWindows_render(&graphics_app);

    bbGraphicsWindows_display(&graphics_app);

sfSleep(sfSeconds(2.f));

}
