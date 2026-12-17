#include "engine/common/bbFlag.h"
#define X(name, value, type, description) \
    [name] = {#name, type, description},

static const bbFlagInfo bbFlagTable[bbFlagCount] = {
    BB_FLAG_LIST(X)
};

#undef X

static const bbFlagInfo bbUnknownFlag = {
    "Unknown",
    bbFlagType_error,
    "Invalid bbFlag value"
};

const bbFlagInfo *bbFlag_getInfo(bbFlag flag)
{
    if ((unsigned)flag >= bbFlagCount)
        return &bbUnknownFlag;

    return &bbFlagTable[flag];
}

const char *bbFlag_getName(bbFlag flag)
{
    return bbFlag_getInfo(flag)->name;
}

const char *bbFlag_getDescription(bbFlag flag)
{
    return bbFlag_getInfo(flag)->description;
}

bbFlagType bbFlag_getType(bbFlag flag)
{
    return bbFlag_getInfo(flag)->type;
}