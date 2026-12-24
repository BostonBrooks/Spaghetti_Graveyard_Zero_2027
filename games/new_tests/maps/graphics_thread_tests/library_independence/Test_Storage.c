#include <stdio.h>
#include <stdlib.h>

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"

#define BB_FLAG_IMPLEMENTATION
#include "engine/common/bbFlag.h"

#include "engine/storage/dictionary/bbDictionary.h"

int main(void)
{
    bbDictionary* dictionary;
    bbDictionary_new(&dictionary,193,4);

    char test_string[] = "test_string";
    bbHandle test_handle, dict_handle;
    test_handle.u64 = 193;

    bbDictionary_add(dictionary,test_string,test_handle, &dict_handle);

    char* test_string2;
    bbDictionary_duplicateKey(dictionary,dict_handle,&test_string2);

    printf("test_string2: %s\n",test_string2);

    exit(EXIT_SUCCESS);
}