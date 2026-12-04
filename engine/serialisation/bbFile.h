#ifndef BB_FILE_H
#define BB_FILE_H
#include <stdio.h>

#include "engine/common/bbFlag.h"
#include "engine/common/bbIntTypes.h"

bbFlag bbU32_toFile(FILE* file, U32 value);
bbFlag bbU32_fromFile(FILE* file, U32* value);

bbFlag bbU64_toFile(FILE* file, U64 value);
bbFlag bbU64_fromFile(FILE* file, U64* value);

bbFlag bbI32_toFile(FILE* file, I32 value);
bbFlag bbI32_fromFile(FILE* file, I32* value);

bbFlag bbI64_toFile(FILE* file, I64 value);
bbFlag bbI64_fromFile(FILE* file, I64* value);

bbFlag bbString_toFile(FILE* file , const char* str);
bbFlag bbString_fromFile(FILE* file, const char* str);
bbFlag bbStringN_fromFile(FILE* file, char* str, U32 N);

#endif //BB_FILE_H