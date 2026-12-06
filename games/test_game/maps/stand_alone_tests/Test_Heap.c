#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbTerminal.h"
#include "engine/storage/heap/bbHeap.h"

static void test_heap(void) {

    bbHeap heap;
    bbFlag flag = bbHeap_init(&heap, 128);
    bbAssert(flag == bbSuccess, "init failed\n");

    U32 element_index;
    flag = bbHeap_alloc(&heap, 200, &element_index);
    bbAssert(flag == bbFull, "element was too large for heap\n");


    printf("test_heap() passed\n");
}


int main (void) {
    test_heap();
    printf("all bbHeap tests passed\n");

    exit(0);
}