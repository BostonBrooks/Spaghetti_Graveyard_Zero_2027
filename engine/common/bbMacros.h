#ifndef BB_MACROS_H
#define BB_MACROS_H

#define CONCAT1(x,y) x##y
#define CONCAT2(x,y) CONCAT1(x,y)

#define BB_HAS_ARGS(...) (0 __VA_OPT__(+ 1))

#endif