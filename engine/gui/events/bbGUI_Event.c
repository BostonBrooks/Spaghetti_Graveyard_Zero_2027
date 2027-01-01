#include "engine/gui/events/bbGUI_Event.h"

#include "engine/graphics/rendering_pipelines/bbRenderingPipeline_resizeWindow.h"
#include "engine/gui/windows/bbGUI_Window_resize.h"


bbFlag bbGUI_handleEvent(
    bbGUI_app* gui_app,
    bbGraphicsEvent* event)
{
    switch (event->event.type)
    {
    case sfEvtClosed:
        exit(0);
        break;

    case sfEvtResized:
        {
#ifdef BB_CSFML3
            U32 new_width = event->event.size.size.x;
            U32 new_height = event->event.size.size.y;
#else
            U32 new_width = event->event.size.width;
            U32 new_height = event->event.size.height;

#endif

            sfFloatRect visibleArea = {
                0.f, 0.f,
                (float)new_width,
                (float)new_height
            };

            bbRenderingPipeline_resizeWindow(gui_app->graphics_app, event->window_index, new_width, new_height);
            bbGUI_Window_resize(gui_app, event->window_index, new_width, new_height);
            bbGUI_Window_resizeWidgets(gui_app, event->window_index, new_width, new_height);
            break;
        }
    }

    return bbSuccess;
}
