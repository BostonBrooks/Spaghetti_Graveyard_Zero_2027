#include "engine/storage/set/bbSet.h"

#include <stdlib.h>
#include <string.h>

#include "engine/common/bbHandle.h"
#include "engine/common/bbDiagnostics.h"


typedef struct bbSet_bin {
    U32 size;
    U32 *hashes;
    U8 *entries;
} bbSet_bin;

typedef struct bbSet {
    size_t entry_size;
    U32 num_bins;
    U32 min_bin_size;

    bbSet_compare *compare;
    bbSet_hash *hash;

    bbSet_bin bins[];
} bbSet;


bbFlag bbSet_new(bbSet **set,
                 size_t entry_size,
                 U32 num_bins,
                 U32 min_bin_size,
                 bbSet_compare *compare,
                 bbSet_hash *hash) {
    bbAssert(num_bins > 0, "there needs to be at least 1 bin\n");
    bbAssert(entry_size > 0, "bin entries should be at least 1 byte\n");

    if (min_bin_size == 0) min_bin_size++;
    bbAssert(compare != NULL, "compare function is NULL\n");
    bbAssert(hash != NULL, "hash function is NULL\n");

    bbSet *new_set = malloc(sizeof(bbSet) + num_bins * sizeof(bbSet_bin));
    bbAssert(new_set != NULL, "Malloc failed\n");

    new_set->entry_size = entry_size;
    new_set->num_bins = num_bins;
    new_set->min_bin_size = min_bin_size;

    new_set->compare = compare;
    new_set->hash = hash;

    for (U32 i = 0; i < num_bins; i++) {
        new_set->bins[i] = (bbSet_bin){0};
    }

    *set = new_set;
    return bbSuccess;
}

static bbFlag bbSet_increase_bin_size(bbSet *set, U32 bin_number) {
    bbSet_bin *bin = &set->bins[bin_number];
    U32 old_size = bin->size;

    bbAssert(old_size <= UINT32_MAX / 2,
             "Bin capacity overflow\n");

    U32 new_size = old_size == 0
                       ? set->min_bin_size
                       : old_size * 2;

    bbAssert(new_size <= SIZE_MAX / sizeof(U32),
             "Hash array too large\n");

    bbAssert(new_size <= SIZE_MAX / set->entry_size,
             "Entry array too large\n");

    U32 *new_hashes = realloc(bin->hashes, new_size * sizeof(U32));
    bbAssert(new_hashes != NULL, "realloc failed\n");
    void *new_entries = realloc(bin->entries, new_size * set->entry_size);
    bbAssert(new_entries != NULL, "realloc failed\n");

    memset(&new_hashes[old_size], 0, (new_size - old_size) * sizeof(*new_hashes));

    bin->entries = new_entries;
    bin->hashes = new_hashes;
    bin->size = new_size;
    return bbSuccess;
}

bbFlag bbSet_add(bbSet *set, const void *data) {
    U32 hash = set->hash(data);
    if (hash == 0) hash++;
    U32 bin_number = hash % set->num_bins;
    U32 old_bin_size = set->bins[bin_number].size;
    bbSet_bin *bin = &set->bins[bin_number];

    U32 empty_slot = old_bin_size;

    //Is the key already in use?
    for (U32 i = 0; i < old_bin_size; i++) {
        //Is there an empty slot?
        if (bin->hashes[i] == 0) {
            if (empty_slot == old_bin_size) {
                empty_slot = i;
            }
            continue;
        }

        if (bin->hashes[i] == hash &&
            set->compare(
                (char *) bin->entries + i * set->entry_size, data)) {
            return bbFound;
        }
    }
    //no slot found
    if (empty_slot == old_bin_size) {


        bbFlag flag = bbSet_increase_bin_size(set, bin_number);
        bbAssert(flag == bbSuccess, "Failed to increase bin size\n");

    }

    void *element = (char *) bin->entries + empty_slot * set->entry_size;
    memcpy(element, data, set->entry_size);
    bin->hashes[empty_slot] = hash;
    return bbNotFound;
}


bbFlag bbSet_contains(bbSet *set, const void *data) {
    U32 hash = set->hash(data);
    if (hash == 0) hash++;
    U32 bin_number = hash % set->num_bins;
    U32 bin_size = set->bins[bin_number].size;
    bbSet_bin *bin = &set->bins[bin_number];

    for (U32 i = 0; i < bin_size; i++) {
        if (bin->hashes[i] == hash && set->compare(
                (char *) bin->entries + i * set->entry_size, data)) {
            return bbFound;
        }
    }

    return bbNotFound;
}


bbFlag bbSet_remove(bbSet *set, const void *data) {
    U32 hash = set->hash(data);
    if (hash == 0) hash++;
    U32 bin_number = hash % set->num_bins;
    U32 bin_size = set->bins[bin_number].size;
    bbSet_bin *bin = &set->bins[bin_number];

    for (U32 i = 0; i < bin_size; i++) {
        if (bin->hashes[i] == hash && set->compare(
                (char *) bin->entries + i * set->entry_size, data)) {
            bin->hashes[i] = 0;
            return bbFound;
        }
    }

    return bbNotFound;
}


bbFlag bbSet_delete(bbSet *set, bbSet_destroy_fn *fn, void *cl) {
    bbAssert(set!= NULL, "Passing a null set\n");
    for (U32 i = 0; i < set->num_bins; i++) {
        bbSet_bin *bin = &set->bins[i];
        U32 bin_size = bin->size;
        if (fn != NULL) {
            for (U32 j = 0; j < bin_size; j++) {
                if (bin->hashes[j] != 0) {
                    fn(set, (char *) bin->entries + j * set->entry_size, cl);
                }
            }
        }

        free(bin->entries);
        free(bin->hashes);
    }
    free(set);
    return bbSuccess;
}

bbFlag bbSet_forEach(bbSet *set, bbSet_visit_fn *fn, void *cl) {
    bbAssert(set != NULL && fn != NULL,"passing null arguments\n");
    for (U32 i = 0; i < set->num_bins; i++) {
        bbSet_bin *bin = &set->bins[i];
        U32 bin_size = bin->size;
        for (U32 j = 0; j < bin_size; j++) {
            if (bin->hashes[j] != 0) {
                fn(set, (char *) bin->entries + j * set->entry_size, cl);
            }
        }
    }
    return bbSuccess;
}
