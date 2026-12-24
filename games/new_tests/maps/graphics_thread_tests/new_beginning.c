#include "engine/graphics/bbGraphics_app.h"
#include "engine/gui/bbGUI_app.h"
#include "engine/common/bbProfiling.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbDynamicArray.h"
#include "engine/graphics/batched_rendering/bbRenderTarget.h"
#include "engine/gui/events/bbGUI_Event.h"
#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

#include "engine/lua/bbLuaHelpers.h"
#include "engine/lua/bbLua_app.h"
#include "engine/lua/bbLua_graphics.h"
#include "engine/lua/bbLua_GUI.h"

#define BB_CALLBACK_IMPLEMENTATION
#include "engine/common/bbCallback.h"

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


    bbAssert(!bbWindow_new(
        &gui_app,0,
        480, 720,
        "MAIN"));

    bbGraphicsWindow_setUnimited(&graphics_app, 0);


    bbLua_doFile(lua_app.L, "lua_scripts/load_graphics.lua");
    bbLua_doFile(lua_app.L, "lua_scripts/load_viewport.lua");
    bbLua_dostring(lua_app.L, "resize_widgets2(0, 720, 480)");

    sfContext_setActive(graphics_app.default_context, sfTrue);
    {
        GLuint texture, framebuffer;

        glCreateTextures(GL_TEXTURE_2D, 1, &texture);

        glTextureStorage2D(
            texture, 1, GL_RGBA8, 64, 64);

        glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glCreateFramebuffers(1, &framebuffer);

        glNamedFramebufferTexture(
            framebuffer,
            GL_COLOR_ATTACHMENT0,
            texture,
            0);

        bbAssert(
            glCheckNamedFramebufferStatus(framebuffer, GL_FRAMEBUFFER)
            == GL_FRAMEBUFFER_COMPLETE);

        const float blue[] = {0.f, 0.f, 1.f, 1.f};

        glClearNamedFramebufferfv(
            framebuffer, GL_COLOR, 0, blue);

        bbHandle widget_ptr_handle;
        bbAssert(
            !bbDictionary_lookup(
                gui_app.widgets.dict,
                "ROOT",
                &widget_ptr_handle,
                NULL)
        );

        bbAssert(!
            bbWidget_addDrawFunction_viewport(
                &gui_app.draw_functions,
                widget_ptr_handle.ptr,
                texture)
        );
    }

    {
        GLuint texture, framebuffer;

        glCreateTextures(GL_TEXTURE_2D, 1, &texture);

        glTextureStorage2D(
            texture, 1, GL_RGBA8, 64, 64);

        glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glCreateFramebuffers(1, &framebuffer);

        glNamedFramebufferTexture(
            framebuffer,
            GL_COLOR_ATTACHMENT0,
            texture,
            0);

        bbAssert(
            glCheckNamedFramebufferStatus(framebuffer, GL_FRAMEBUFFER)
            == GL_FRAMEBUFFER_COMPLETE);

        const float red[] = {1.f, 0.f, 0.f, 0.5f};

        glClearNamedFramebufferfv(
            framebuffer, GL_COLOR, 0, red);

        bbHandle widget_ptr_handle;
        bbAssert(
            !bbDictionary_lookup(
                gui_app.widgets.dict,
                "CHILD",
                &widget_ptr_handle,
                NULL)
        );

        bbAssert(!
            bbWidget_addDrawFunction_viewport(
                &gui_app.draw_functions,
                widget_ptr_handle.ptr,
                texture)
        );
    }
    printf("Widget successfully spawned\n");


    bbProfiling_stopClock(load_time);

    while (1)
    //for (U32 i = 0; i < 100; i++)
    {
        bbGraphicsEvent event;
        while (bbGraphics_pollEvent(&graphics_app, &event) == bbSuccess)
        {
            bbGUI_handleEvent(&gui_app, &event);
        }

        bbProfiling_accumulateCounter(sprites_drawn, 10000);
        bbProfiling_startClock(draw_time);
        bbWindows_draw(&gui_app);
        bbProfiling_stopClock(draw_time);

        bbGraphicsWindows_drawViewport(&graphics_app);

        bbProfiling_startClock(batch_time);
        bbGraphicsWindows_batch(&graphics_app);
        bbProfiling_stopClock(batch_time);

        bbProfiling_startClock(render_time);
        bbGraphicsWindows_render(&graphics_app);
        bbProfiling_stopClock(render_time);


        bbProfiling_startClock(display_time);
        bbGraphicsWindows_display(&graphics_app);
        bbProfiling_stopClock(display_time);
    }


    bbProfiling_printCounter(sprites_drawn);
    bbProfiling_printClock(load_time);
    bbProfiling_printClock(draw_time);
    bbProfiling_printClock(batch_time);
    bbProfiling_printClock(render_time);
    bbProfiling_printClock(display_time);



}
