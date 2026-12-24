#ifndef BB_CALLBACK_H
#define BB_CALLBACK_H
#include "engine/common/bbFlag.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbDynamicArray.h"
typedef struct bbCallback bbCallback;

typedef bbFlag bbCallback_function(void* context, bbCallback* cb);
typedef bbFlag bbCallback_destructor(void* context, bbCallback* cb);


typedef struct bbCallback {
    bbCallback_function *func;
    bbCallback_destructor *destructor;
    bbHandle arg1;
    bbHandle arg2;
} bbCallback;

typedef bbDynamicArray(bbCallback) bbCallbackArray;

bbFlag bbCallback_execute(void* context, bbCallback* cb);
bbFlag bbCallback_destroy(void* context, bbCallback* cb);


#endif //BB_CALLBACK_H

#if defined(BB_CALLBACK_IMPLEMENTATION) && \
    !defined(BB_CALLBACK_IMPLEMENTED)
#define BB_CALLBACK_IMPLEMENTED


bbFlag bbCallback_execute(void* context, bbCallback* cb) {
    if (cb->func == NULL) {
        bbDebug("bbCallback_execute() called with NULL callback\n");
        return bbFail;
    }

    return cb->func(context,cb);
}

#endif //BB_DYNAMIC