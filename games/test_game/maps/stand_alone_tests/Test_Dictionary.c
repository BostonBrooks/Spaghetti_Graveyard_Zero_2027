#include <stdio.h>
#include <stdlib.h>

#include "engine/common/bbDiagnostics.h"
#include "engine/storage/dictionary/bbDictionary.h"

#define KEY_LENGTH 32

static void test_dict(void) {

    bbFlag flag;
    bbDictionary* dict;
    flag = bbDictionary_new(&dict, 2, 2);
    bbAssert(flag == bbSuccess, "bbDictionary_new failed\n");

    bbHandle entry;
    bbHandle dict_handle;

    char key[KEY_LENGTH];
    for (U32 i = 0; i < 32; i++) {

        entry.u64 = i;
        sprintf(key, "key = %d", i);
        flag = bbDictionary_add(dict, key, entry, &dict_handle);
        bbAssert(flag == bbSuccess, "bbDictionary_add failed\n");
    }

    for (U32 i = 0; i < 32; i++) {

        sprintf(key, "key = %d", i);
        flag = bbDictionary_lookup(dict, key, &entry, &dict_handle);
        bbAssert(flag == bbSuccess, "bbDictionary_add failed\n");

        bbAssert(entry.u64 == i, "dictionary returned wrong value\n");
    }


    flag = bbDictionary_delete(dict);
    bbAssert(flag == bbSuccess, "bbDictionary_delete failed\n");

    printf("test_dict passed\n");
}


int main(void) {

    test_dict();
    printf("All enabled dictionary tests passed!\n");

    return 0;
}
