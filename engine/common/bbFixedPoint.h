#ifndef BB_FIXED_POINT_H
#define BB_FIXED_POINT_H
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "engine/common/bbIntTypes.h"
#include "engine/common/bbFixedPoint_tables.h"

#define bbFP_FRACTIONAL_BITS 16
#define bbFP_SCALE_FACTOR 65536
#define bbFP_NAN INT32_MIN
typedef I32 bbFP;

#define bbFP_ratio(n, d) \
    ((bbFP)(((I64)(n) * bbFP_SCALE_FACTOR) / (d)))

#define bbFP_ZERO          0
#define bbFP_ONE           65536
#define bbFP_HALF          32768
#define bbFP_QUARTER       16384
#define bbFP_TWO           131072

#define bbFP_PI            205887
#define bbFP_TWO_PI        411775
#define bbFP_HALF_PI       102944
#define bbFP_SQRT2         92682
#define bbFP_E             178145
#define bbFP_INV_PI        20861
///bbFP_toString is guaranteed to fit in a string this long
#define bbFP_STRING_LENGTH 24


static bool bbFP_fromString(const char* string, bbFP* result) {

    if (strcmp(string, "NaN") == 0) {
        *result = bbFP_NAN;
        return true;
    }

    U32 pointer = 0;
    I64 value = 0;
    bool positive = true;
    if (string[pointer] == '-') {
        positive = false;
        pointer++;
    } else if (string[pointer] == '+') pointer++;

    if (string[pointer] < '0' || string[pointer] > '9') {
        *result = bbFP_NAN;
        return false;
    }

    while (string[pointer] >= '0' && string[pointer] <= '9') {
        value*= 10;
        value += string[pointer] - '0';
        if (value > I32_MAX / bbFP_SCALE_FACTOR) {
            *result = bbFP_NAN;
            return false;
        }

        pointer++;
    }
    if (string[pointer] != '.' && string[pointer] != '\0') {
        *result = bbFP_NAN;
        return false;
    }
    if (string[pointer] == '\0') {

        if (value > I32_MAX / bbFP_SCALE_FACTOR) {
            *result = bbFP_NAN;
            return false;
        }

        I64 magnitude = value * bbFP_SCALE_FACTOR;

        *result = positive ? magnitude : -magnitude;
        return true;
    }
    I64 denominator = 1;
    I64 numerator = 0;
    I32 reduced_scale = bbFP_SCALE_FACTOR;
    U32 fractional_digits = 0;
    if (string[pointer] == '.') {
        pointer++;
        while (string[pointer] >= '0' && string[pointer] <= '9') {
            numerator*= 10;
            denominator *= 10;
            numerator += string[pointer] - '0';
            pointer++;
            fractional_digits++;

            if (denominator % 2 == 0 && reduced_scale != 1) {
                reduced_scale /= 2;
                denominator /= 2;
            }

            if (fractional_digits >= 16) break;
        }
        while (string[pointer] != '\0') {
            if (string[pointer] >= '0' && string[pointer] <= '9') {
                pointer++;
            } else {
                *result = bbFP_NAN;
                return false;

            }
        }
    } else {
        *result = bbFP_NAN;
        return false;
    }

    I64 fractional = numerator * reduced_scale / denominator;

    I64 magnitude = value * bbFP_SCALE_FACTOR + fractional;

    if(magnitude > I32_MAX) {
        *result = bbFP_NAN;
        return false;
    }

    *result = positive ? (I32)magnitude : (I32)-magnitude;
    return true;

}
#define I64_MAX_LENGTH 20

/// bbPrint_I64 prints at most I64_MAX_LENGTH = 20 characters,
/// including the optional minus sign.
/// This is followed by '\0', so
/// The destination buffer must hold at least 21 bytes.
/// Returns the number of characters written, excluding '\0'.
static I32 bbPrint_I64(I64 value, char* string) {

    I32 length = 0;

    if (value == 0) {
        string[0] = '0';
        string[1] = '\0';
        return 1;
    }

    if (value == INT64_MIN) {
        strcpy(string, "-9223372036854775808");
        return 20;
    }

    if (value < 0) {
        string[length] = '-';
        length++;
        value = -value;
    }

    I64 temp = value;
    while (temp !=0) {
        temp /= 10;
        length++;
    }

    string[length] = '\0';

    I64 remainder;
    I32 cursor = length;
    while (value > 0) {
        remainder = value % 10;
        value /= 10;

        string[cursor-1] = '0' + remainder;
        cursor--;

    }

    return length;
}

static bool bbFP_toString(bbFP fp, char* string) {

    if (fp == bbFP_NAN) {
        strcpy(string, "NaN");
        return true;
    }

    U32 cursor = 0;
    I32 magnitude = fp;
    if (magnitude < 0) {
        string[cursor] = '-';
        cursor++;
        magnitude = -magnitude;
    }
    I32 integer = magnitude / bbFP_SCALE_FACTOR;
    I32 remainder = magnitude % bbFP_SCALE_FACTOR;

    I32 integer_length = bbPrint_I64(integer, &string[cursor]);
    cursor += integer_length;

    if (remainder == 0) {
        string[cursor] = '\0';
        return true;
    }

    string[cursor] = '.';
    cursor++;

    while (remainder != 0) {
        remainder*= 10;
        char digit = remainder / bbFP_SCALE_FACTOR;

        string[cursor] = '0'+digit;
        cursor++;
        remainder = remainder % bbFP_SCALE_FACTOR;
    }

    string[cursor] = '\0';


return true;
}

static bbFP bbFP_add(bbFP a, bbFP b) {
    return a + b;
}
static bbFP bbFP_sub(bbFP a, bbFP b) {
    return a - b;
}

///multiply 2 numbers using a 64 bit intermediate
static bbFP bbFP_mulI64(bbFP a, bbFP b) {

    if (a == bbFP_NAN || b == bbFP_NAN) {
        return bbFP_NAN;
    }

    I64 product = ((I64)a * (I64)b / bbFP_SCALE_FACTOR);

    if (product < -2147483647 || product > 2147483647) {
        return bbFP_NAN;
    }

    return (bbFP)product;
}

///divide 2 numbers using a 64 bit intermediate
static bbFP bbFP_divI64(bbFP a, bbFP b) {

    if (a == bbFP_NAN || b == bbFP_NAN || b == 0) {
        return bbFP_NAN;
    }

    I64 result = (((I64)a * bbFP_SCALE_FACTOR) / (I64)b);

    if (result < -2147483647 || result > 2147483647) {
        return bbFP_NAN;
    }

    return (bbFP)result;
}


/// calculate sin(pi a)
static bbFP bbFP_sinpi(bbFP a) {

    if (a == bbFP_NAN) return bbFP_NAN;

    I32 r = a % 131072;
   r =  r < 0 ? r + 131072 : r;

    bool sign = 1;

    if (r < 32768) {
        //sign = 1;
        //r = r;
    } else if (r < 65536){
        //sign = 1;
        r = 65536-r;
    } else if (r < 98304) {
        sign = 0;
        r = r - 65536;
    } else {
        r = 131072 - r;
        sign = 0;
    }

    I32 index = r / 32;
    I32 remainder = r % 32;

    I32 y;

    if (index == 1024) {
        y = bbFP_sinTable[index];
    } else {
        I32 y_left = bbFP_sinTable[index];
        I32 y_right = bbFP_sinTable[index+1];

        y = y_left + ((y_right - y_left) * remainder +16) / 32;
    }
    if (sign == 0) y = -y;

    return y;
}
/// calculate cos(pi a)
static bbFP bbFP_cospi(bbFP a) {

    if (a == bbFP_NAN) return bbFP_NAN;

    I32 r = a % 131072;
    r =  r < 0 ? r + 131072 : r;
    r+= bbFP_SCALE_FACTOR / 2;


    return bbFP_sinpi(r);
}
/// Calculate atan2(y, x) / pi.
/// Returns an angle in the interval (-1, 1].
static bbFP bbFP_atan2pi(bbFP y, bbFP x) {
    if (x == bbFP_NAN || y == bbFP_NAN) return bbFP_NAN;

    if (x == 0) {
        if (y == 0) return bbFP_NAN;
        if (y < 0) return -bbFP_HALF;
        return bbFP_HALF;
    }

    if (y == 0) {
        if (x < 0) return bbFP_ONE;
        return 0;
    }

    bbFP angle = 0;

    if (x < 0) {
        if (y >= 0) {
            angle = bbFP_ONE;
        } else {
            angle = -bbFP_ONE;
        }

        x = -x;
        y = -y;
    }

    I32 abs_x = x > 0 ? x : -x;
    I32 abs_y = y > 0 ? y : -y;

    I32 max = abs_x > abs_y ? abs_x : abs_y;

    I32 shift = __builtin_clz((U32)max) - 3;

    if (shift > 0) {
        abs_x <<= shift;
        abs_y <<= shift;
    } else if (shift < 0) {
        abs_x >>= -shift;
        abs_y >>= -shift;
    }

    x = x < 0 ? -abs_x : abs_x;
    y = y < 0 ? -abs_y : abs_y;

    bbFP new_x, new_y;
    for (I32 i=0; i<16; i++) {
        if (y == 0) break;
        if (y > 0) {
            new_x = x + (y >> i);
            new_y = y - (x >> i);
            angle += bbFP_cordicTable[i];
        } else {
            new_x = x - (y >> i);
            new_y = y + (x >> i);
            angle -= bbFP_cordicTable[i];

        }
        x = new_x;
        y = new_y;
    }

    return angle;
}



#endif


