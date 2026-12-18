#define BB_FLAG_IMPLEMENTATION
#include <stdio.h>

#include "engine/common/bbFlag.h"

bbFlag return_success()
{
    return bbSuccess;
}

int main (void)
{

    const char* description = bbFlag_getDescription(bbSuccess);

    printf("%s\n", description);

    return 0;

}