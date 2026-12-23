
#define BB_DYNAMIC_ARRAY_IMPLEMENTATION
#define BB_DIAGNOSTICS_IMPLEMENTATION
#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbDynamicArray.h"
#include "engine/common/bbIntTypes.h"
#include "engine/common/bbFlag.h"
#include "engine/common/bbDiagnostics.h"

typedef struct
{
    I32 x;
} test_struct;

typedef bbDynamicArray(test_struct) bbTestArray;

int main(void)
{
    bbTestArray test_array;
    bbArray_init(&test_array);

    test_struct test_struct1;
    test_struct1.x = 10;

    bbArray_push(&test_array, test_struct1);
    test_struct1.x = 11;
    bbArray_push(&test_array, test_struct1);
    test_struct1.x = 12;
    bbArray_push(&test_array, test_struct1);
    test_struct1.x = 13;
    bbArray_push(&test_array, test_struct1);
    test_struct1.x = 14;
    bbArray_push(&test_array, test_struct1);
    test_struct1.x = 15;
    bbArray_push(&test_array, test_struct1);
    test_struct1.x = 16;
    bbArray_push(&test_array, test_struct1);
    test_struct1.x = 17;
    bbArray_push(&test_array, test_struct1);

    test_struct test_struct2;
    bbFlag flag = bbArray_pop(&test_array, &test_struct2);

    while (flag == bbSuccess)
    {
        printf("%d\n", test_struct2.x);
        flag = bbArray_pop(&test_array, &test_struct2);
    }

    exit(EXIT_SUCCESS);
}