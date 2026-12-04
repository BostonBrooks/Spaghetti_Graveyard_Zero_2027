#ifndef BB_ACTION_SERIALISE_H
#define BB_ACTION_SERIALISE_H
#include <stdio.h>

#include "bbAction.h"
#include "engine/common/bbFlag.h"


bbFlag bbAction_toFile(FILE* file, bbAction* action);
bbFlag bbAction_fromFile(FILE* file, bbAction* action);




#endif //BB_ACTION_SERIALISE_H