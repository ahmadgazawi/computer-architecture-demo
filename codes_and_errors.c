#include <stdio.h>
#include "utils.h"
#include "codes_and_errors.h"

// 5. Binary Codes: 8421 (BCD), Excess-3, and 3321
void binaryCodesDemo(void) {
    int d;
    // Lookup table for 3321 weighted code (digits 0 to 9)
    const char *code3321[10] = {
        "0000", "0001", "0010", "0011", "0101",
        "0110", "1000", "1001", "1100", "1101"
    };

    printf("\n--- Binary Codes for Decimal Digit (0-9) ---\n");
    printf("Enter digit (0-9): ");
    scanf("%d", &d);
    if (d < 0 || d > 9) { printf("Invalid digit!\n"); return; }

    printf("8421 (BCD): "); printBinary(d, 4); printf("\n");
    printf("Excess-3:   "); printBinary(d + 3, 4); printf("\n");
    printf("3321 Code:  %s\n", code3321[d]);
}

// 6. BCD Adder & Excess-3 Addition
void bcdAndExcess3Addition(void) {
    int a, b;
    printf("\n--- BCD Adder & Excess-3 Addition (Single Digit 0-9) ---\n");
    printf("Enter digit A (0-9): "); scanf("%d", &a);
    printf("Enter digit B (0-9): "); scanf("%d", &b);

    // BCD Addition (8421)
    int raw = a + b;
    printf("\n[1] BCD Addition (8421):\n");
    printf("    Binary sum = "); printBinary(raw, 5); printf(" (%d)\n", raw);
    if (raw > 9) {
        // Add 0110 (6) to adjust invalid BCD sums (> 9)
        int corrected = raw + 6;
        printf("    Sum > 9 -> Add 0110 (6)!\n");
        printf("    Corrected BCD = "); printBinary((corrected >> 4) & 1, 4);
        printf(" "); printBinary(corrected & 0x0F, 4);
        printf(" (Decimal: %d)\n", a + b);
    } else {
        printf("    Valid BCD: "); printBinary(raw, 4); printf(" (Decimal: %d)\n", raw);
    }

    // Excess-3 Addition
    int exA = a + 3, exB = b + 3;
    int exSum = exA + exB;
    int carry = (exSum > 15);
    int exRes = exSum & 0x0F;
    printf("\n[2] Excess-3 Addition:\n");
    printf("    (%d -> ", a); printBinary(exA, 4); printf(") + (%d -> ", b);
    printBinary(exB, 4); printf(") = "); printBinary(exSum, 5); printf("\n");
    if (carry) {
        // Carry = 1 -> add 0011 (3)
        exRes = (exRes + 3) & 0x0F;
        printf("    Carry = 1 -> Add 0011 (3)! Result: 0001 ");
        printBinary(exRes, 4); printf("\n");
    } else {
        // Carry = 0 -> subtract 0011 (3)
        exRes = (exRes - 3) & 0x0F;
        printf("    Carry = 0 -> Subtract 0011 (3)! Result: ");
        printBinary(exRes, 4); printf("\n");
    }
}

// 7. Gray Code Converter (Binary <-> Gray)
void grayCodeDemo(void) {
    unsigned int num;
    printf("\n--- Gray Code Converter (4-bit) ---\n");
    printf("Enter a 4-bit number in decimal (0-15): ");
    scanf("%u", &num);
    num &= 0x0F;

    // Binary to Gray: num XOR (num >> 1)
    unsigned int gray = num ^ (num >> 1);

    // Gray back to Binary via cumulative XOR shifts
    unsigned int back = gray;
    for (unsigned int mask = gray >> 1; mask != 0; mask >>= 1) {
        back ^= mask;
    }

    printf("Binary:          "); printBinary(num, 4); printf("\n");
    printf("Gray Code:       "); printBinary(gray, 4); printf("\n");
    printf("Back to Binary:  "); printBinary(back, 4); printf("\n");
}

// 8. Error Detection (Even Parity) & Error Correction (Hamming 7,4)
void errorDetectionCorrection(void) {
    int d[4];
    printf("\n--- Error Detection (Even Parity) & Correction (Hamming 7,4) ---\n");
    printf("Enter 4 data bits (e.g., 1 0 1 1): ");
    scanf("%d %d %d %d", &d[0], &d[1], &d[2], &d[3]);

    // Even parity bit calculation
    int parity = d[0] ^ d[1] ^ d[2] ^ d[3];
    printf("\n[1] Error Detection (Even Parity):\n");
    printf("    Data: %d%d%d%d | Parity bit: %d -> Sent: %d%d%d%d%d\n",
           d[0], d[1], d[2], d[3], parity, d[0], d[1], d[2], d[3], parity);

    // Hamming (7,4) encoding: parity bits at positions 1, 2, 4
    int h[8] = {0};
    h[3] = d[0]; h[5] = d[1]; h[6] = d[2]; h[7] = d[3];
    h[1] = h[3] ^ h[5] ^ h[7];
    h[2] = h[3] ^ h[6] ^ h[7];
    h[4] = h[5] ^ h[6] ^ h[7];

    printf("\n[2] Hamming (7,4) Encoded Codeword (pos 1..7): ");
    for (int i = 1; i <= 7; i++) printf("%d", h[i]);
    printf("\n");

    // Simulate a single-bit transmission error
    int errPos;
    printf("    Enter bit position to flip/corrupt (1-7, or 0 for no error): ");
    scanf("%d", &errPos);
    if (errPos >= 1 && errPos <= 7) h[errPos] ^= 1;

    printf("    Received Codeword: ");
    for (int i = 1; i <= 7; i++) printf("%d", h[i]);
    printf("\n");

    // Compute syndrome bits to locate the flipped bit
    int s1 = h[1] ^ h[3] ^ h[5] ^ h[7];
    int s2 = h[2] ^ h[3] ^ h[6] ^ h[7];
    int s4 = h[4] ^ h[5] ^ h[6] ^ h[7];
    int syndrome = s1 + (s2 * 2) + (s4 * 4);

    if (syndrome == 0) {
        printf("    Syndrome = 0 -> No error detected!\n");
    } else {
        printf("    Syndrome = %d -> Error detected at bit position %d!\n", syndrome, syndrome);
        h[syndrome] ^= 1; // Flip the erroneous bit back to correct it
        printf("    Corrected Codeword: ");
        for (int i = 1; i <= 7; i++) printf("%d", h[i]);
        printf("\n");
    }
}
