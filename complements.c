#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "complements.h"

// 1. Diminished Radix (r-1)'s & Radix r's Complement
void complementsDemo(void) {
    int base, n, digits;
    printf("\n--- Diminished Radix (r-1)'s & Radix r's Complement ---\n");
    printf("Enter Base (e.g., 10 for decimal, 2 for binary): ");
    scanf("%d", &base);
    printf("Enter number of digits (n): ");
    scanf("%d", &digits);
    printf("Enter number (in base %d, positive integer): ", base);
    scanf("%d", &n);

    // Compute r^n
    int r_pow_n = 1;
    for (int i = 0; i < digits; i++) r_pow_n *= base;

    int dim_comp = (r_pow_n - 1) - n;
    int rad_comp = dim_comp + 1;

    if (base == 2) {
        // Convert binary-formatted decimal input (e.g., 101) to actual value
        int val = 0, temp = n, p = 1;
        while (temp > 0) {
            val += (temp % 10) * p;
            p *= 2;
            temp /= 10;
        }
        // Apply bitmask to keep only the requested number of bits
        int mask = (1 << digits) - 1;
        dim_comp = (~val) & mask;
        rad_comp = (dim_comp + 1) & mask;

        printf("Original:        "); printBinary(val, digits); printf("\n");
        printf("1's Complement:  "); printBinary(dim_comp, digits); printf("\n");
        printf("2's Complement:  "); printBinary(rad_comp, digits); printf("\n");
    } else {
        printf("(%d-1)'s Complement (Diminished Radix): %0*d\n", base, digits, dim_comp);
        printf("%d's Complement (Radix):              %0*d\n", base, digits, rad_comp % r_pow_n);
    }
}

// 2. Subtraction using 9's & 10's Complements
void subtractComplementsDemo(void) {
    int M, N, r_pow_n = 10000; // Fixed to 4 decimal digits (10^4)
    printf("\n--- Subtraction in Decimal (4 digits: M - N) ---\n");
    printf("Enter M (0-9999): "); scanf("%d", &M);
    printf("Enter N (0-9999): "); scanf("%d", &N);

    // 9's complement (Diminished Radix)
    int nines_N = (r_pow_n - 1) - N;
    int sum9 = M + nines_N;
    printf("\n[1] 9's Complement (Diminished Radix):\n");
    printf("    9's complement of N = %04d\n", nines_N);
    printf("    M + 9's(N) = %d\n", sum9);
    if (sum9 >= r_pow_n) {
        // End-around carry: add the carry back to the result
        printf("    End-around carry! Result = +%04d\n", (sum9 % r_pow_n) + 1);
    } else {
        // No carry means negative result; take 9's complement
        printf("    No carry -> Negative! Take 9's comp: -%04d\n", (r_pow_n - 1) - sum9);
    }

    // 10's complement (Radix)
    int tens_N = r_pow_n - N;
    int sum10 = M + tens_N;
    printf("\n[2] 10's Complement (Radix):\n");
    printf("    10's complement of N = %04d\n", tens_N);
    printf("    M + 10's(N) = %d\n", sum10);
    if (sum10 >= r_pow_n) {
        // Discard the carry for a positive result
        printf("    Carry discarded! Result = +%04d\n", sum10 % r_pow_n);
    } else {
        // No carry means negative result; take 10's complement
        printf("    No carry -> Negative! Take 10's comp: -%04d\n", r_pow_n - sum10);
    }
}

// 3. Binary Representation & Sign Bit Extension
void representationAndSignExt(void) {
    int num;
    printf("\n--- Binary Representation & Sign Extension ---\n");
    printf("Enter a signed integer (-7 to 7): ");
    scanf("%d", &num);

    int mag = abs(num) & 0x07; // 3-bit magnitude
    int sign_mag_4 = (num < 0) ? (0x08 | mag) : mag;
    int ones_4 = (num < 0) ? ((~mag) & 0x0F) : mag;
    int twos_4 = (num < 0) ? (((~mag) + 1) & 0x0F) : mag;

    printf("4-bit Sign-Magnitude: "); printBinary(sign_mag_4, 4); printf("\n");
    printf("4-bit 1's Complement: "); printBinary(ones_4, 4); printf("\n");
    printf("4-bit 2's Complement: "); printBinary(twos_4, 4); printf("\n");

    // Sign extension from 4-bit to 8-bit by replicating the MSB
    int sign_bit = (twos_4 >> 3) & 1;
    int ext_8 = twos_4 | (sign_bit ? 0xF0 : 0x00);
    printf("\nSign Extension (4-bit -> 8-bit 2's Comp):\n");
    printf("    4-bit: "); printBinary(twos_4, 4); printf("\n");
    printf("    8-bit: "); printBinary(ext_8, 8); printf(" (MSB '%d' copied left)\n", sign_bit);
}

// 4. Overflow Detection (4-bit Unsigned & Signed)
void overflowDemo(void) {
    int a, b;
    printf("\n--- Overflow Detection (4-bit Numbers) ---\n");
    printf("Enter A (0 to 15): "); scanf("%d", &a);
    printf("Enter B (0 to 15): "); scanf("%d", &b);

    unsigned int u_sum = a + b;
    // Unsigned overflow occurs if the sum exceeds 4-bit max (15)
    int unsigned_ovf = (u_sum > 15);

    // Interpret inputs as 4-bit signed values (-8 to +7)
    int sa = (a >= 8) ? a - 16 : a;
    int sb = (b >= 8) ? b - 16 : b;
    int s_res = (u_sum & 0x0F);
    int s_res_val = (s_res >= 8) ? s_res - 16 : s_res;

    // Signed overflow occurs when same-sign operands yield an opposite-sign sum
    int signed_ovf = ((sa > 0 && sb > 0 && s_res_val < 0) ||
                      (sa < 0 && sb < 0 && s_res_val >= 0));

    printf("Binary A + B = "); printBinary(a, 4); printf(" + ");
    printBinary(b, 4); printf(" = "); printBinary(u_sum & 0x0F, 4);
    printf(" (Carry out: %d)\n", (u_sum >> 4) & 1);

    printf("Unsigned (%d + %d = %d): %s\n", a, b, u_sum & 0x0F,
           unsigned_ovf ? "OVERFLOW!" : "No Overflow");
    printf("Signed   (%d + %d = %d): %s\n", sa, sb, s_res_val,
           signed_ovf ? "OVERFLOW!" : "No Overflow");
}
