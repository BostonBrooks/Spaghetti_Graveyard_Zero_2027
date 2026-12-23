#include <stdlib.h>

#include "engine/storage/set/bbSet.h"
#include "engine/common/bbRand.h"
#include "engine/common/bbDiagnostics.h"

typedef struct {
    U32 x;
    U32 y;
} test_struct;


bool test_struct_comp(const void* A, const void* B) {
    test_struct* a = (test_struct*)A;
    test_struct* b = (test_struct*)B;

    return a->x == b->x && a->y == b->y;
}

U32 test_struct_hash(const void* A) {
    test_struct *test = (test_struct*)A;
    U64 key = test->x + test->y;

    U64 hash = bbRand_hash(key);
    return (U32)hash;
}

static void test_set(void) {

    printf("Initializing set\n");

    bbSet* set;
    bbFlag flag;

    flag = bbSet_new(
        &set,
        sizeof(test_struct),
        3,
        4,
        test_struct_comp,
        test_struct_hash);
    bbAssert(flag == bbSuccess, "bbSet_new failed\n");

    test_struct test;
    test.x = 3;
    test.y = 5;


    flag = bbSet_contains(set, &test);
    bbAssert(flag == bbNotFound,
        "set_add returned bbFound when acting on an empty set\n");


    flag = bbSet_add(set, &test);
    bbAssert(flag == bbNotFound,
        "set_add returned bbFound when acting on an empty set\n");


    flag = bbSet_contains(set, &test);
    bbAssert(flag == bbFound,"\n");

    flag = bbSet_add(set, &test);
    bbAssert(flag == bbFound,
        "set_add returned bbNotFound when adding an existing element\n");



    flag = bbSet_remove(set, &test);
    bbAssert(flag == bbFound, "\n");


    flag = bbSet_contains(set, &test);
    bbAssert(flag == bbNotFound, "\n");


    flag = bbSet_remove(set, &test);
    bbAssert(flag == bbNotFound,"\n");


    flag = bbSet_add(set, &test);


    bbAssert(flag == bbNotFound, "\n");


    test.x = 2;
    test.y = 6;

    flag = bbSet_add(set, &test);
    bbAssert(flag == bbNotFound,
        "set_add returned bbFound when adding a new element\n");

    flag = bbSet_delete(set, NULL, NULL);
    bbAssert(flag == bbSuccess,
        "bbSet_delete failed\n");
    printf("test_set passed\n");

}


int main(void) {

    test_set();
    printf("All enabled set tests passed!\n");

    return 0;
}
