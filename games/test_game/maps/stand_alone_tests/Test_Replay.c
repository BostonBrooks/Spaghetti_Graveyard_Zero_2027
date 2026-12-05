
#include "engine/actions/bbAction.h"
#include "engine/actions/bbAction_instructions.h"
#include "engine/actions/bbAction_serialise.h"
#include "engine/common/bbString.h"
#include "engine/core/bbCore.h"
#include "engine/core/bbCore_integrity.h"
#include "engine/core/bbInstruction_internal.h"
#include "games/test_game/code/set_string.h"
U32 collision = 0;

static void test_replay(void) {

    BB_PROFILE_INIT();
    bool warnings_were_fatal = bbWarningsAreFatal;
    bbWarningsAreFatal = 0;
    bbFlag flag;
    bbCore core;
    bbCore_init(&core);    //Initialise dispatch table for instruction callbacks
    bbInstructions_init(&core);
    //Initialise table for comparing undo and redo instructions
    bbInstructionTable_initVirtual(&core.instruction_table);

    bbActions actions;
    bbActions_init(&core, &actions);
    bbActions_initFunctions(&actions);

    actions.record_file = tmpfile();

    printf("Begin test: record\n");

    for (U32 i = 0; i < 5; i++) {
        bbAction action;

        action.header.source = bbActionSource_fromUser;
        action.header.status = bbAction_Local;
        action.header.type = bbActionType_setString;
        action.header.sender = 0;
        action.header.collision = collision++;
        action.header.created_tick = i;
        action.header.act_tick = 1;
        action.data_type = bbAction_data_string;
        snprintf(action.data.string,
            sizeof(action.data.string),
            "Action %u created at tick %u",
            action.header.collision,
            i);

        bbActions_request(&actions, &action);

        flag = bbCI_checkActions(&core,i,bbInstructionSource_input,(bbHandle){0});
        bbAssert(flag == bbSuccess,"checkActions() returns  flag=%d\n", flag);
        flag = bbCore_react(&core);
        bbAssert(flag == bbSuccess,"bbCore_react() returns  flag=%d\n", flag);

        printf("Time = %u\n", i+1);
        flag = bbCI_setTime(&core, i+1, bbInstructionSource_input,(bbHandle){0});
        bbAssert(flag == bbSuccess,"bbCI_setTime() returns  flag=%d\n", flag);
        flag = bbCore_react(&core);
        bbAssert(flag == bbSuccess,"bbCore_react() returns  flag=%d\n", flag);

    }
    FILE* file = actions.record_file;
    actions.record_file = NULL;

    bbCore_destroy(&core);
    bbActions_destroy(&actions);

    bbCore_init(&core);    //Initialise dispatch table for instruction callbacks
    bbInstructions_init(&core);
    //Initialise table for comparing undo and redo instructions
    bbInstructionTable_initVirtual(&core.instruction_table);

    bbActions_init(&core, &actions);
    bbActions_initFunctions(&actions);

    bbAssert(fseek(file,0,SEEK_SET ) == 0,
        "fseek() failed\n");

    actions.replay_file = file;

    BB_PROFILE_PRINT();
    BB_PROFILE_INIT();

    bbStr_setStr(test_set_string, "String at the beginning of replay",128);

    printf("Continue test: replay\n");

    for (U32 i = 0; i < 5; i++) {


        bbActions_read(&actions, i);

        flag = bbCI_checkActions(&core,i,bbInstructionSource_input,(bbHandle){0});
        bbAssert(flag == bbSuccess,"checkActions() returns  flag=%d\n", flag);
        flag = bbCore_react(&core);
        bbAssert(flag == bbSuccess,"bbCore_react() returns  flag=%d\n", flag);

        printf("Time = %u\n", i+1);
        flag = bbCI_setTime(&core, i+1, bbInstructionSource_input,(bbHandle){0});
        bbAssert(flag == bbSuccess,"bbCI_setTime() returns  flag=%d\n", flag);
        flag = bbCore_react(&core);
        bbAssert(flag == bbSuccess,"bbCore_react() returns  flag=%d\n", flag);

    }
    actions.replay_file = NULL;
    fclose (file);

    bbCore_destroy(&core);
    bbActions_destroy(&actions);

    BB_PROFILE_PRINT();
    bbWarningsAreFatal = warnings_were_fatal;
    printf("End test\n");
}


int main(void) {
    test_replay();
    printf("test_replay passed\n");
}