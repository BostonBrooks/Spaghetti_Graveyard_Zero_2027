#include <stdio.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbIntTypes.h"
#include "engine/storage/segmented/bbSegmentedPool.h"

#include <stdio.h>

#define HAS_ARGS(...) (0 __VA_OPT__(+ 1))
#define SQUARE(x) ({ int v = (x); v * v; })

int main(void)
{
    printf("%d\n", HAS_ARGS());
    printf("%d\n", HAS_ARGS("Hello"));
    printf("%d\n", SQUARE(5));


    const char* string = bbFlag_getDescription(bbFail);

    printf("%s\n", string);

    exit(EXIT_SUCCESS);
}