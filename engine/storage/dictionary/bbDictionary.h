#ifndef BB_DICTIONARY_H
#define BB_DICTIONARY_H
#include "engine/common/bbFlag.h"
#include "engine/common/bbHandle.h"
#include "engine/common/bbIntTypes.h"


typedef struct bbDictionary bbDictionary;


/// create a new dictionary
bbFlag bbDictionary_new(bbDictionary** dict, I32 num_bins, I32 min_bin_size);

/// delete an existing dictionary
bbFlag bbDictionary_delete(bbDictionary* dict);

///Add a key, value pair to the dictionary
///if the key exists replace its value, return a handle if asked, return bbNone
///return bbSuccess
bbFlag bbDictionary_add(bbDictionary* dict, const char* key, bbHandle value, bbHandle* entry_handle);

/// remove a key from dictionary
bbFlag bbDictionary_removeKey(bbDictionary* dict, const char* key);

/// remove a key from dictionary
bbFlag bbDictionary_removeHandle(bbDictionary* dict, bbHandle entry_handle);

/// get value from key
bbFlag bbDictionary_lookup(bbDictionary* dict, const char* key, bbHandle* value, bbHandle* entry_handle);

/// get key from entry_handle with max length
bbFlag bbDictionary_getKeyN(bbDictionary* dict, bbHandle entry_handle, char* key, U32 buffer_capacity);

/// get key from entry_handle by allocating a new string
/// caller is responsible for freeing key
bbFlag bbDictionary_duplicateKey(bbDictionary* dict, bbHandle entry_handle, char** key);

#endif //BB_DICTIONARY_H