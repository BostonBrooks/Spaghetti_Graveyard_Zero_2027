#include <stdlib.h>

#define BB_DIAGNOSTICS_IMPLEMENTATION
#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbFlag.h"
int main(void) {
    bbDebug("Hello World\n");
    exit(EXIT_SUCCESS);
}
