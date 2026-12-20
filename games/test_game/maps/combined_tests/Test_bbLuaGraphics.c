#include <stdio.h>

#define BB_DIAGNOSTICS_IMPLEMENTATION
#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbString.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbDynamicArray.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"
#include "engine/dependencies/CSFML.h"
#include "engine/graphics/bbGraphics.h"
#include "engine/graphics/lua/bbLuaGraphics.h"

int main(void) {

    /////////////////////////////////////////////
    printf("Initialising Lua\n");

    bbGUI_app gui_app;
    bbGUI_init(&gui_app);

    bbLua_doFile(gui_app.lua.L, "lua_scripts/test_multiwindow.lua");


    set_global_integer(gui_app.lua.L, "window_height", 480);
    set_global_integer(gui_app.lua.L, "window_width", 720);
    set_global_integer(gui_app.lua.L, "points_per_pixel", 8);

    bbLua_dostring(gui_app.lua.L, "init_windows()");

    /////////////////////////////////////////////
    printf("Initialising textures\n");

    bbGraphics_app graphics_app;

    gui_app.graphics_app = &graphics_app;
    bbLuaGraphics_register(&graphics_app, gui_app.lua.L);


    bbLua_dostring(gui_app.lua.L, "graphics.init(1024,4096,2)");


    bbLua_dostring(gui_app.lua.L, "graphics.newTextures('NULL','default','graphics')");




    bbLua_dostring(gui_app.lua.L, "graphics.registerTexture('default','CHERRY','CherryBlossom.png')");

    bbLua_dostring(gui_app.lua.L,"cherry = graphics.lookupTexture('default','CHERRY')\n"
                                 "graphics.acquireTexture(cherry)");

    bbLua_dostring(gui_app.lua.L,"graphics.acquireTexture(cherry)");
    bbLua_dostring(gui_app.lua.L,"graphics.releaseTexture(cherry)");
    bbLua_dostring(gui_app.lua.L,"graphics.releaseTexture(cherry)");
    bbLua_dostring(gui_app.lua.L,"graphics.acquireTexture(cherry)");



    /////////////////////////////////////////////
    printf("Initialising sprites\n");

    bbLua_dostring(gui_app.lua.L,
        "graphics.newWidgetSprites('default','NULL','default')");



    bbWidgetSprites* sprites = graphics_app.widget_sprites[0];

    bbLua_dostring(gui_app.lua.L,
        "graphics.registerWidgetSprite("
        "'default', 'CHERRY_SPRITE', 'CHERRY',"
        "{x=0, y=0, width=320, height=400},"
        "{x=0, y=0, width=320, height=400})");
    /////////////////////////////////////////////
    printf("Initialising widgets\n");

    bbLua_dostring(gui_app.lua.L, "load_widgets()");
    bbLua_dostring(gui_app.lua.L, "resize_widgets()");

    bbWidgets_list(&gui_app,NULL);


    /////////////////////////////////////////////
    printf("setting drawfunction\n");
/*
    bbWidget* widget;
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(gui_app.widgets.dict, "CHILD",&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup failed\n");

    widget = widget_handle.ptr;
    widget->frames.data[0].draw_function = 1;

    bbWidgetSprite_ref sprite_ref;
    flag = bbWidgetSprite_getRef(sprites,&sprite_ref,"CHERRY_SPRITE");
    bbAssert(flag == bbSuccess, "bbWidgetSprite_getRef failed\n");
    widget->frames.data[0].widget_sprite = sprite_ref;
    */
    bbLua_dostring(gui_app.lua.L,"gui.setSprite('CHILD','CHERRY_SPRITE')");

    bbWindows_draw(&gui_app);
    while (1) {
        for (U32 i = 0; i < BB_MAX_WINDOWS; i++) {

            if (gui_app.windows[i].window == NULL) continue;

            sfEvent event;

            while (sfRenderWindow_pollEvent(gui_app.windows[i].window, &event)) {
                if (event.type == sfEvtClosed)
                    exit(0);

                if (event.type == sfEvtResized) {
#ifdef BB_CSFML3
                    U32 new_width = event.size.size.x;
                    U32 new_height = event.size.size.y;
#else
                    U32 new_width = event.size.width;
                    U32 new_height = event.size.height;

#endif

                    sfFloatRect visibleArea = {
                        0.f, 0.f,
                        (float)new_width,
                        (float)new_height
                    };
                    gui_app.windows[i].width = new_width;
                    gui_app.windows[i].height = new_height;

                    sfView* view = sfView_createFromRect(visibleArea);
                    sfRenderWindow_setView(gui_app.windows[i].window, view);
                    sfView_destroy(view);

                    bbWindow_resizeWidgets(&gui_app, i, new_height, new_width);
                }
            }
        }


        bbWindows_draw(&gui_app);
        //bbWindows_display(&gui_app);

    }

    return 0;
}
