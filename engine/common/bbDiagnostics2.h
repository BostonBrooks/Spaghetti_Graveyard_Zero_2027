
//The new diagnostic macros work silently if no optional
//description is supplied. This is achieved using GNU17's
//__VA_OPT__ and __VA_ARGS__. Macros evaluate to values using
//GNU17's statement expressions


//for example, bbHere() prints the file and line number, etc
//bbDebug(...) prints the file and line number, etc and a
//diagnostic message. Using __VA_ARGS__ we can make bbDebug()
//perform the same function as bbHere()

// Statement expressions allow macros to act as inline filters.
//
// bbErr() evaluates its argument exactly once. If the
// resulting flag is of type bbFlagType_error, bbErr()
// returns that flag from the enclosing function.
// Otherwise, bbErr() evaluates to the original flag.
//
// An optional diagnostic message may be supplied.
// Without a message, error propagation is silent.

//bbTry does the same as bbErr, but the flag must be bbSuccess for the
//function to continue.

//bbTryGoto is like bbTry, but instead of returning the
//flag from the enclosing function, it jumps forward to some label
// The label identifies some cleanup code to execute if the argument
// evaluates to something other than bbSuccess

//bbAssert remains the same, but now we can write
//bbAssert(!function());
//to abort if the function doesnt evaluate to bbSuccess

//Macro	      Trigger	            Action
//bbErr	      Error-type flag	    Return flag
//bbTry	      Any non-success flag	Return flag
//bbTryGoto   Any non-success flag	Jump to cleanup label
//bbAssert	  False expression	    Abort

#ifndef BB_DIAGNOSTICS_H
#define BB_DIAGNOSTICS_H
#include <stdbool.h>
#include <stdint.h>
#include "engine/common/bbMacros.h"
#include "engine/timekeeping/bbTime.h"
#include <stdlib.h>
extern _Thread_local bool bbWarningsAreFatal;
extern _Thread_local  bool debug_off;
extern _Thread_local  char* thread;
extern bbTime test_time;

#ifdef _WIN32

#define bbFLock(stream)   _lock_file(stream)
#define bbFUnlock(stream) _unlock_file(stream)

#else

#define bbFLock(stream)   flockfile(stream)
#define bbFUnlock(stream) funlockfile(stream)

#endif


#define bbDebug(...)\
do {\
if(!debug_off){\
bbFLock(stdout);\
printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
"DEBUG", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
__VA_OPT__(printf(": ");)\
__VA_OPT__(printf(__VA_ARGS__);)\
    if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("\n");\
    }\
fflush(stdout);\
bbFUnlock(stdout);\
}\
} while(0)

#define bbHack(...)\
do {\
if(!debug_off){\
bbFLock(stdout);\
printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
"Hack: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
__VA_OPT__(printf(__VA_ARGS__);)\
    if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("This code is a hack, will be replaced later\n");\
    }\
fflush(stdout);\
bbFUnlock(stdout);\
}\
} while(0)

#define bbAssert(expression, ...)\
    do {\
if(!(expression)){\
bbFLock(stdout);\
printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
"ASSERT: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
__VA_OPT__(printf(__VA_ARGS__);)\
    if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("%s\n", #expression);\
    }\
fflush(stdout);\
bbFUnlock(stdout);\
abort();\
}\
} while(0)

#endif

#if defined(BB_DIAGNOSTICS_IMPLEMENTATION) && \
    !defined(BB_DIAGNOSTICS_IMPLEMENTED)
#define BB_DIAGNOSTICS_IMPLEMENTED

_Thread_local char* thread = "Unknown";
_Thread_local bool debug_off = false;
_Thread_local bool bbWarningsAreFatal = 1;
bbTime test_time;

#endif