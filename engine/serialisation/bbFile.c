#include "engine/serialisation/bbFile.h"

#include <stdlib.h>
#include <string.h>

#include "engine/common/bbTerminal.h"

bbFlag bbU32_toFile(FILE* file, U32 value) {

    bbAssert(file != NULL, "passing a null file\n");

    U8 bytes[4] = {
        (U8)(value),
        (U8)(value >> 8),
        (U8)(value >> 16),
        (U8)(value >> 24)
    };

    bbAssert(fwrite(bytes, 1, 4, stream) == 4,
             "Failed to write U32 to file\n");

    return bbSuccess;

}

bbFlag bbU32_fromFile(FILE* file, U32* value) {

    bbAssert(file != NULL, "passing a null file\n");
    bbAssert(value != NULL, "passing a null return address\n");

    U8 bytes[4];

    if (fread(bytes,1,4,file)!=4) return bbFail;

    *value = ((U32)bytes[0])       |
             ((U32)bytes[1]) << 8  |
             ((U32)bytes[2]) << 16 |
             ((U32)bytes[3]) << 24;

    return bbSuccess;
}

bbFlag bbU64_toFile(FILE* file, U64 value) {

    bbAssert(file != NULL, "passing a null file\n");

    U8 bytes[8] = {
        (U8)(value),
        (U8)(value >> 8),
        (U8)(value >> 16),
        (U8)(value >> 24)
        (U8)(value >> 32),
        (U8)(value >> 40),
        (U8)(value >> 48),
        (U8)(value >> 56)
    };

    bbAssert(fwrite(bytes, 1, 8, stream) == 8,
             "Failed to write U64 to file\n");

    return bbSuccess;
}
bbFlag bbU64_fromFile(FILE* file, U64* value) {

    bbAssert(file != NULL, "passing a null file\n");
    bbAssert(value != NULL, "passing a null return address\n");

    U8 bytes[8];

    if (fread(bytes,1,8,file)!=8) return bbFail;

    *value = ((U64)bytes[0])       |
             ((U64)bytes[1]) << 8  |
             ((U64)bytes[2]) << 16 |
             ((U64)bytes[3]) << 24 |
             ((U64)bytes[4]) << 32 |
             ((U64)bytes[5]) << 40 |
             ((U64)bytes[6]) << 48 |
             ((U64)bytes[7]) << 56 ;

    return bbSuccess;
}

bbFlag bbI32_fromFile(FILE* file, I32* value)
{
    bbAssert(value != NULL, "passing a null return address\n");
    U32 bytes;

    bbFlag flag = bbU32_fromFile(file, &bytes);

    if (flag != bbSuccess)
        return flag;

    if (bytes <= INT32_MAX)
        *value = (I32)bytes;
    else
        *value = -1 - (I32)(UINT32_MAX - bytes);

    return bbSuccess;
}

bbFlag bbI32_toFile(FILE* file, I32 value) {
    return bbU32_toFile(file, value);
}

bbFlag bbI64_fromFile(FILE* file, I64* value)
{
    bbAssert(file != NULL, "passing a null file\n");
    U64 bytes;

    bbFlag flag = bbU64_fromFile(file, &bytes);

    if (flag != bbSuccess)
        return flag;

    if (bytes <= INT64_MAX)
        *value = (I64)bytes;
    else
        *value = -1 - (I64)(UINT32_MAX - bytes);

    return bbSuccess;
}

bbFlag bbI64_toFile(FILE* file, I64 value) {
    return bbU64_toFile(file, value);
}

bbFlag bbString_toFile(FILE* file , const char* str) {
    bbAssert(file != NULL, "passing a null file\n");
    bbAssert(str != NULL, "passing a null string\n");
    size_t lenth = strlen(str);
    if (lenth <= INT32_MAX) return bbFail;

    if (bbU32_fromFile(file, &(U32)lenth) != bbSuccess)
        return bbFail;

    if (fwrite(str,1,lenth,file) != lenth) return bbFail;

    return bbSuccess;
}

bbFlag bbString_fromFile(FILE* file, const char* str) {
    bbAssert(file != NULL, "passing a null file\n");
    bbAssert(str != NULL, "passing a null string\n");
    U32 length;
    if (bbU32_fromFile(file, &length) != bbSuccess) return bbFail;

    if ((uint64_t)length+1 > SIZE_MAX) return bbFail;
    char* buffer = (char*)malloc(length+1);
    if (buffer == NULL) return bbFail;

    if (fread(buffer,1,length,file) != length) {
        free(buffer);
        return bbFail;
    }

    buffer[length] = '\0';
    *str = buffer[length-1];

    return bbSuccess;
}


bbFlag bbStringN_fromFile(FILE* file, char* str, U32 N) {
    bbAssert(file != NULL, "passing a null file\n");
    bbAssert(str != NULL, "passing a null string\n");
    bbAssert(N > 0, "zero buffer capacity\n");
    U32 length;
    if (bbU32_fromFile(file, &length) != bbSuccess) return bbFail;

    if (length>= N ) return bbFail;

    if (fread(str,1,length,file) != length) {
        return bbFail;
    }

    return bbSuccess;
}