    #include <stdio.h>
#include <string.h>
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
#include <stdlib.h>

#include "engine/common/bbTerminal.h"
#include "engine/lua/bbLuaHelpers.h"
static void lua_hello_world(void)
{
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);

    luaL_dostring(L, "print('Hello from Lua!')");

    lua_close(L);
}

static void lua_get_global(void)
{
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    luaL_dostring(L, "health = 100");

    lua_getglobal(L, "health");

    if (lua_isinteger(L,-1))
    {
        lua_Integer health = lua_tointeger(L, -1);
        printf("health = %lld\n", (long long)health);
    }
    lua_pop(L, 1);
    lua_close(L);


}

char lua_resize_widgets_str[]  =
        "function resize_widgets()\n"
        "    print(window_width, window_height)\n"
        "end\n";



static void lua_print_globals(void)
{
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);


    luaL_dostring(L,lua_resize_widgets_str);

    lua_pushinteger(L,720);
    lua_setglobal(L,"window_width");

    set_global_integer(L,"window_height",480);


    lua_getglobal(L,"resize_widgets");
    lua_pcall(L,0,0,0);



    lua_close(L);


}


char lua_multiply_str[]  =
    "function multiply(a, b)\n"
    "    return a * b\n"
    "end\n";


static void lua_multiply(void)
{
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);


    luaL_dostring(L,lua_multiply_str);

    lua_getglobal(L,"multiply");

    lua_pushinteger(L, 6);
    lua_pushinteger(L,7);

    if (lua_pcall(L,2,1,0) != LUA_OK)
    {
        fprintf(stderr,"%s\n", lua_tostring(L,-1));
        lua_pop(L,1);
    }

    lua_Integer result = lua_tointeger(L,-1);


    lua_pop(L,1);

    printf("expected result = 42, actual result = %lld\n", result);

    lua_close(L);
}

static int hello(lua_State* L)
{
    printf("Hello From C from Lua!\n");
    return 0;
}

static void lua_to_C(void)
{
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    lua_register(L,"hello",hello);
    luaL_dostring(L,"hello()");
    lua_close(L);
}


static void lua_test_macros(void)
{
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    lua_register(L,"hello",hello);
    bbLua_dostring(L,"hello()");
    lua_close(L);
}





int main(void)
{
    lua_hello_world();
    printf("hello from C!\n");
    lua_get_global();
    lua_print_globals();
    lua_multiply();
    lua_to_C();
    lua_test_macros();
    return 0;
}
/*
You've verified that you can:
- Create a Lua state from C.
- Load the Lua standard libraries.
- Execute Lua code.
- Destroy the Lua state cleanly.
I'd extend Test_Lua.c incrementally to test:
1. Reading a global Lua variable from C.
2. Calling a Lua function from C.
3. Calling a C function from Lua.
4. Loading and executing a .lua file.
5. Running two independent Lua states.
*/