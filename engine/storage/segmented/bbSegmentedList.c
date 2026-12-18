#include "engine/storage/segmented/bbSegmentedList.h"
#include <stdlib.h>
#include "bbSegmentedPool_internal.h"
#include "engine/common/bbDiagnostics.h"

#define isNULL(A) ((A).system.generation == BB_POOL_NULL_GENERATION)

static U32 list_id_counter = 1;

U32 next_list_id(void) {
    if (list_id_counter == 0)
        list_id_counter = 1;

    return list_id_counter++;
}
bbFlag bbSegmentedList_init(
    bbSegmentedList* list,
    bbSegmentedPool* pool,
    size_t offset,
    I32 list_id,
    bbList_header* list_pointer
    ) {


    bbAssert(list != NULL, "Null list pointer\n");
    bbAssert(pool != NULL, "Null pool pointer\n");
    bbAssert(list_id != 0, "Invalid list id\n");

    list->offset_of = offset;
    list->pool = pool;

    if (list_pointer == NULL) {
        list->list.head = (bbHandle){0};
        list->list.tail = (bbHandle){0};
        list->list.list_id = list_id;
        list->list_pointer = &list->list;

    } else {
        list->list_pointer = list_pointer;
    }

    return bbSuccess;
}

bbFlag bbSegmentedList_insertBefore(
    bbSegmentedList* list,
    void* existing_element,
    void* new_element) {
    return bbSegmentedListHeader_insertBefore(
        list,list->list_pointer,existing_element,new_element);
}

bbFlag bbSegmentedListHeader_insertBefore(
    bbSegmentedList* list,
    bbList_header* header,
    void* existing_element,
    void* new_element) {

    bbAssert(list != NULL, "Null list pointer\n");
    bbAssert(header != NULL, "Null header pointer\n");
    bbAssert(existing_element != NULL, "Null existing element pointer\n");
    bbAssert(new_element != NULL, "Null new_element pointer\n");



    bbHandle new_handle;
    bbFlag flag = bbSegmentedPool_reverseLookup(list->pool, new_element, &new_handle);
    if (flag != bbSuccess) return flag;
    bbList_element* new_link = (bbList_element*)((U8*)new_element+list->offset_of);

    bbAssert(new_link->list_id == 0,
        "Element already in a list\n");

    bbHandle next_handle;
    flag = bbSegmentedPool_reverseLookup(list->pool, existing_element, &next_handle);
    if (flag != bbSuccess) return flag;
    bbList_element* next_link = (bbList_element*)((U8*)existing_element+list->offset_of);

    bbAssert(next_link->list_id == header->list_id,
        "Existing element belongs to another list\n");

    bbHandle prev_handle = next_link->prev;
    void* prev_object;
    flag = bbSegmentedPool_lookup(list->pool, prev_handle, &prev_object);
    if (flag != bbSuccess) return flag;
    bbList_element* prev_link = (bbList_element*)((U8*)prev_object+list->offset_of);

    new_link->prev = prev_handle;
    new_link->next = next_handle;
    new_link->list_id = header->list_id;

    prev_link->next = new_handle;
    next_link->prev = new_handle;

    if (bbHandle_equal(next_handle,header->head)) {
        header->head = new_handle;
    }

    return bbSuccess;
}

bbFlag bbSegmentedList_insertAfter(
    bbSegmentedList* list,
    void* existing_element,
    void* new_element) {
    return bbSegmentedListHeader_insertAfter(
        list,list->list_pointer,existing_element,new_element);
}

bbFlag bbSegmentedListHeader_insertAfter(
    bbSegmentedList* list,
    bbList_header* header,
    void* existing_element,
    void* new_element) {

    bbAssert(list != NULL, "Null list pointer\n");
    bbAssert(header != NULL, "Null header pointer\n");
    bbAssert(existing_element != NULL, "Null existing element pointer\n");
    bbAssert(new_element != NULL, "Null new_element pointer\n");

    bbHandle new_handle;
    bbFlag flag = bbSegmentedPool_reverseLookup(list->pool, new_element, &new_handle);
    if (flag != bbSuccess) return flag;
    bbList_element* new_link = (bbList_element*)((U8*)new_element+list->offset_of);

    bbAssert(new_link->list_id == 0,
        "Element already in a list\n");

    bbHandle prev_handle;
    flag = bbSegmentedPool_reverseLookup(list->pool, existing_element, &prev_handle);
    if (flag != bbSuccess) return flag;
    bbList_element* prev_link = (bbList_element*)((U8*)existing_element+list->offset_of);

    bbAssert(prev_link->list_id == header->list_id,
        "Existing element belongs to another list\n");

    bbHandle next_handle = prev_link->next;
    void* next_object;
    flag = bbSegmentedPool_lookup(list->pool, next_handle, &next_object);
    if (flag != bbSuccess) return flag;
    bbList_element* next_link = (bbList_element*)((U8*)next_object+list->offset_of);

    new_link->prev = prev_handle;
    new_link->next = next_handle;
    new_link->list_id = header->list_id;

    prev_link->next = new_handle;
    next_link->prev = new_handle;

    if (bbHandle_equal(prev_handle,header->tail)) {
        header->tail = new_handle;
    }

    return bbSuccess;
}

bbFlag bbSegmentedList_pushL(
    bbSegmentedList* list, void* element) {
    return bbSegmentedListHeader_pushL(
        list,list->list_pointer,element);
}

bbFlag bbSegmentedListHeader_pushL(
    bbSegmentedList* list,bbList_header* header, void* element) {
    bbAssert(list != NULL, "Null list pointer\n");
    bbAssert(element != NULL, "Null element\n");

    bbList_element* link = (bbList_element*)((U8*)element+list->offset_of);

    bbAssert(link->list_id == 0, "Element already in a list\n");
    bbAssert(isNULL(link->prev), "Element prev not null\n");
    bbAssert(isNULL(link->next), "Element next not null\n");

    bbHandle handle;
    bbFlag flag = bbSegmentedPool_reverseLookup(
        list->pool,element,&handle);
    if (flag != bbSuccess) return flag;



    if(isNULL( header->head)){
        bbAssert(isNULL( header->tail), "head/tail mismatch\n");
        link->prev = handle;
        link->next = handle;
        header->head = handle;
        header->tail = handle;


    } else {
        void* head_object;
        flag = bbSegmentedPool_lookup(list->pool, header->head, &head_object);
        if (flag != bbSuccess) return flag;

        bbSegmentedListHeader_insertBefore(list,header,head_object,element);

    }

    link->list_id = header->list_id;
    return bbSuccess;
}


bbFlag bbSegmentedList_pushR(bbSegmentedList* list, void* element) {
    return bbSegmentedListHeader_pushR(list, list->list_pointer,element);
}


bbFlag bbSegmentedListHeader_pushR(bbSegmentedList* list,bbList_header* header, void* element) {
    bbAssert(list != NULL, "Null list pointer\n");
    bbAssert(element != NULL, "Null element\n");

    bbList_element* link = (bbList_element*)((U8*)element+list->offset_of);

    bbAssert(link->list_id == 0, "Element already in a list\n");
    bbAssert(isNULL(link->prev), "Element prev not null\n");
    bbAssert(isNULL(link->next), "Element next not null\n");

    bbHandle handle;
    bbFlag flag = bbSegmentedPool_reverseLookup(
        list->pool,element,&handle);
    if (flag != bbSuccess) return flag;



    if(isNULL( header->head)){
        bbAssert(isNULL( header->tail), "head/tail mismatch\n");
        link->prev = handle;
        link->next = handle;
        header->head = handle;
        header->tail = handle;


    } else {
        void* tail_object;
        flag = bbSegmentedPool_lookup(list->pool, header->tail, &tail_object);
        if (flag != bbSuccess) return flag;

        bbSegmentedListHeader_insertAfter(list, header, tail_object,element);

    }

    link->list_id = header->list_id;
    return bbSuccess;
}

bbFlag bbSegmentedList_remove(bbSegmentedList* list, void* element) {
    return bbSegmentedListHeader_remove(list,list->list_pointer,element);
}

bbFlag bbSegmentedListHeader_remove(bbSegmentedList* list, bbList_header* header, void* element) {
    bbAssert(list != NULL, "Passing null list\n");
    bbAssert(element != NULL, "Passing null element\n");

    if (isNULL(header->head) || isNULL(header->tail)) {
        bbWarning(0==1, "Removing element from empty list\n");
        return bbNullHandle;
    }

    bbList_element* link = (bbList_element*)((U8*)element+list->offset_of);

    bbAssert(link->list_id == header->list_id,
        "link->list_id = %d, header->list_id = %d\n", link->list_id, header->list_id);

    bbHandle element_handle;
    bbFlag flag = bbSegmentedPool_reverseLookup(list->pool, element, &element_handle);
    if (flag != bbSuccess) return flag;

    if (bbHandle_equal(header->head, header->tail)) {

        bbAssert(bbHandle_equal(header->head, element_handle), "element/list head mismatch\n");

        header->head = (bbHandle){0};
        header->tail = (bbHandle){0};

    } else {
        void* prev_object;
        void* next_object;
        bbList_element* prev_link;
        bbList_element* next_link;


        flag = bbSegmentedPool_lookup(list->pool, link->prev, &prev_object);
        if (flag != bbSuccess) return flag;

        flag = bbSegmentedPool_lookup(list->pool, link->next, &next_object);
        if (flag != bbSuccess) return flag;

        prev_link = (bbList_element*)((U8*)prev_object+list->offset_of);
        next_link = (bbList_element*)((U8*)next_object+list->offset_of);

        bbAssert(
            bbHandle_equal(prev_link->next, element_handle),
            "Previous element does not point to removed element\n");

        bbAssert(
            bbHandle_equal(next_link->prev, element_handle),
            "Next element does not point to removed element\n");

        prev_link->next = link->next;
        next_link->prev = link->prev;

        if (bbHandle_equal(element_handle, header->head))
            header->head = link->next;

        if (bbHandle_equal(element_handle, header->tail))
            header->tail = link->prev;
    }
    link->list_id = 0;
    link->prev = (bbHandle){0};
    link->next = (bbHandle){0};

    return bbSuccess;
}

bbFlag bbSegmentedList_popL(bbSegmentedList* list,  void** element) {
    return bbSegmentedListHeader_popL(list,list->list_pointer,element);
}

bbFlag bbSegmentedListHeader_popL(bbSegmentedList* list,bbList_header* header,  void** element) {

    bbAssert(list != NULL, "Passing null list\n");
    bbAssert(element != NULL, "Passing null return reference\n");

    *element = NULL;


    //List Empty
    if (isNULL(header->head)){
        bbAssert(isNULL(header->tail), "head / tail mismatch\n");

        return bbEmpty;
    }

    void* head_object;
    void* tail_object;
    bbFlag flag = bbSegmentedPool_lookup(list->pool, header->head, &head_object);
    if (flag != bbSuccess) return flag;
    flag = bbSegmentedPool_lookup(list->pool, header->tail, &tail_object);
    if (flag != bbSuccess) return flag;
    bbList_element* head_link = (bbList_element*)((U8*)head_object+list->offset_of);
    bbList_element* tail_link = (bbList_element*)((U8*)tail_object+list->offset_of);

    bbAssert(head_link->list_id == header->list_id,
         "Head belongs to another list\n");

    if (head_object == tail_object) {
        // One element
        header->head = (bbHandle){0};
        header->tail = (bbHandle){0};


    } else {
        // More than one element

        bbHandle head_link_next = head_link->next;
        void* new_head_object;
        flag = bbSegmentedPool_lookup(list->pool,head_link_next,&new_head_object);

        if (flag!= bbSuccess) return flag;
        bbList_element* new_head_link = (bbList_element*)((U8*)new_head_object+list->offset_of);

        header->head = head_link_next;
        new_head_link->prev = header->tail;
        tail_link->next = header->head;
    }


    head_link->list_id = 0;
    head_link->prev = (bbHandle){0};
    head_link->next = (bbHandle){0};

    *element = head_object;

    return bbSuccess;
}

bbFlag bbSegmentedList_popR(bbSegmentedList* list,  void** element) {
    return bbSegmentedListHeader_popR(list,list->list_pointer,element);
}


bbFlag bbSegmentedListHeader_popR(bbSegmentedList* list,bbList_header* header,  void** element) {

    bbAssert(list != NULL, "Passing null list\n");
    bbAssert(element != NULL, "Passing null return reference\n");

    *element = NULL;


    //List Empty
    if (isNULL(header->head)){
        bbAssert(isNULL(header->tail), "head / tail mismatch\n");

        return bbEmpty;
    }

    void* head_object;
    void* tail_object;
    bbFlag flag = bbSegmentedPool_lookup(list->pool, header->head, &head_object);
    if (flag != bbSuccess) return flag;
    flag = bbSegmentedPool_lookup(list->pool, header->tail, &tail_object);
    if (flag != bbSuccess) return flag;
    bbList_element* head_link = (bbList_element*)((U8*)head_object+list->offset_of);
    bbList_element* tail_link = (bbList_element*)((U8*)tail_object+list->offset_of);

    bbAssert(head_link->list_id == header->list_id,
         "Head belongs to another list\n");

    if (head_object == tail_object) {
        // One element
        header->head = (bbHandle){0};
        header->tail = (bbHandle){0};


    } else {
        // More than one element

        bbHandle tail_link_prev = tail_link->prev;
        void* new_tail_object;
        flag = bbSegmentedPool_lookup(list->pool,tail_link_prev,&new_tail_object);

        if (flag!= bbSuccess) return flag;
        bbList_element* new_tail_link = (bbList_element*)((U8*)new_tail_object+list->offset_of);

        header->tail = tail_link_prev;
        new_tail_link->next = header->head;
        head_link->prev = header->tail;
    }


    tail_link->list_id = 0;
    tail_link->prev = (bbHandle){0};
    tail_link->next = (bbHandle){0};

    *element = tail_object;

    return bbSuccess;
}

bbFlag bbSegmentedList_peekL(bbSegmentedList* list, void** element) {
    bbHandle handle = list->list_pointer->head;
    bbFlag flag = bbSegmentedPool_lookup(list->pool, handle, element);
    if (flag == bbNullHandle) return bbEmpty;
    return flag;
}
bbFlag bbSegmentedListHeader_peekL(bbSegmentedList* list, bbList_header* header, void** element) {
    bbHandle handle = header->head;
    bbFlag flag = bbSegmentedPool_lookup(list->pool, handle, element);
    if (flag == bbNullHandle) return bbEmpty;
    return flag;
}

bbFlag bbSegmentedList_peekR(bbSegmentedList* list, void** element) {
    bbHandle handle = list->list_pointer->tail;
    bbFlag flag = bbSegmentedPool_lookup(list->pool, handle, element);
    if (flag == bbNullHandle) return bbEmpty;
    return flag;
}
bbFlag bbSegmentedListHeader_peekR(bbSegmentedList* list, bbList_header* header, void** element) {
    bbHandle handle = header->tail;
    bbFlag flag = bbSegmentedPool_lookup(list->pool, handle, element);
    if (flag == bbNullHandle) return bbEmpty;
    return flag;
}


bbFlag bbSegmentedList_getPrev(
    bbSegmentedList* list,
    void* this_element,
    void** prev_element) {
    return bbSegmentedListHeader_getPrev(
        list, list->list_pointer, this_element, prev_element);
}

bbFlag bbSegmentedListHeader_getPrev(
    bbSegmentedList* list,
    bbList_header* header,
    void* this_element,
    void** prev_element)


{
    if (prev_element == NULL) {return bbNullHandle;}
    *prev_element = NULL;
    bbList_element* this_link = (bbList_element*)((U8*)this_element+list->offset_of);

    if (this_link->list_id != header->list_id)
    {
        bbWarning(false, "Performing a list operation on a member not in the list\n");
        return bbFail;
    }

    bbHandle this_handle;
    bbFlag flag = bbSegmentedPool_reverseLookup(list->pool, this_element, &this_handle);
    if (flag != bbSuccess) return flag;

    if (bbHandle_equal(this_handle, header->head)) return bbEmpty;



    bbHandle prev_handle = this_link->prev;
    void* prev_object;
    flag = bbSegmentedPool_lookup(list->pool, prev_handle, &prev_object);
    if (flag != bbSuccess) return flag;

    *prev_element = prev_object;

    return  bbSuccess;


}

bbFlag bbSegmentedList_getNext(
    bbSegmentedList* list,
    void* this_element,
    void** next_element)
{
    return bbSegmentedListHeader_getNext(
        list, list->list_pointer, this_element, next_element);

}

bbFlag bbSegmentedListHeader_getNext(
    bbSegmentedList* list,
    bbList_header* header,
    void* this_element,
    void** next_element) {

    if (next_element == NULL) {return bbNullHandle;}
    *next_element = NULL;
    bbList_element* this_link = (bbList_element*)((U8*)this_element+list->offset_of);

    if (this_link->list_id != header->list_id)
    {
        bbWarning(false, "Performing a list operation on a member not in the list\n");
        return bbFail;
    }

    bbHandle this_handle;
    bbFlag flag = bbSegmentedPool_reverseLookup(list->pool, this_element, &this_handle);
    if (flag != bbSuccess)
    {
        return flag;
    }

    if (bbHandle_equal(this_handle, header->tail))
    {
        return bbEmpty;
    }


    bbHandle next_handle = this_link->next;
    void* next_object;
    flag = bbSegmentedPool_lookup(list->pool, next_handle, &next_object);
    if (flag != bbSuccess)
    {
        return flag;
    }
    *next_element = next_object;

    return  bbSuccess;

}
