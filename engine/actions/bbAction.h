#ifndef BB_ACTION_H
#define BB_ACTION_H

#include "engine/common/bbIntTypes.h"
#include "engine/core/bbCore.h"
#include "engine/storage/segmented/bbSegmentedList.h"
#include "engine/timekeeping/bbTime.h"

typedef struct bbActions bbActions;
typedef struct bbNetwork bbNetwork;
typedef enum
{
    bbActionType_setString,
    bbActionType_num,
} bbAction_type;

typedef enum {
    bbActionSource_fromUser,
    bbActionSource_fromNetwork,
    bbActionSource_fromCore,
    bbActionSource_fromFile,
    bbActionSource_num,
} bbAction_source;


typedef enum
{
    //spawned by a bbInstruction, can be unspawned by an undo instruction
    bbAction_Internal,
    //spawned deterministically, cannot be unspawned
    bbAction_Local,
    //Send to server and then speculatively execute locally
    bbAction_Speculative,
    //Send to server then wait for response
    bbAction_Wait,
    //Received from server, action accepted
    bbAction_Accept,
    //Received from server, accepted with modification
    bbAction_Modify,
    //Receive from server, undo action and discard
    bbAction_Deny,
    //How did we get here?
    bbAction_Unknown,
    //Array index out of bounds:
    bbAction_numStatus,
} bbAction_status;

typedef struct
{
    bbAction_source source;
    bbAction_type type;
    bbAction_status status;
    U32 sender;
    U32 collision;
    bbTime created_tick;
    bbTime act_tick;

    bbList_element action_queue;
    bbList_element all_actions;
} bbAction_header;

typedef union
{
    char string[128];
} bbAction_data;

typedef enum {
    bbAction_data_string,
} bbAction_data_type;

typedef struct
{
    bbAction_header header;
    bbAction_data_type data_type;
    bbAction_data data;
} bbAction;

typedef  bbFlag bbAction_fn(bbCore* core, bbAction* action);

typedef struct bbActions
{
    bbSegmentedPool* pool;
    bbSegmentedList all_actions;
    bbSegmentedList action_queue;
    bbSegmentedList temp_lifo;
    bbAction_fn** action_functions;
    U32 num_action_functions;
    bbCore* core;
    bbNetwork* network;
    FILE* record_file;
    FILE* replay_file;

    //This is used when bbActions_read reads an action that isn't ready to be scheduled
    bbAction replay_next;
    bool replay_next_valid;
} bbActions;

///Should be called after bbCore_init()
bbFlag bbActions_init(bbCore* core, bbActions* actions);
///Supplied by the game developer, should be called after bbCore_init()
bbFlag bbActions_initFunctions(bbActions* actions);

bbFlag bbActions_destroy(bbActions* actions);

bbFlag bbActions_request(bbActions* actions, bbAction* action);

bbFlag bbActions_read(bbActions* actions, bbTime read_until);

I32 bbAction_comparator(
    void* object_A,
    void* object_B);

#endif //BB_ACTION_H