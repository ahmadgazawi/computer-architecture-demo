#include <stdio.h>
#include "complements.h"
#include "codes_and_errors.h"
#include "memory_arch.h"

int main(void) {
    int choice;

    // Main interactive loop; terminates when user selects 0
    do {
        printf("\n==================================================\n");
        printf("  Digital Logic & Computer Memory Simulator       \n");
        printf("==================================================\n");
        printf("--- [Part A] Binary & Digital Logic ---\n");
        printf("1.  Diminished Radix & Radix Complement\n");
        printf("2.  Subtract using Complements (9's & 10's)\n");
        printf("3.  Binary Representation & Sign Bit Extension\n");
        printf("4.  Overflow (Signed & Unsigned 4-bit)\n");
        printf("5.  Binary Codes (8421 BCD, Excess-3, 3321)\n");
        printf("6.  BCD Adder & Excess-3 Addition\n");
        printf("7.  Gray Code Converter\n");
        printf("8.  Error Detection (Parity) & Correction (Hamming)\n");
        printf("\n--- [Part B] Cache & Memory Architecture ---\n");
        printf("9.  Direct-Mapped Cache Simulator\n");
        printf("10. Cache Address Breakdown (Tag/Index/Offset)\n");
        printf("11. Multi-Level AMAT Calculator\n");
        printf("12. Replacement Policies (FIFO vs LRU)\n");
        printf("13. MESI Cache Coherence Protocol Trace\n");
        printf("14. HDD Total Access Time Calculator\n");
        printf("0.  Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        // Dispatch selected simulation module
        switch (choice) {
            case 1:  complementsDemo(); break;
            case 2:  subtractComplementsDemo(); break;
            case 3:  representationAndSignExt(); break;
            case 4:  overflowDemo(); break;
            case 5:  binaryCodesDemo(); break;
            case 6:  bcdAndExcess3Addition(); break;
            case 7:  grayCodeDemo(); break;
            case 8:  errorDetectionCorrection(); break;
            case 9:  directMappedCacheDemo(); break;
            case 10: addressBreakdownDemo(); break;
            case 11: amatCalculatorDemo(); break;
            case 12: replacementPoliciesDemo(); break;
            case 13: mesiCoherenceDemo(); break;
            case 14: hddAccessTimeDemo(); break;
            case 0:  printf("Exiting...\n"); break;
            default: printf("Invalid option!\n");
        }
    } while (choice != 0);

    return 0;
}
