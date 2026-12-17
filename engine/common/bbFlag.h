/// Most functions return a flag to indicate success/failure etc

#ifndef BB_FLAG_H
#define BB_FLAG_H

// the vast majority of functions return bbFlag, and other values are
// returned by reference.
// typedef enum {
//     bbSuccess, //Generic pass
//     bbFail, //Generic fail
//     bbFull, //Container full
//     bbEmpty, //Container empty
//     bbWrongSystem, // Handle belongs to another system
//     bbWrongGeneration, // Handle generation doesn't match the header
//     bbOutOfBounds, // Segment index exceeds the allocated segments
//     bbNull, // Handle has the reserved null generation
//     bbDoubleFree, // Freeing object not in use
//     bbNotAllocated,
//     bbMallocFailed,
//     bbContinue,
//     bbBreak,
//     bbSkipChildren,
//     bbRepeat,
//     bbFound,
//     bbNotFound,
//     bbEOF
//
// } bbFlag;


typedef enum {
    bbFlagType_success,
    bbFlagType_controlFlow,
    bbFlagType_error
} bbFlagType;

#define BB_FLAG_LIST(X)\
    X(bbSuccess,        0,   bbFlagType_success,        "Operation completed successfully")\
    X(bbFail,           1,   bbFlagType_error,          "General failure")\
    X(bbFull,           2,   bbFlagType_controlFlow,    "Adding to a full container")\
    X(bbEmpty,          3,   bbFlagType_controlFlow,    "Accessing an empty container")\
    X(bbWrongSystem,    4,   bbFlagType_error,          "Using bbHandle from a different pool")\
    X(bbWrongGeneration,5,   bbFlagType_error,          "Using a stale bbHandle")\
    X(bbOutOfBounds,    6,   bbFlagType_error,          "Using an index out of bounds")\
    X(bbNull,           7,   bbFlagType_error,          "Passing a null argument")\
    X(bbDoubleFree,     8,   bbFlagType_error,          "Trying to free a non-allocated pool element")\
    X(bbNotAllocated,   9,   bbFlagType_error,          "Trying to access a non-allocated pool element")\
    X(bbMallocFailed,   10,  bbFlagType_error,          "Primitive (malloc, calloc, realloc) allocation failure")\
    X(bbContinue,       11,  bbFlagType_controlFlow,    "Continue to next element in iteration")\
    X(bbBreak,          12,  bbFlagType_controlFlow,    "Break from iteration")\
    X(bbSkipChildren,   13,  bbFlagType_controlFlow,    "Skip child elements in tree iteration")\
    X(bbRepeat,         14,  bbFlagType_controlFlow,    "Repeat iteration with same element")\
    X(bbFound,          15,  bbFlagType_controlFlow,    "Found ie key found in dictionary")\
    X(bbNotFound,       16,  bbFlagType_controlFlow,    "Not found ie key not found in dictionary")\
    X(bbEOF,            17,  bbFlagType_controlFlow,    "Reached to end of a list")

#define X(name, value, type, description) name = value,

typedef enum {
    BB_FLAG_LIST(X)
    bbFlagCount
} bbFlag;

#undef X

typedef struct {
    const char *name;
    bbFlagType type;
    const char *description;
} bbFlagInfo;

#define X(name, value, type, description) \
    [name] = {#name, type, description},

static const bbFlagInfo bbFlagTable[bbFlagCount] = {
    BB_FLAG_LIST(X)
};

#undef X

static const bbFlagInfo *bbFlag_getInfo(bbFlag flag)
{
    if ((unsigned)flag >= bbFlagCount)
        return NULL;

    return &bbFlagTable[flag];
}

static const char* bbFlag_getName(bbFlag flag) {

    if ((unsigned)flag >= bbFlagCount)
        return NULL;
    return bbFlagTable[flag].name;
}


static const char* bbFlag_getDescription(bbFlag flag) {

    if ((unsigned)flag >= bbFlagCount)
        return NULL;
    return bbFlagTable[flag].description;
}


static const bbFlagType bbFlag_getType(bbFlag flag) {

    if ((unsigned)flag >= bbFlagCount)
        return NULL;
    return bbFlagTable[flag].type;
}

#endif // BB_FLAG_H

