#include "engine/common/bbProfiling.h"

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

bbProfiling_newClock(continuous);
bbProfiling_newClock(stop_start);
bbProfiling_newCounter(counter);
int main(void) {
    bbProfiling_startClock(continuous);

    for (U32 i = 0; i < 1000000; i++) {
        bbProfiling_startClock(stop_start);
        bbProfiling_stopClock(stop_start);
        bbProfiling_incrementCounter(counter);
    }

    bbProfiling_stopClock(continuous);
    bbProfiling_printClock(stop_start);
    bbProfiling_printClock(continuous);
    bbProfiling_printCounter(counter)
}