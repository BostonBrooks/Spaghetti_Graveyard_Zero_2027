
#include "engine/gui/bbGUI_app.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#include "engine/common/bbDynamicArray.h"


int main()
{


    bbGUI_app gui_app;

    bbGUI_init(&gui_app,NULL);

    printf("Theres no destructor for bbGUI\n");
}
