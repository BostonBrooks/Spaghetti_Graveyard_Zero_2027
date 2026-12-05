#include <stdlib.h>

#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/common/bbTerminal.h"

#define BB_END_OF_LIST UINT32_MAX;

typedef struct {
    U32 start;
    U32 end;

    //size = end - start

    U32 next_largest; //also used to store the next in empty_elements
    U32 prev_smallest;

    U32 next_address;
    U32 prev_address;

    bool allocated;
} bbHeap_element;


typedef struct bbHeap{

    U32 capacity; //The size of the space being shared

    bbHeap_element *elements; //array of elements in the heap
    U32 element_capacity; //size of the array of elements
    U32 empty_elements; //start of the list of elements with size = 0

    U32 largest; //largest empty slot
    U32 smallest; //smallest empty slot

    U32 first; //any slot with smallest element.start
    U32 last; //any slot with largest element.start
} bbHeap;

bbFlag bbHeap_init( bbHeap *heap, U32 capacity ) {

    *heap = (bbHeap){0};
    heap->capacity = capacity;
    bbHeap_element *elements = calloc( 8, sizeof(bbHeap_element) );

    bbAssert( elements != NULL , "calloc failed\n");

    heap->elements = elements;
    heap->element_capacity = 8;
    heap->empty_elements = 1;

    bbHeap_element* element = heap->elements[0];
    *element = (bbHeap_element){0};
    element->start = 0;
    element->end = capacity;

    element->next_largest = BB_END_OF_LIST;
    element->prev_smallest = BB_END_OF_LIST;

    element->next_address = BB_END_OF_LIST;
    element->prev_address = BB_END_OF_LIST;

    element->allocated = false;

    for (I32 i = 1; i < 8; i++) {

        bbHeap_element* element = heap->elements[i];
        *element = (bbHeap_element){0};
        element->next_largest = i+1;

    }

    element->next_largest = BB_END_OF_LIST;

}

bbFlag bbHeap_alloc(
    bbHeap* heap,
    U32 size,
    U32* element_index);

bbFlag bbHeap_free(
    bbHeap* heap,
    U32 element_index) {

}

bbFlag bbHeap_lookup(
    bbHeap* heap,
    U32 element_index,
    U32* start,
    U32* size) {
    bbAssert( heap != NULL , "passing null argument\n");
    bbAssert( start != NULL , "passing null argument\n");
    bbAssert( heap != NULL , "passing null argument\n");
    bbAssert( element_index < heap->element_capacity);


    bbHeap_element* element = heap->elements[element_index];
    *start = element->start;
    *size = element->start - element->end;

    return bbSuccess;
}


