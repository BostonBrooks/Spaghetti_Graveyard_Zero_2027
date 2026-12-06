#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbTerminal.h"
#include "engine/storage/heap/bbHeap.h"

static void test_heap(void) {

    bbHeap heap;
    bbFlag flag = bbHeap_init(&heap, 100);
    bbAssert(flag == bbSuccess, "init failed\n");

    U32 A, B, C, D, E;

    flag = bbHeap_integrity_check(&heap);
    U32 element_index;
    flag = bbHeap_alloc(&heap, 20, &A);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 30, &B);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 10, &C);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 40, &D);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 1, &E);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, B);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, A);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, D);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, C);
    flag = bbHeap_integrity_check(&heap);


    flag = bbHeap_integrity_check(&heap);

    printf("test_heap() passed\n");
}


int main (void) {
    test_heap();
    printf("all bbHeap tests passed\n");

    exit(0);
}