#include <stdio.h>

#include "engine/actions/bbAction.h"
#include "engine/actions/bbAction_instructions.h"
#include "engine/actions/bbAction_serialise.h"
#include "engine/core/bbCore_integrity.h"
#include "engine/core/bbInstruction_internal.h"

static U32 collision = 0;
static void test_toFile (void) {

    FILE* file = tmpfile();
    bbFlag flag;
    bbAction action;

    action.header.source = bbActionSource_fromFile;
    action.header.type = bbActionType_setString;
    action.header.status = bbAction_Internal;
    action.header.sender = 193;
    action.header.collision = 37;
    action.header.created_tick = -1;
    action.header.act_tick = -70;
    action.data_type = bbAction_data_string;

    sprintf(action.data.string, "And the white hope, all are here" );

    flag = bbAction_toFile(file, &action);
    bbAssert(flag == bbSuccess, "bbAction_toFile() returned flag=%d\n", flag);

    bbAssert(fseek(file,0,SEEK_SET ) == 0,
        "fseek() failed\n");

    bbAction action2;

    flag = bbAction_fromFile(file, &action2);
    bbAssert(flag == bbSuccess, "bbAction_fromFile() returned flag=%d\n", flag);

    bbAssert(
    action2.header.source == action.header.source &&
    action2.header.type == action.header.type &&
    action2.header.status == action.header.status &&
    action2.header.sender == action.header.sender &&
    action2.header.collision == action.header.collision &&
    action2.header.created_tick == action.header.created_tick &&
    action2.header.act_tick == action.header.act_tick &&
    action2.data_type == action.data_type,
    "received action != sent action\n");

    printf("%s\n",action2.data.string );


    flag = bbAction_fromFile(file, &action2);
    bbAssert(flag == bbEOF, "bbAction_fromFile() returned flag=%d\n", flag);

    printf("test_toFile passed\n");
}

static void test_toCore (void) {

    bool warnings_were_fatal = bbWarningsAreFatal;
    bbWarningsAreFatal = 0;

    printf("Initializing core\n");
    bbCore core;
    bbCore_init(&core);
    //Initialise dispatch table for instruction callbacks
    bbInstructions_init(&core);
    //Initialise table for comparing undo and redo instructions
    bbInstructionTable_initVirtual(&core.instruction_table);

    void* ptr = bbI_checkActions_fn;
    void* ptr2 = core.instruction_functions[bbI_checkActions - bbInstruction_numTypes];
    bbAssert(ptr == ptr2, "Wrong value in function table lookup\n");


    bbActions actions;
    bbFlag flag = bbActions_init(&core, &actions);
    bbAssert(flag == bbSuccess,"bbActions_init() returns flag=%d\n", flag);
    bbActions_initFunctions(&actions);



    FILE* file = tmpfile();

    for (U32 i = 0; i < 70; i++) {
        bbAction action;

        action.header.source = bbActionSource_fromFile;
        action.header.status = bbAction_Local;
        action.header.type = bbActionType_setString;
        action.header.sender = 0;
        action.header.collision = collision++;
        action.header.created_tick = i;
        action.header.act_tick = i;
        action.data_type = bbAction_data_string;
        snprintf(action.data.string,
            sizeof(action.data.string),
            "action created with act_tick = %ld",
            action.header.act_tick);

        bbAction_toFile(file, &action);
    }


    bbAssert(fseek(file,0,SEEK_SET ) == 0,
        "fseek() failed\n");

    while (1) {
        bbAction action;
        bbFlag flag = bbAction_fromFile(file, &action);
        if (flag == bbEOF) break;
        bbActions_request(&actions,NULL,&action);
    }

    for (U32 i = 0; i < 70; i++) {
        flag = bbCI_setTime(&core, i, bbInstructionSource_input,(bbHandle){0});
        bbAssert(flag == bbSuccess,"bbCI_setTime() returns  flag=%d\n", flag);
        flag = bbCore_react(&core);
        bbAssert(flag == bbSuccess,"bbCore_react() returns  flag=%d\n", flag);

        flag = bbCI_checkActions(&core,i,bbInstructionSource_input,(bbHandle){0});
        bbAssert(flag == bbSuccess,"checkActions() returns  flag=%d\n", flag);
        flag = bbCore_react(&core);
        bbAssert(flag == bbSuccess,"bbCore_react() returns  flag=%d\n", flag);

         I64 act_tick;
         sscanf(test_set_string,"action created with act_tick = %ld",&act_tick);

        bbAssert(act_tick == i, "bad payload from bbAction\n");

    }

    //TODO read from file

    bbCore_react(&core);

    flag = bbActions_destroy(&actions);
    bbAssert(flag == bbSuccess,"bbActions_destroy() returns flag=%d\n", flag);

    flag = bbCore_destroy(&core);
    bbAssert(flag == bbSuccess,"bbCore_destroy() returns flag=%d\n", flag);

    bbWarningsAreFatal = warnings_were_fatal;
    printf("test_toCore passed\n");

}

int main(void) {
    test_toFile();
    test_toCore();

    printf("all serialisation of bbAction tests passed\n");
}