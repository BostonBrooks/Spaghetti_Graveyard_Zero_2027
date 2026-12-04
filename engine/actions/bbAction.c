#include "engine/actions/bbAction.h"

#include "bbAction_serialise.h"
#include "engine/common/bbString.h"
#include "engine/storage/segmented/bbSegmentedList_sort.h"


static bbFlag bbAction_alloc_fn(
    bbSegmentedPool* pool,
    void* object,
    void* cl
) {

    (void)pool;
    (void)cl;
    bbAction* action = object;

    action->header.action_queue = (bbList_element){0};
    action->header.all_actions = (bbList_element){0};
    return bbSuccess;
}

///Should be called after bbCore_init()
bbFlag bbActions_init(bbCore* core, bbActions* actions) {

    bbSegmentedPool* pool;

    bbFlag flag = bbSegmentedPool_new(
        &pool,
        sizeof(bbAction),
        alignof(bbAction),
        1024,
        123,
        bbAction_alloc_fn,
        NULL);

    if (flag != bbSuccess) {return flag;}

    actions->pool = pool;

    flag = bbSegmentedList_init(
        &actions->all_actions,
        actions->pool,
        offsetof(bbAction, header.all_actions),
        122,
        NULL);

    if (flag != bbSuccess) {
        bbSegmentedPool_delete(&actions->pool);
        actions->pool = NULL;
        return flag;
    }

    flag = bbSegmentedList_init(
        &actions->action_queue,
        actions->pool,
        offsetof(bbAction, header.action_queue),
        121,
        NULL);

    if (flag != bbSuccess) {
        bbSegmentedPool_delete(&actions->pool);
        actions->pool = NULL;
        actions->action_queue = (bbSegmentedList){0};
        return flag;
    }

    flag = bbSegmentedList_init(
        &actions->temp_lifo,
        actions->pool,
        offsetof(bbAction, header.action_queue),
        120,
        NULL);

    if (flag != bbSuccess) {
        bbSegmentedPool_delete(&actions->pool);
        actions->pool = NULL;
        actions->all_actions = (bbSegmentedList){0};
        actions->action_queue = (bbSegmentedList){0};
        return flag;
    }

    actions->action_functions = NULL;
    actions->num_action_functions = 0;
    actions->core = core;
    actions->record_file = NULL;
    actions->replay_file = NULL;
    actions->replay_next_valid = false;
    core->actions = actions;

    return bbSuccess;
}


bbFlag bbActions_request(
    bbActions* actions,
    bbAction* action)
{
    if (actions->record_file != NULL) {
        if (action->header.source == bbActionSource_fromNetwork ||
            action->header.source == bbActionSource_fromUser) {
            bbAction_toFile(actions->record_file,action);
        }

    }

    BB_PROFILE_INC(actions_received);
    if (action->header.status == bbAction_Local) {
        bbAction* action_element;
        bbSegmentedPool_alloc(actions->pool,NULL,(void**)&action_element);

        //*action_element = *action; doesnt work because it nukes
        // action_element->header.action_queue.list_id;

        action_element->header.sender = action->header.sender;
        action_element->header.collision = action->header.collision;
        action_element->header.created_tick = action->header.created_tick;
        action_element->header.act_tick = action->header.act_tick;
        action_element->header.status = action->header.status;
        action_element->header.type = action->header.type;
        action_element->data_type = action->data_type;
        bbStr_setStr(action_element->data.string, action->data.string, 128);


        bbSegmentedList_pushL(&actions->all_actions,action_element);
        bbSegmentedList_sortL(&actions->action_queue, bbAction_comparator,action_element);

        return bbSuccess;
    }

    bbNotImplemented();
}


I32 bbAction_comparator(
    void* object_A,
    void* object_B) {
    bbAction* action_A = (bbAction*)object_A;
    bbAction* action_B = (bbAction*)object_B;


    if (action_A->header.act_tick < action_B->header.act_tick) return -1;
    if (action_A->header.act_tick > action_B->header.act_tick) return  1;
    if (action_A->header.collision < action_B->header.collision) return -1;
    if (action_A->header.collision > action_B->header.collision) return 1;
    if (action_A->header.sender < action_B->header.sender) return -1;
    if (action_A->header.sender > action_B->header.sender) return 1;

    bbWarning(false,"Failed to enforce total ordering on actions\n");
    return 0;
}


bbFlag bbActions_destroy(bbActions* actions) {

    bbFlag flag;
    flag = bbSegmentedPool_delete(&actions->pool);
    bbAssert(flag == bbSuccess, "bbSegmentedPool_delete failed\n");
    free(actions->action_functions);
    actions->core->actions = NULL;
    *actions = (bbActions){0};
    return bbSuccess;

}

///Read actions from replay_file and put them in the action queue
bbFlag bbActions_read(bbActions* actions, bbTime read_until) {
    if (actions->replay_file == NULL) return bbSuccess;

    if (actions->replay_next_valid == true) {
        if (actions->replay_next.header.created_tick > read_until) {
            return bbSuccess;
        }
        actions->replay_next.header.source = bbActionSource_fromFile;
        bbFlag flag = bbActions_request(actions,&actions->replay_next);
        bbAssert(flag == bbSuccess, "bbActions_request failed\n");
        actions->replay_next_valid = false;
    }

    while (1) {
        bbAction action;
        bbFlag flag = bbAction_fromFile(actions->replay_file,&action);
        if (flag == bbEOF) return bbEOF;
        bbAssert(flag == bbSuccess, "bbAction_fromFile failed\n");

        action.header.source = bbActionSource_fromFile;

        if (action.header.created_tick > read_until) {
            actions->replay_next = action;
            actions->replay_next_valid = true;
            return bbSuccess;
        }

        flag = bbActions_request(actions,&action);
        bbAssert(flag == bbSuccess, "bbActions_request failed\n");
    }

}