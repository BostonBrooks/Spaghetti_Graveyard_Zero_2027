

#include <stdlib.h>

#include "engine/dependencies/CSFML.h"
#include "engine/gui/bbGUI_app.h"
//#include "engine/gui/bbWidgets_draw.h"
//#include "engine/gui/bbGUI_registerLua.h"
#include "engine/common/bbDiagnostics.h"
#include "engine/graphics/bbGraphics_app.h"


bbFlag bbGUI_init(bbGUI_app* gui, bbGraphics_app* graphics_app) {


    *gui = (bbGUI_app){0};

    gui->graphics_app = graphics_app;
    //graphics_app->gui_app = gui;


    bbDrawFunctions_init(&gui->draw_functions);


    bbFlag flag = bbWidgets_init(gui,&gui->widgets);

    return bbSuccess;
}



bbFlag bbGUI_quit(bbGUI_app* gui)
{
    bbNotImplemented();

    return bbStub;
}