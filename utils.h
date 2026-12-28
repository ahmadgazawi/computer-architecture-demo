#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

// Helper function to print an unsigned integer in binary with a fixed bit width.
// Uses static inline to avoid multiple definition linker errors across files.
static inline void printBinary(unsigned int num, int bits) {
    for (int i = bits - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

#endif
