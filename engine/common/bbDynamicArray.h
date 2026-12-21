#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"
#include "engine/common/bbDiagnostics.h"
#include <stddef.h>
#include <string.h>


#ifndef BB_DYNAMIC_ARRAY
#define BB_DYNAMIC_ARRAY

#define bbDynamicArray(T) \
    struct { \
        T* data; \
        U32 length; \
        U32 capacity; \
    }

typedef bbDynamicArray(void*) bbVoidPtrArray;

#define bbArray_init(array) \
    (*(array) = (typeof(*(array))){0})

bbFlag bbArray_expand_impl(
    void* data,
    U32 capacity,
    size_t element_size,
    void** new_data,
    U32* new_capacity
);

#define bbArray_expand(array) \
({ \
    void* data = array->data; \
    U32 capacity = array->capacity; \
    size_t element_size = sizeof(*(array)->data); \
    void* new_data; \
    U32 new_capacity; \
 \
    bbFlag bb_flag_ = bbArray_expand_impl( \
        data, \
        capacity, \
        element_size, \
        &new_data, \
        &new_capacity); \
 \
    if (bb_flag_ == bbSuccess) { \
        array->data = new_data; \
        array->capacity = new_capacity; \
    } \
 \
    bb_flag_; \
}) \

#define bbArray_push(array, element) \
({ \
    __auto_type bb_push_array_ = (array); \
    __auto_type bb_push_element_ = (element); \
    U32 capacity = bb_push_array_->capacity; \
    U32 length = bb_push_array_->length; \
 \
    bbFlag bb_push_flag_ = bbSuccess; \
    if (length == capacity) { \
        bb_push_flag_ = bbArray_expand(bb_push_array_); \
    } \
 \
    if (bb_push_flag_ == bbSuccess) { \
        bb_push_array_->data[length] = bb_push_element_; \
        bb_push_array_->length = length + 1; \
    } \
    bb_push_flag_; \
 })

#define bbArray_pop(array,element)\
    ({\
    __auto_type bb_pop_array_ = (array); \
    typeof(bb_pop_array_->data) bb_pop_element_ = (element); \
\
    bbFlag bb_flag_ = bbEmpty; \
    if (bb_pop_array_->length > 0) { \
        bb_pop_array_->length --; \
        if(bb_pop_element_ != NULL){*bb_pop_element_ = \
            bb_pop_array_->data[bb_pop_array_->length]; \
        } \
        bb_pop_array_->data[bb_pop_array_->length] = \
            (typeof(*bb_pop_array_->data)){0};\
        bb_flag_ = bbSuccess; \
    } \
    bb_flag_; \
})


#define bbArray_forEach(array, function, context) \
    do {\
        __auto_type bb_forEach_array_ = (array); \
        __auto_type bb_forEach_context_ = (context); \
        for(U32 bb_forEach_index_ = 0; \
            bb_forEach_index_ < bb_forEach_array_->length; \
            bb_forEach_index_++) { \
                function(&bb_forEach_array_->data[bb_forEach_index_], bb_forEach_context_); \
        }\
    } while(0)\

#define bbArray_resetLength(array) \
    (array)->length = 0

#endif //BB_DYNAMIC_ARRAY

#if defined(BB_DYNAMIC_ARRAY_IMPLEMENTATION) && \
    !defined(BB_DYNAMIC_ARRAY_IMPLEMENTED)
#define BB_DYNAMIC_ARRAY_IMPLEMENTED


bbFlag bbArray_expand_impl(
    void* data,
    U32 capacity,
    size_t element_size,
    void** new_data,
    U32* new_capacity
) {

    bbAssert(element_size != 0);
    bbAssert(capacity <= UINT32_MAX / 2);

    U32 temp_capacity = capacity == 0 ? 4 : capacity*2;

    bbAssert(temp_capacity <= SIZE_MAX / element_size);

    void* temp_data = bbNotNull(realloc(data, temp_capacity * element_size));

    char* char_data = temp_data;
    memset(&char_data[capacity * element_size],0,
        (temp_capacity - capacity) * element_size);

    *new_data = temp_data;
    *new_capacity = temp_capacity;

    return(bbSuccess);
}

#endif //BB_DYNAMIC_ARRAY_IMPLEMENTED