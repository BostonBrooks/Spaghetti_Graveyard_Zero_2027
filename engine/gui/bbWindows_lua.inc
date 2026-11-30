static int bbLuaGui_initWindow(lua_State* L)
{

    bbLuaGui* luaGui =
        lua_touserdata(L, lua_upvalueindex(1));
    bbGUI_app* gui_app = luaGui->gui;

    U32 index  = (U32)luaL_checkinteger(L, 1);
    U32 height = (U32)luaL_checkinteger(L, 2);
    U32 width  = (U32)luaL_checkinteger(L, 3);

    const char* name = luaL_checkstring(L, 4);

    bbFlag flag = bbWindow_init(gui_app, index, height,
                               width, name);

    if (flag != bbSuccess)
        return luaL_error(L, "Failed to initialise window '%s'", name);

    return 0;
}