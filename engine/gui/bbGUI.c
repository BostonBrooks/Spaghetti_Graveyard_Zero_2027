

#include <stdlib.h>

#include "engine/dependencies/CSFML.h"
#include "engine/gui/bbGUI.h"
#include "engine/gui/bbWidgets_draw.h"
#include "engine/gui/bbGUI_registerLua.h"
#include "engine/common/bbDiagnostics.h"


bbFlag bbGUI_init(bbGUI_app* gui) {


    bbWindow* bb_windows = calloc(sizeof(bbWindow), BB_MAX_WINDOWS);
    bbAssert(bb_windows != NULL, "malloc failed\n");
    gui->windows = bb_windows;

    bbDrawFunctions_init(&gui->draw_functions);
    //moved to lua script
    //bbWindow_init(gui, 0, 480, 720, "MAIN");

    bbFlag flag = bbWidgets_init(gui,&gui->widgets);
    bbAssert(flag == bbSuccess, "bbWidgets_init() failed\n");
    flag = bbLuaGui_init(gui, &gui->lua);
    bbAssert(flag == bbSuccess, "bbLuaGui_init() failed\n");
    flag = bbLuaGUI_register(gui);
    return bbSuccess;
}



bbFlag bbGUI_quit(bbGUI_app* gui)
{
    bbNotImplemented();
}