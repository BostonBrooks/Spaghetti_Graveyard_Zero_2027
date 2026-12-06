#include <stdlib.h>

#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/common/bbTerminal.h"

#define BB_END_OF_LIST UINT32_MAX

typedef struct {
    U32 start;
    U32 end;

    //size = end - start

    U32 next_smaller; //also used to store the next in empty_elements
    U32 prev_larger;

    U32 next_address; //Circular linked list
    U32 prev_address;

    bool allocated;
} bbHeap_element;


typedef struct bbHeap{

    U32 capacity; //The size of the space being shared

    bbHeap_element *elements; //array of elements in the heap
    U32 element_capacity; //size of the array of elements
    U32 empty_elements; //start of the list of elements with size = 0

    U32 largest; //largest empty slot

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

    element->next_smaller = BB_END_OF_LIST;
    element->prev_larger = BB_END_OF_LIST;

    element->next_address = BB_END_OF_LIST;
    element->prev_address = BB_END_OF_LIST;

    element->allocated = false;

    for (I32 i = 1; i < 8; i++) {

        bbHeap_element* element = heap->elements[i];
        *element = (bbHeap_element){0};
        element->next_address = i+1;

    }

    element->next_address = BB_END_OF_LIST;

}


///bbHeap_getEmpty calls realloc, pointers to elements will be invalidated
static U32 bbHeap_getEmpty(bbHeap* heap) {
    if (heap->empty_elements == BB_END_OF_LIST) {

        U32 num_elements = heap->element_capacity;

        bbAssert( num_elements != 0, "heap not initialised\n" );
        bbHeap_element* elements = realloc(heap->elements, 2*num_elements*sizeof(bbHeap_element));
        bbAssert( elements != NULL , "realloc failed\n");
        heap->elements = elements;

        bbAssert(num_elements < BB_END_OF_LIST / 2, "to many elements\n");
        heap->element_capacity = 2*num_elements;
        heap->empty_elements = num_elements;

        bbHeap_element* element ;
        for (U32 i = num_elements; i < num_elements*2; i++) {
            element = &heap->elements[i];
            *element = (bbHeap_element){0};
            element->next_address = i+1;
        }
        element->next_address = BB_END_OF_LIST;
    }
    bbHeap_element* element = &heap->elements[heap->empty_elements];
    U32 return_index = heap->empty_elements;
    heap->empty_elements = element->next_address;

    * element = (bbHeap_element){0};
    return return_index;

}

static bbFlag bbHeap_merge(bbHeap* heap,U32 left_element_index,U32 right_element_index) {
    bbAssert( heap != NULL , "passing null argument\n");
    bbAssert( left_element_index < heap->element_capacity, "index out of range\n" );
    bbAssert( right_element_index < heap->element_capacity, "index out of range\n" );
    bbAssert(right_element_index != left_element_index , "merging slot with itself\n" );

    bbHeap_element *left_element = &heap->elements[left_element_index];
    bbHeap_element *right_element = &heap->elements[right_element_index];

    bbAssert(left_element->allocated == false &&
        right_element->allocated == false,
        "merging slot already allocated\n");

    bbAssert( left_element->next_address == right_element_index &&
              right_element->prev_address == left_element_index,
              "prev/next mismatch\n" );
    bbAssert(left_element->end == right_element->start,
        "Trying to moerge two non-contiguous elements\n" );

    U32 next_element_index = right_element->next_address;

    bbAssert(next_element_index < heap->element_capacity ||
        next_element_index == BB_END_OF_LIST,
        "index out of range\n" );

    left_element->end = right_element->end;
    left_element->next_address = next_element_index;

    if (next_element_index != BB_END_OF_LIST) {
        bbHeap_element* next_element = &heap->elements[next_element_index];

        bbAssert(next_element->prev_address == right_element_index,
            "prev/next mismatch\n");
        next_element->prev_address = left_element_index;
    } else {
        bbAssert(heap->last == right_element_index,
            "last element mismatch\n");
        heap->last = left_element_index;
    }
    *right_element = (bbHeap_element){0};
    right_element->next_address = heap->empty_elements;
    heap->empty_elements = right_element_index;
    return bbSuccess;
}

static bbFlag bbHeap_split(bbHeap* heap, U32 element_index, U32 size, U32* Right_element_index) {

    bbAssert( heap != NULL , "passing null heap\n");
    bbAssert( element_index < heap->element_capacity,
        "index out of bounds\n");
    bbAssert( Right_element_index != NULL , "passing null Right_element_index output\n");

    U32 left_element_index = element_index;
    U32 right_element_index = bbHeap_getEmpty(heap);

    bbHeap_element* left_element = &heap->elements[left_element_index];

    bbAssert(size < left_element->end - left_element->start,
        "size too large\n");

    bbHeap_element* right_element = &heap->elements[right_element_index];

    U32 boundary = left_element->start+size;

    right_element->end = left_element->end;
    left_element->end = boundary;
    right_element->start = boundary;

    U32 following_element_index = left_element->next_address;

    left_element->next_address = right_element_index;
    right_element->prev_address = left_element_index;

    right_element->next_address = following_element_index;

    if (following_element_index == BB_END_OF_LIST) {
        bbAssert(heap->last == left_element_index,
            "heap.last mismatch\n");
        heap->last = right_element_index;
    } else {
        bbHeap_element* following_element = &heap->elements[following_element_index];

        bbAssert(following_element->prev_address == left_element_index,
            "next/prev mismatch\n");
        following_element->prev_address = right_element_index;
    }

    *Right_element_index = right_element_index;
    return bbSuccess;

}

static bbFlag bbHeap_freeList_add(bbHeap* heap, U32 element_index) {

    bbHeap_element* element = &heap->elements[element_index];
    U32 size = element->end - element->start;
    if (heap->largest == BB_END_OF_LIST) {
        heap->largest = element_index;
        element->next_smaller = element_index;
        element->prev_larger = element_index;
        return bbSuccess;
    }

    U32 list_element_index = heap->largest;
    bbHeap_element* list_element = &heap->elements[list_element_index];

    if (size >= list_element->end-list_element->start) {

    }

    while (list_element->end-list_element->start > size) {
        list_element_index = list_element->next_smaller;
        list_element = &heap->elements[list_element_index];



    }


}

static bbFlag bbHeap_freeList_remove(bbHeap* heap, U32 element_index) {
    bbAssert(heap != NULL , "passing null heap\n");
    bbAssert( element_index < heap->element_capacity,
        "index out of bounds\n");
    bbHeap_element* element = &heap->elements[element_index];

    U32 prev_index = element->prev_larger;
    U32 next_index = element->next_smaller;

    bbAssert(prev_index < heap->element_capacity &&
             next_index < heap->element_capacity,
             "index out of bounds\n");

    if (prev_index == element_index) {
        bbAssert(heap->largest == element_index &&
            next_index == element_index,
            "list pointer mismatch\n");
        heap->largest = BB_END_OF_LIST;
        element->prev_larger = BB_END_OF_LIST;
        element->next_smaller = BB_END_OF_LIST;

        return bbSuccess;
    }

    bbHeap_element* prev = &heap->elements[prev_index];
    bbHeap_element* next = &heap->elements[next_index];

    bbAssert(next->prev_larger == element_index &&
        prev->next_smaller == element_index,
        "prev/next mismatch\n");

    prev->next_smaller = next_index;
    next->prev_larger = prev_index;

    if (heap->largest == element_index) {
        heap->largest = prev_index;
    }


    element->prev_larger = BB_END_OF_LIST;
    element->next_smaller = BB_END_OF_LIST;

    return bbSuccess;
}


bbFlag bbHeap_alloc(
    bbHeap* heap,
    U32 size,
    U32* element_index);

bbFlag bbHeap_free(
    bbHeap* heap,
    U32 element_index) {

    bbHeap_element* element = &heap->elements[element_index];

    element->allocated = false;

    if (element->prev_address != BB_END_OF_LIST) {
        bbHeap_element* prev_element = &heap->elements[element->prev_address];
        if (prev_element->allocated == false) {


            //merge with element
        }
    }


}

bbFlag bbHeap_lookup(
    bbHeap* heap,
    U32 element_index,
    U32* start,
    U32* size) {
    bbAssert( heap != NULL , "passing null argument\n");
    bbAssert( start != NULL , "passing null argument\n");
    bbAssert( heap != NULL , "passing null argument\n");
    bbAssert( element_index < heap->element_capacity,
        "index out of bounds\n");


    bbHeap_element* element = &heap->elements[element_index];
    *start = element->start;
    *size = element->end - element->start;

    return bbSuccess;
}


