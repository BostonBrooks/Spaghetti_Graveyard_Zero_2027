#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <math.h>

#define BB_DIAGNOSTICS_IMPLEMENTATION
#include "engine/common/bbDiagnostics.h"
#include "engine/common/bbFixedPoint.h"
#include "engine/common/bbRand.h"

int to_from(void) {

    char out_string[bbFP_STRING_LENGTH];
    bbFP fp;

    printf("string to int to string:\n");

    char* in_string = "1";
    bbFP_fromString(in_string,&fp);
    bbFP_toString(fp,out_string);
    printf("%s -> %d -> %s\n",in_string,fp, out_string);

    in_string = "-1";
    bbFP_fromString(in_string,&fp);
    bbFP_toString(fp,out_string);
    printf("%s -> %d -> %s\n",in_string,fp, out_string);

    in_string = "0.5";
    bbFP_fromString(in_string,&fp);
    bbFP_toString(fp,out_string);
    printf("%s -> %d -> %s\n",in_string,fp, out_string);

    in_string = "-0.5";
    bbFP_fromString(in_string,&fp);
    bbFP_toString(fp,out_string);
    printf("%s -> %d -> %s\n",in_string,fp, out_string);

    in_string = "1.25";
    bbFP_fromString(in_string,&fp);
    bbFP_toString(fp,out_string);
    printf("%s -> %d -> %s\n",in_string,fp, out_string);

    in_string = "0.1";
    bbFP_fromString(in_string,&fp);
    bbFP_toString(fp,out_string);
    printf("%s -> %d -> %s\n",in_string,fp, out_string);

    in_string = "0.001";
    bbFP_fromString(in_string,&fp);
    bbFP_toString(fp,out_string);
    printf("%s -> %d -> %s\n",in_string,fp, out_string);

    in_string = "0001.25";
    bbFP_fromString(in_string,&fp);
    bbFP_toString(fp,out_string);
    printf("%s -> %d -> %s\n",in_string,fp, out_string);


    printf("\nint to string to int:\n");

    I32 in_int;
    I32 out_int;

    in_int = 1;
    bbFP_toString(in_int,out_string);
    bbFP_fromString(out_string,&out_int);
    printf("%d -> %s -> %d\n",in_int,out_string, out_int);


    in_int = -1;
    bbFP_toString(in_int,out_string);
    bbFP_fromString(out_string,&out_int);
    printf("%d -> %s -> %d\n",in_int,out_string, out_int);



    printf("I32_MIN\n");
    in_int = I32_MIN;
    bbFP_toString(in_int,out_string);
    bbFP_fromString(out_string,&out_int);
    printf("%d -> %s -> %d\n",in_int,out_string, out_int);

    printf("I32_MAX\n");
    in_int = I32_MAX;
    bbFP_toString(in_int,out_string);
    bbFP_fromString(out_string,&out_int);
    printf("%d -> %s -> %d\n",in_int,out_string, out_int);


    printf("I32_MIN + 1\n");
    in_int = I32_MIN + 1;
    bbFP_toString(in_int,out_string);
    bbFP_fromString(out_string,&out_int);
    printf("%d -> %s -> %d\n",in_int,out_string, out_int);


    printf("BB_FP_NAN\n");
    in_int = bbFP_NAN;
    bbFP_toString(in_int,out_string);
    bbFP_fromString(out_string,&out_int);
    printf("%d -> %s -> %d\n",in_int,out_string, out_int);


    unsigned int seed = (unsigned int)time(NULL);
    printf("\nRandom seed: %u\n", seed);
    for (I32 i=0;i<1000000;i++) {
        U64 random_u64 =  bbRand_hashIndex(seed, i);
        U32 bits = (U32)random_u64;

        I32 value = (I32)((I64)bits -
            (bits > INT32_MAX ? INT64_C(4294967296) : 0));


        bbAssert(bbFP_toString(value,out_string));
        bbAssert(bbFP_fromString(out_string,&out_int));
        bbAssert(value == out_int);
    }

    printf("All to and from string tests passed\n");

    return 0;
}

int test_multiplication(void) {

    char* string1;
    bbFP fp1;

    char* string2;
    bbFP fp2;


    char string3[bbFP_STRING_LENGTH];
    bbFP fp3;

    string1 = "1";
    string2 = "2";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_mulI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s * %s = %s\n",
        string1,string2,string3);

    string1 = "0.5";
    string2 = "0.5";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_mulI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s * %s = %s\n",
        string1,string2,string3);

    string1 = "-1.5";
    string2 = "2";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_mulI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s * %s = %s\n",
        string1,string2,string3);

    string1 = "-1.5";
    string2 = "-2";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_mulI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s * %s = %s\n",
        string1,string2,string3);

    string1 = "0";
    string2 = "32767";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_mulI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s * %s = %s\n",
        string1,string2,string3);

    string1 = "128";
    string2 = "128";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_mulI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s * %s = %s\n",
        string1,string2,string3);

    string1 = "256";
    string2 = "256";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_mulI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s * %s = %s\n",
        string1,string2,string3);

    return 0;
}


int test_division(void) {

    char* string1;
    bbFP fp1;

    char* string2;
    bbFP fp2;


    char string3[bbFP_STRING_LENGTH];
    bbFP fp3;

    string1 = "1";
    string2 = "2";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);


    string1 = "2";
    string2 = "1";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);

    string1 = "0.5";
    string2 = "0.5";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);

    string1 = "1.5";
    string2 = "0.5";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);

    string1 = "-1.5";
    string2 = "0.5";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);

    string1 = "-1.5";
    string2 = "-0.5";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);

    string1 = "1";
    string2 = "3";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);

    string1 = "-1";
    string2 = "3";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
    string1,string2,string3);

    string1 = "2";
    string2 = "3";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
    string1,string2,string3);

    string1 = "0";
    string2 = "1";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
    string1,string2,string3);

    string1 = "1";
    string2 = "0";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
    string1,string2,string3);

    string1 = "0";
    string2 = "0";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
    string1,string2,string3);

    string1 = "16384";
    string2 = "0.5";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
    string1,string2,string3);

    string1 = "32767";
    string2 = "0.5";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
    string1,string2,string3);

    string1 = "NaN";
    string2 = "1";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
    string1,string2,string3);

    string1 = "1";
    string2 = "NaN";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);




    string1 = "0.0000152587890625";
    string2 = "2";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);



    string1 = "0.0000152587890625";
    string2 = "0.5";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);



    string1 = "0.0000152587890625";
    string2 = "0.0000152587890625";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);



    string1 = "1";
    string2 = "0.0000152587890625";
    bbFP_fromString(string1,&fp1);
    bbFP_fromString(string2,&fp2);
    fp3 = bbFP_divI64(fp1,fp2);
    bbFP_toString(fp3,string3);
    printf("%s / %s = %s\n",
        string1,string2,string3);
    return 0;
}

int print_table(void) {
    const double pi = acos(-1.0);

    printf("static const I32 bbFP_sinTable[1025] = {\n");

    for (int i = 0; i <= 1024; i++) {
        long value = lround(65536.0 * sin(pi * i / 2048.0));

        printf("%ld,", value);

        if (i % 8 == 7)
            printf("\n");
        else
            printf(" ");
    }

    printf("\n};\n\n");

    printf("static const I32 bbFP_cordicTable[16] = {\n");

    for (int i = 0; i < 16; i++) {
        long value = lround(65536.0 * atan(ldexp(1.0, -i)) / pi);

        printf("%ld,", value);

        if (i % 8 == 7)
            printf("\n");
        else
            printf(" ");
    }

    printf("};\n\n");

    printf("static const I32 bbFP_atanTable[1025] = {\n");

    for (int i = 0; i <= 1024; i++) {
        long value = lround(65536.0 * atan(i / 1024.0) / pi);

        printf("%ld,", value);

        if (i % 8 == 7)
            printf("\n");
        else
            printf(" ");
    }

    printf("\n};\n\n");


    return 0;
}

int test_sine(void) {

    bbFP fp_in;
    bbFP fp_out;
    char* string_in;
    char string_out[bbFP_STRING_LENGTH];

    string_in = "0";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "0.25";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "0.5";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "0.75";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "1";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "1.25";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "1.5";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "1.75";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "2";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "-0.25";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "-0.5";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "-1.5";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "2.5";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);

    string_in = "NaN";
    bbFP_fromString(string_in,&fp_in);
    fp_out = bbFP_sinpi(fp_in);
    bbFP_toString(fp_out,string_out);
    printf("sin (pi * %s) = %s\n",string_in,string_out);



    return 0;
}
static const double pi = 3.14159265358979323846;
static void bbFP_testAtan2pi(bbFP y, bbFP x)
{
    bbFP result = bbFP_atan2pi(y, x);

    double expected = atan2((double)y, (double)x) / pi;
    double actual = (double)result / 65536.0;

    printf("atan2pi(%d, %d) = %.10f, "
           "expected %.10f, error %.2f LSB\n",
           y, x, actual, expected,
           (actual - expected) * 65536.0);
}

int test_atan2pi(void) {

    printf("test quadrants:\n");
    bbFP_testAtan2pi(0, 65536);
    bbFP_testAtan2pi(65536, 65536);
    bbFP_testAtan2pi(65536, 0);
    bbFP_testAtan2pi(65536, -65536);
    bbFP_testAtan2pi(0, -65536);
    bbFP_testAtan2pi(-65536, -65536);
    bbFP_testAtan2pi(-65536, 0);
    bbFP_testAtan2pi(-65536, 65536);


    printf("test asymmetric quadrants:\n");
    bbFP_testAtan2pi(65536, 131072);
    bbFP_testAtan2pi(65536, -131072);
    bbFP_testAtan2pi(-65536, -131072);
    bbFP_testAtan2pi(-65536, 131072);


    printf("test vector magnitudes:\n");
    bbFP_testAtan2pi(1, 2);
    bbFP_testAtan2pi(16, 32);
    bbFP_testAtan2pi(256, 512);
    bbFP_testAtan2pi(65536, 131072);
    bbFP_testAtan2pi(16777216, 33554432);

    return 0;
}

int main(void) {
    //to_from();
    //test_multiplication();
    //test_division();
    //print_table();
    //test_sine();
    test_atan2pi();
    return 0;
}