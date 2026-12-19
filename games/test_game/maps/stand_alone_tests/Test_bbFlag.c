#include <stdio.h>

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

bbFlag test_function(void) {
    bbTry(bbFail);
}

bbFlag test_function2(void) {
    bbErr(bbContinue);
    bbErr(bbNullArgument);
}

bbFlag test_function3(void) {
    bbNotNull(NULL, "Task failed successfully\n");
}

int main (void)
{
    bool warnings_were_fatal = bbWarningsAreFatal;
    bbWarningsAreFatal = 0;

    const char* description = bbFlag_getDescription(bbSuccess);

    printf("%s\n", description);


    bbDebug();

    bbDebug("zero == 1\n");

    bbDebug("Magic number %d\n", 7);

    bbHack();

    bbHack("Hackey sack\n");

    //bbAssert(false);

    test_function();
    test_function2();
    test_function3();

    bbHack();
    bbNotImplemented();
    bbWarning(false);

    bbWarningsAreFatal = warnings_were_fatal;

    return 0;

}