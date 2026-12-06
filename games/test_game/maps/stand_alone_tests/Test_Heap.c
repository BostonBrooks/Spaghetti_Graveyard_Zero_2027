#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbTerminal.h"
#include "engine/storage/heap/bbHeap.h"

static void test_heap(void) {

    bbHeap heap;
    bbFlag flag = bbHeap_init(&heap, 128);
    bbAssert(flag == bbSuccess, "init failed\n");

    flag = bbHeap_integrity_check(&heap);
    U32 element_index;
    flag = bbHeap_alloc(&heap, 10, &element_index);
    flag = bbHeap_integrity_check(&heap);
    bbHere();
    flag = bbHeap_alloc(&heap, 10, &element_index);
    flag = bbHeap_integrity_check(&heap);
    bbHere();
    flag = bbHeap_alloc(&heap, 10, &element_index);
    flag = bbHeap_integrity_check(&heap);
    bbHere();
    flag = bbHeap_alloc(&heap, 10, &element_index);
    flag = bbHeap_integrity_check(&heap);
    bbHere();
    flag = bbHeap_alloc(&heap, 10, &element_index);
    flag = bbHeap_integrity_check(&heap);
    bbHere();

    flag = bbHeap_integrity_check(&heap);

    printf("test_heap() passed\n");
}


int main (void) {
    test_heap();
    printf("all bbHeap tests passed\n");

    exit(0);
}