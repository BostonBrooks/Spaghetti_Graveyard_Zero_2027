#include "engine/gui/widgets/bbWidget_addDrawFunction.h"

bbFlag bbWidget_addDrawFunction_test(
    bbWidget* widget)  {
    bbFrame frame;
    bbHack("Drawfunction is hard coded\n");
    frame.draw_function = 0;

    bbArray_push(&widget->frames, frame);

    return bbSuccess;
}
