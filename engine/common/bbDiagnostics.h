

//Macro	      Trigger	            Action
//bbErr	      Error-type flag	    Return flag
//bbTry	      Any non-success flag	Return flag
//bbTryGoto   Any non-success flag	Jump to cleanup label
//bbAssert	  False expression	    Abort

#ifndef BB_DIAGNOSTICS_H
#define BB_DIAGNOSTICS_H

//#define BB_ABORT_ON_ERROR

#include <stdbool.h>
#include <stdint.h>
#include "engine/common/bbMacros.h"
#include "engine/timekeeping/bbTime.h"
#include <stdlib.h>
#include <stdio.h>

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

#define bbPrintf(...)\
do {\
if(!debug_off){\
fprintf (stdout, "BB_PRINTF: ");\
fprintf(stdout, __VA_ARGS__);\
fflush(stdout);\
}\
} while(0)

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



#define bbHere() bbDebug()

#define bbNotImplemented(...)\
do {\
if(!debug_off){\
bbFLock(stdout);\
printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
"NOT IMPLEMENTED: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
__VA_OPT__(printf(__VA_ARGS__);)\
    if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("There should be code here, but it has not been implemented\n");\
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
"HACK: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
__VA_OPT__(printf(__VA_ARGS__);)\
    if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("This code is a hack, will be replaced later\n");\
    }\
fflush(stdout);\
bbFUnlock(stdout);\
}\
} while(0)

#define bbNotHere(...)\
do {\
/*if(!debug_off){*/\
bbFLock(stdout);\
printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
"NOT HERE: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
__VA_OPT__(printf(__VA_ARGS__);)\
    if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("This section should be unreachable\n");\
    }\
fflush(stdout);\
bbFUnlock(stdout);\
abort();\
/*)}*/\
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
int x = 0/1; /*abort()*/\
abort();\
}\
} while(0)


#define bbWarning(expression, ...)\
    do {\
    bool bb_condition_ = (expression); \
if(!debug_off && !(bb_condition_)){\
bbFLock(stdout);\
printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
"WARNING: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
__VA_OPT__(printf(__VA_ARGS__);)\
    if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("%s\n", #expression);\
    }\
fflush(stdout);\
bbFUnlock(stdout);\
if (bbWarningsAreFatal) {\
    abort();\
}\
}\
} while(0)

#ifdef BB_ABORT_ON_ERROR
#define BB_ERROR_ACTION(flag) abort()
#else
#define BB_ERROR_ACTION(flag) return (flag)
#endif


/// Inline filter that aborts or returns bbNullArgument
/// if expression evaluates to NULL.
/// When error propagation is enabled, the enclosing function
/// must have a return type compatible with bbFlag.
#define bbNotNull(expression, ...) \
 ({ \
    __auto_type bb_ptr_ = (expression); \
    if (bb_ptr_ == NULL) { \
      bbFLock(stdout);\
      printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
      "NULL POINTER: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
      __VA_OPT__(printf(__VA_ARGS__);)\
      if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("%s\n", #expression);\
      }\
      fflush(stdout);\
      bbFUnlock(stdout);\
      BB_ERROR_ACTION(bbNullArgument); \
    } \
    bb_ptr_; \
 })

/// Inline filter that aborts or propagates the returned flag
/// if expression does not evaluate to bbSuccess.
/// When error propagation is enabled, the enclosing function
/// must have a return type compatible with bbFlag.

#define bbTry(expression, ...) \
 do { \
    bbFlag bb_flag_ = (expression); \
    if (bb_flag_ != bbSuccess) { \
      bbFLock(stdout);\
      printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
      "BB_TRY FAILED: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
      __VA_OPT__(printf(__VA_ARGS__);)\
      if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("%s, %s\n", #expression, bbFlag_getDescription(bb_flag_));\
      }\
      fflush(stdout);\
      bbFUnlock(stdout);\
      BB_ERROR_ACTION(bb_flag_); \
    }\
 } while(0)

/// Inline filter that aborts or propagates the returned flag
/// if expression evaluates to a bbFlag of type bbFlagType_error.
/// When error propagation is enabled, the enclosing function
/// must have a return type compatible with bbFlag.

#define bbErr(expression, ...) \
({ \
    bbFlag bb_flag_ = (expression); \
    if (bbFlag_getType(bb_flag_) == bbFlagType_error) { \
      bbFLock(stdout);\
      printf ( "In FILE: %s, FUNCTION: %s, LINE: %d, THREAD: %s, TIME: %lu\n"\
      "BB_ERR FAILED: ", __FILE_NAME__, __func__, __LINE__, thread, test_time);\
      __VA_OPT__(printf(__VA_ARGS__);)\
      if (!BB_HAS_ARGS(__VA_ARGS__)) {\
        printf("%s, %s\n", #expression, bbFlag_getDescription(bb_flag_));\
      }\
      fflush(stdout);\
      bbFUnlock(stdout);\
      BB_ERROR_ACTION(bb_flag_); \
    }\
    bb_flag_;\
 })

#endif //BB_DIAGNOSTICS_H

#if defined(BB_DIAGNOSTICS_IMPLEMENTATION) && \
    !defined(BB_DIAGNOSTICS_IMPLEMENTED)
#define BB_DIAGNOSTICS_IMPLEMENTED

_Thread_local char* thread = "Unknown";
_Thread_local bool debug_off = false;
_Thread_local bool bbWarningsAreFatal = 1;
bbTime test_time;

#endif