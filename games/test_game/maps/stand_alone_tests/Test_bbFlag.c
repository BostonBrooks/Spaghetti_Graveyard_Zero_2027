#include <stdio.h>

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics2.h"
bbFlag return_success()
{
    return bbSuccess;
}

int main (void)
{

    const char* description = bbFlag_getDescription(bbSuccess);

    printf("%s\n", description);


    bbDebug();

    bbDebug("zero == 1\n");

    bbDebug("Magic number %d\n", 7);

    bbHack();

    bbHack("Hackey sack\n");

    bbAssert(false);

    return 0;

}