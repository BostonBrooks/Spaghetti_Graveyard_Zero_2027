#ifndef BB_CORE_APP_H
#define BB_CORE_APP_H
#include "engine/actions/bbAction.h"

typedef enum {
    bbCoreMode_play,
    bbCoreMode_spectate,
    bbCoreMode_replay,
} bbCoreMode;


typedef struct bbCore_app {
    bbCore core;
    bbActions actions;
    FILE* record_or_rewind;
} bbCore_app;



#endif //BB_CORE_APP_H