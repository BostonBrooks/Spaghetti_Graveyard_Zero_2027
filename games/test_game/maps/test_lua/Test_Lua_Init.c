#include "engine/gui/bbGUI.h"

int main(void)
{
    bbGUI_app gui_app;
    bbGUI_init(&gui_app);

    int flag = luaL_dostring(gui_app.lua.L, "gui.newEmpty('root')");

    if (flag != LUA_OK)
    {
        printf("Lua error: %s\n", lua_tostring(gui_app.lua.L, -1));
        lua_pop(gui_app.lua.L, 1);
    }

    sfSleep(sfSeconds(1.f));

    bbGUI_quit(&gui_app);

    return 0;
}

