#include "engine/actions/bbAction_serialise.h"

#include "engine/serialisation/bbFile.h"

bbFlag bbAction_toFile(FILE* file, bbAction* action) {

    bbAssert(file != NULL, "Passing null file\n");
    bbAssert(action != NULL, "Passing null action to file\n");

    bbFlag flag;
    flag = bbU32_toFile(file, action->header.source);
    bbAssert(flag == bbSuccess, "action->header.source to file failed\n");
    flag = bbU32_toFile(file, action->header.type);
    bbAssert(flag == bbSuccess, "action->header.type to file failed\n");
    flag = bbU32_toFile(file, action->header.status);
    bbAssert(flag == bbSuccess, "action->header.status to file failed\n");
    flag = bbU32_toFile(file, action->header.sender);
    bbAssert(flag == bbSuccess, "action->header.sender to file failed\n");
    flag = bbU32_toFile(file, action->header.collision);
    bbAssert(flag == bbSuccess, "action->header.collision to file failed\n");
    flag = bbI64_toFile(file, action->header.created_tick);
    bbAssert(flag == bbSuccess, "action->header.created_tick to file failed\n");
    flag = bbI64_toFile(file, action->header.act_tick);
    bbAssert(flag == bbSuccess, " action->header.act_tick to file failed\n");

    flag = bbU32_toFile(file, action->data_type);
    bbAssert(flag == bbSuccess, "action->data_type to file failed\n");

    switch (action->data_type) {
        case bbAction_data_string:
            flag = bbString_toFile(file, action->data.string);
            bbAssert(flag == bbSuccess,
                "action->data.string to file failed\n");
            break;
        default:
            bbNotHere();
    }


    return bbSuccess;

}
bbFlag bbAction_fromFile(FILE* file, bbAction* action) {

    bbAssert(file != NULL, "Passing null file\n");
    bbAssert(action != NULL, "Passing null action from file\n");

    U32 enum_value;

    bbFlag flag;
    flag = bbU32_fromFile(file, &enum_value);
    if (flag == bbEOF) return bbEOF;
    bbAssert(flag == bbSuccess, "action->header.type from file failed\n");
    bbAssert(enum_value < bbActionSource_num, "value out of enum range\n");
    action->header.source = enum_value;


    flag = bbU32_fromFile(file, &enum_value);
    if (flag == bbEOF) return bbEOF;
    bbAssert(flag == bbSuccess, "action->header.type from file failed\n");
    bbAssert(enum_value < bbActionType_num, "value out of enum range\n");
    action->header.type = enum_value;


    flag = bbU32_fromFile(file, &enum_value);
    if (flag == bbEOF) return bbEOF;
    bbAssert(flag == bbSuccess, "action->header.status from file failed\n");
    bbAssert(enum_value < bbAction_numStatus, "value out of enum range\n");
    action->header.status = enum_value;
    flag = bbU32_fromFile(file, &action->header.sender);
    if (flag == bbEOF) return bbEOF;
    bbAssert(flag == bbSuccess, "action->header.sender from file failed\n");
    flag = bbU32_fromFile(file, &action->header.collision);
    if (flag == bbEOF) return bbEOF;
    bbAssert(flag == bbSuccess, "action->header.collision from file failed\n");
    flag = bbI64_fromFile(file, &action->header.created_tick);
    if (flag == bbEOF) return bbEOF;
    bbAssert(flag == bbSuccess, "action->header.created_tick from file failed\n");
    flag = bbI64_fromFile(file, &action->header.act_tick);
    if (flag == bbEOF) return bbEOF;
    bbAssert(flag == bbSuccess, " action->header.act_tick from file failed\n");

    flag = bbU32_fromFile(file, &action->data_type);
    if (flag == bbEOF) return bbEOF;
    bbAssert(flag == bbSuccess, "action->data_type from file failed\n");

    switch (action->data_type) {
        case bbAction_data_string:
            flag = bbStringN_fromFile(
                file,
                action->data.string,
                sizeof(action->data.string));
            if (flag == bbEOF) return bbEOF;
            bbAssert(flag == bbSuccess,
                "action->data.string from file failed\n");
            break;
        default:
            bbAssert(false, "Unknown bbAction->data_type\n");
    }


    return bbSuccess;

}
