#ifndef BB_SET_H
#define BB_SET_H


#include <stdbool.h>
#include <stddef.h>

#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
typedef struct bbSet bbSet;

typedef bool bbSet_compare(const void* A, const void* B);
typedef U32 bbSet_hash(const void* A);
typedef void bbSet_destroy_fn(bbSet* set, void* data, void* cl);
typedef void bbSet_visit_fn(bbSet* set, void* data, void* cl);

bbFlag bbSet_new(bbSet** set,
                  size_t entry_size,
                  U32 num_bins,
                  U32 min_bin_size,
                  bbSet_compare* compare,
                  bbSet_hash* hash);


bbFlag bbSet_add(bbSet* set, const void* data);
bbFlag bbSet_remove(bbSet* set, const void* data);
bbFlag bbSet_contains(bbSet* set, const void* data);
bbFlag bbSet_delete(bbSet* set, bbSet_destroy_fn* data, void* cl);
bbFlag bbSet_forEach(bbSet* set, bbSet_visit_fn* data, void* cl);


#endif //BB_SET_H