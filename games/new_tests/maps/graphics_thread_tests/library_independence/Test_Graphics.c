#include "engine/graphics/bbGraphics_app.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"


int main()
{


    bbGraphics_app graphics_app;

    bbAssert(!bbGraphics_init(&graphics_app,
                    1024,
                    4096,
                    2));


    printf("Theres no destructor for bbGraphics\n");
}
