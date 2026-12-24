#include "engine/graphics/events/bbGraphicsEvent.h"


bbFlag bbGraphics_pollEvent(bbGraphics_app* graphics_app, bbGraphicsEvent* event)
{
    sfEvent poll_event;
    for (U32 i = 0; i < BB_MAX_WINDOWS; i++)
    {
        while (1)
        {
            if (graphics_app->windows[i] == NULL) break;
            sfWindow* window = graphics_app->windows[i]->render_target.window;
            sfBool outcome = sfWindow_pollEvent(window, &poll_event);
            if (outcome == sfFalse) break;

            event->event = poll_event;
            event->window_index = i;
            return bbSuccess;
        }
    }

    return bbEmpty;
}