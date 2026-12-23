#include <stdio.h>

#include "engine/common/bbString.h"
#include "engine/common/bbDiagnostics.h"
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

    bbLuaGraphics_register(&graphics_app, gui_app.lua.L);


    bbGraphics_init(&graphics_app,1024,4096,2);

    U32 default_textures_int;

    bbTextures* textures;
    bbGraphics_newTextures(
        &graphics_app,
        &textures,
        &default_textures_int,
        NO_INDEX,
        "default",
        "graphics");

    bbTexture_register(textures, "CHERRY", "CherryBlossom.png");

    bbTexture_ref cherry;
    bbTexture_acquire(textures, "CHERRY", &cherry);

    /////////////////////////////////////////////
    printf("Initialising sprites\n");

    bbWidgetSprites* sprites;

    bbGraphics_newWidgetSprites(
    &graphics_app,
    &sprites,
    NULL,
    default_textures_int,
    NO_INDEX,
    "default");

    bbWidgetSprite_register(
        sprites, "CHERRY_SPRITE", "CHERRY",
        (bbPixelRect){0, 0, 320, 400},
        (bbPixelRect){0, 0, 320, 400});

    /////////////////////////////////////////////
    printf("Initialising widgets\n");

    bbLua_dostring(gui_app.lua.L, "load_widgets()");
    bbLua_dostring(gui_app.lua.L, "resize_widgets()");

    bbWidgets_list(&gui_app,NULL);


    /////////////////////////////////////////////
    printf("setting drawfunction\n");

    bbWidget* widget;
    bbHandle widget_handle;
    bbFlag flag = bbDictionary_lookup(gui_app.widgets.dict, "CHILD",&widget_handle,NULL);
    bbAssert(flag == bbSuccess, "bbDictionary_lookup failed\n");

    widget = widget_handle.ptr;
    widget->frames[0].draw_function = 1;

    bbWidgetSprite_ref sprite_ref;
    flag = bbWidgetSprite_getRef(sprites,&sprite_ref,"CHERRY_SPRITE");
    bbAssert(flag == bbSuccess, "bbWidgetSprite_getRef failed\n");
    widget->frames->widget_sprite = sprite_ref;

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
