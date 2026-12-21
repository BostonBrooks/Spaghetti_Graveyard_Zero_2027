

#ifndef BB_PROFILING_H
#define BB_PROFILING_H
#include "engine/common/bbDiagnostics.h"
#include <time.h>
#include "bbIntTypes.h"

typedef struct bbProfiling_counter {
    U64 counter;
    U64 accumulated;
} bbProfiling_counter;

#define bbProfiling_newCounter(name) \
    bbProfiling_counter name##_bb_counter = {0}



#define bbProfiling_accumulateCounter(name, increment) \
    do { \
        name##_bb_counter.accumulated+= (increment);\
        name##_bb_counter.counter++;\
    } while(0)

#define bbProfiling_incrementCounter(name) \
    bbProfiling_accumulateCounter(name, 1)

#define bbProfiling_resetCounter(name) \
    name##_counter = {0}


#define bbProfiling_printCounter(name) \
        printf("bbProfiling: %s: %" PRIu64 \
            " accumulated in %" PRIu64 " samples\n" , \
            #name, name##_bb_counter.accumulated,name##_bb_counter.counter); \


typedef struct bbProfiling_clock {
    U64 accumulated_time;
    struct timespec start_time;
    U64 counter;
} bbProfiling_clock;

#define bbProfiling_newClock(name) \
    bbProfiling_clock name##_bb_clock = {0}

#define bbProfiling_startClock(name) \
    bbAssert(clock_gettime(CLOCK_MONOTONIC, &name##_bb_clock.start_time) == 0); \
    name##_bb_clock.counter++



#define bbProfiling_stopClock(name) \
    do{\
    struct timespec end_time; \
    bbAssert(clock_gettime(CLOCK_MONOTONIC, &end_time) == 0); \
    U64 elapsed_ns = (end_time.tv_sec - name##_bb_clock.start_time.tv_sec) * 1000000000LL + \
        (end_time.tv_nsec - name##_bb_clock.start_time.tv_nsec);\
    name##_bb_clock.accumulated_time += elapsed_ns;\
    } while (0)

#define bbProfiling_printClock(name) \
    do { \
        U64 accumulated_time = name##_bb_clock.accumulated_time; \
        double accumulated_seconds = \
            (double)accumulated_time / 1000000000.0; \
        printf("bbProfiling: %s: %f seconds accumulated in %" PRIu64 " intervals\n", \
            #name, accumulated_seconds, name##_bb_clock.counter); \
    } while (0)


#endif //BB_PROFILING_H