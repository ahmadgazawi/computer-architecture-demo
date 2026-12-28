#ifndef CODES_AND_ERRORS_H
#define CODES_AND_ERRORS_H

// Converts a decimal digit (0-9) into 8421 BCD, Excess-3, and 3321 codes.
void binaryCodesDemo(void);

// Performs single-digit BCD addition and Excess-3 addition with correction.
void bcdAndExcess3Addition(void);

// Converts a 4-bit value between Binary and Gray code.
void grayCodeDemo(void);

// Demonstrates even parity error detection and Hamming (7,4) error correction.
void errorDetectionCorrection(void);

#endif
