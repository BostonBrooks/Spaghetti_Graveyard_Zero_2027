#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"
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
    bbHeap_destroy(&heap);
    printf("test_heap() passed\n");
}


static void test_heap2(void) {
    bbHeap heap;
    bbFlag flag = bbHeap_init(&heap, 100);
    bbAssert(flag == bbSuccess, "init failed\n");

    U32 A, B, C, D, E, F, G, H;

    flag = bbHeap_integrity_check(&heap);
    U32 element_index;
    flag = bbHeap_alloc(&heap, 30, &A);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 10, &B);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 20, &C);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 10, &D);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, A);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, C);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 15, &E);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 6, &F);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 5, &G);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_alloc(&heap, 31, &H);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, E);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, F);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, G);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, B);
    flag = bbHeap_integrity_check(&heap);

    flag = bbHeap_free(&heap, D);
    flag = bbHeap_integrity_check(&heap);


    flag = bbHeap_integrity_check(&heap);
    bbHeap_destroy(&heap);
    printf("test_heap2() passed\n");
}

static void test_heap3(void) {
    bbHeap heap;
    bbFlag flag = bbHeap_init(&heap, 100);
    bbAssert(flag == bbSuccess, "init failed\n");

    U32 A[10];

    flag = bbHeap_integrity_check(&heap);


    for (U32 i = 0; i < 10; i++) {
        flag = bbHeap_alloc(&heap, 10, &A[i]);
        flag = bbHeap_integrity_check(&heap);
    }

    for (U32 i = 0; i < 10; i += 2) {
        flag = bbHeap_free(&heap, A[i]);
        flag = bbHeap_integrity_check(&heap);
    }
    U32 B[10];

    for (U32 i = 0; i < 10; i++) {
        flag = bbHeap_alloc(&heap, 5, &B[i]);
        flag = bbHeap_integrity_check(&heap);
    }
    for (U32 i = 1; i < 10; i += 2) {
        flag = bbHeap_free(&heap, A[i]);
        flag = bbHeap_integrity_check(&heap);
    }

    for (U32 i = 0; i < 10; i++) {
        flag = bbHeap_free(&heap, B[i]);
        flag = bbHeap_integrity_check(&heap);
    }

    bbHeap_destroy(&heap);
    printf("test_heap3() passed\n");
}

int main(void) {
    test_heap();
    test_heap2();
    test_heap3();
    printf("all bbHeap tests passed\n");

    exit(0);
}
