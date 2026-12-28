#ifndef MEMORY_ARCH_H
#define MEMORY_ARCH_H

// Simulates a direct-mapped cache and tracks hits/misses.
void directMappedCacheDemo(void);

// Decodes a 32-bit physical address into Tag, Index, and Block Offset.
void addressBreakdownDemo(void);

// Calculates multi-level Average Memory Access Time (AMAT).
void amatCalculatorDemo(void);

// Compares FIFO and LRU cache replacement policies.
void replacementPoliciesDemo(void);

// Prints a step-by-step trace of the MESI cache coherence protocol.
void mesiCoherenceDemo(void);

// Computes total HDD access time (seek + rotational latency + transfer).
void hddAccessTimeDemo(void);

#endif
