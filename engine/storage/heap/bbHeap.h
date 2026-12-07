#ifndef BB_HEAP_H
#define BB_HEAP_H
#include "engine/common/bbIntTypes.h"
#include <stdbool.h>
#include "engine/common/bbFlag.h"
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


typedef struct bbHeap {
    U32 capacity; //The size of the space being shared

    bbHeap_element *elements; //array of elements in the heap
    U32 element_capacity; //size of the array of elements
    U32 empty_elements; //start of the list of elements with size = 0

    U32 largest_index; //index of largest empty slot
    U32 largest_size; //size of largest empty slot

    U32 first; //any slot with smallest element.start
    U32 last; //any slot with largest element.start
} bbHeap;

bbFlag bbHeap_init(bbHeap *heap, U32 capacity);
bbFlag bbHeap_destroy(bbHeap* heap) ;

bbFlag bbHeap_alloc(
    bbHeap *heap,
    U32 size,
    U32 *element_index);



bbFlag bbHeap_free(
    bbHeap *heap,
    U32 element_index);

bbFlag bbHeap_lookup(
    bbHeap *heap,
    U32 element_index,
    U32 *start,
    U32 *size);

bbFlag bbHeap_integrity_check(bbHeap* heap);

#endif //BB_HEAP_H