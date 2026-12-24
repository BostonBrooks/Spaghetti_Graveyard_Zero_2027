
#ifndef BB_NEW_LUA_GUI_H
#define BB_NEW_LUA_GUI_H



#include "engine/common/bbFlag.h"
#include "engine/gui/bbGUI_app.h"


typedef struct resize_callback_context {
    bbGUI_app* gui_app;
    U32 i;
    U32 height;
    U32 width;
}resize_callback_context;

bbFlag bbLuaGUI_resizeWidgets_callback(void* context, bbCallback* cb);

bbFlag bbLuaGUI_register(bbLua_app* lua_app);

bbFlag bbLuaGUI_resizeWidgets(bbLua_app* lua_app, U32 i, U32 height, U32 width);
#endif //BB_NEW_LUA_GUI_H