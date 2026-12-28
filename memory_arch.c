#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include "memory_arch.h"

// 9. Direct-Mapped Cache Simulator
void directMappedCacheDemo(void) {
    int lines = 8;
    int cache[8];
    int valid[8] = {0}; // Valid bit array
    int seq[] = {0, 8, 0, 6, 8};
    int n = 5, hits = 0, misses = 0;

    printf("\n--- Direct-Mapped Cache Trace (N = %d lines) ---\n", lines);
    printf("Block Sequence: 0, 8, 0, 6, 8\n\n");
    printf("Access\tBlock\tIndex\tOutcome\n");
    printf("--------------------------------\n");

    for (int i = 0; i < n; i++) {
        int block = seq[i];
        int index = block % lines; // Direct mapping rule

        if (valid[index] && cache[index] == block) {
            printf("%d\t%d\t%d\tHIT\n", i + 1, block, index);
            hits++;
        } else {
            // Occupied line with a different block indicates a conflict miss
            const char *type = valid[index] ? "MISS (Conflict)" : "MISS (Compulsory)";
            printf("%d\t%d\t%d\t%s\n", i + 1, block, index, type);
            valid[index] = 1;
            cache[index] = block;
            misses++;
        }
    }
    printf("\nTotal Hits: %d | Total Misses: %d | Hit Ratio: %.1f%%\n",
           hits, misses, (hits * 100.0) / n);
}

// 10. Cache Address Breakdown (32-bit)
void addressBreakdownDemo(void) {
    uint32_t addr;
    int sets, blockSize;
    printf("\n--- Cache Address Breakdown (32-bit) ---\n");
    printf("Enter 32-bit hex address (e.g., 1A2B3C4D): 0x");
    scanf("%x", &addr);
    printf("Enter Block Size in bytes (power of 2, e.g., 64): ");
    scanf("%d", &blockSize);
    printf("Enter Number of Sets (power of 2, e.g., 256): ");
    scanf("%d", &sets);

    // Compute bit widths for each address field
    int offsetBits = (int)log2(blockSize);
    int indexBits  = (int)log2(sets);
    int tagBits    = 32 - indexBits - offsetBits;

    // Extract fields using bit shifts and masks
    uint32_t offset = addr & ((1U << offsetBits) - 1);
    uint32_t index  = (addr >> offsetBits) & ((1U << indexBits) - 1);
    uint32_t tag    = addr >> (offsetBits + indexBits);

    printf("\nBit Field Sizes -> Tag: %d bits | Index: %d bits | Offset: %d bits\n",
           tagBits, indexBits, offsetBits);
    printf("Decoded Values  -> Tag: 0x%X | Index: %u (0x%X) | Offset: %u\n",
           tag, index, index, offset);
}

// 11. Multi-Level AMAT Calculator
void amatCalculatorDemo(void) {
    double l1_hit, l1_miss_rate, l2_hit, l2_miss_rate, dram_penalty;
    printf("\n--- Multi-Level AMAT Calculator ---\n");
    printf("L1 Hit Time (cycles): "); scanf("%lf", &l1_hit);
    printf("L1 Miss Rate (e.g., 0.05 for 5%%): "); scanf("%lf", &l1_miss_rate);
    printf("L2 Hit Time (cycles): "); scanf("%lf", &l2_hit);
    printf("L2 Local Miss Rate (e.g., 0.20 for 20%%): "); scanf("%lf", &l2_miss_rate);
    printf("Main Memory Miss Penalty (cycles): "); scanf("%lf", &dram_penalty);

    // Compute effective L2 time first, then total system AMAT
    double amat_l2 = l2_hit + (l2_miss_rate * dram_penalty);
    double amat    = l1_hit + (l1_miss_rate * amat_l2);

    printf("\nL2 Effective Access Time = %.2f cycles\n", amat_l2);
    printf("Total System AMAT        = %.2f cycles\n", amat);
}

// 12. Cache Replacement Policies (FIFO vs LRU)
void replacementPoliciesDemo(void) {
    char ref[] = {'A','B','C','D','A','B','E','A','B','C','D','E'};
    int n = 12, frames = 3;

    // FIFO using a circular pointer
    char f_cache[3] = {0, 0, 0};
    int fifo_ptr = 0, fifo_hits = 0;
    for (int i = 0; i < n; i++) {
        int hit = 0;
        for (int j = 0; j < frames; j++)
            if (f_cache[j] == ref[i]) hit = 1;

        if (hit) {
            fifo_hits++;
        } else {
            f_cache[fifo_ptr] = ref[i];
            fifo_ptr = (fifo_ptr + 1) % frames;
        }
    }

    // LRU tracking the most recent access timestamp per frame
    char l_cache[3] = {0, 0, 0};
    int last_used[3] = {-1, -1, -1};
    int lru_hits = 0;
    for (int i = 0; i < n; i++) {
        int hit_idx = -1;
        for (int j = 0; j < frames; j++)
            if (l_cache[j] == ref[i]) hit_idx = j;

        if (hit_idx != -1) {
            lru_hits++;
            last_used[hit_idx] = i;
        } else {
            // Find the least recently used frame to evict
            int victim = 0;
            for (int j = 1; j < frames; j++)
                if (last_used[j] < last_used[victim]) victim = j;
            l_cache[victim] = ref[i];
            last_used[victim] = i;
        }
    }

    printf("\n--- Cache Replacement Policies (3 Frames) ---\n");
    printf("Reference String: A, B, C, D, A, B, E, A, B, C, D, E\n\n");
    printf("FIFO: %d Hits, %d Misses (Hit Rate: %.1f%%)\n",
           fifo_hits, n - fifo_hits, (fifo_hits * 100.0) / n);
    printf("LRU : %d Hits, %d Misses (Hit Rate: %.1f%%)\n",
           lru_hits, n - lru_hits, (lru_hits * 100.0) / n);
}

// 13. MESI Cache Coherence Protocol Trace
void mesiCoherenceDemo(void) {
    printf("\n--- MESI Coherence Protocol Trace ---\n");
    printf("Initially: X = 5 in Memory, Core 0 = I, Core 1 = I\n\n");
    printf("Step | Core Action       | Bus Event              | C0     | C1     | Mem X\n");
    printf("-----+-------------------+------------------------+--------+--------+----------\n");
    printf("1    | Core 0 Read X     | BusRd (no sharer)      | E (5)  | I      | 5\n");
    printf("2    | Core 0 Write X=10 | None (silent E -> M!)  | M (10) | I      | 5 (stale)\n");
    printf("3    | Core 1 Read X     | BusRd (C0 flushes)     | S (10) | S (10) | 10\n");
    printf("4    | Core 1 Write X=20 | BusUpgr (inval C0)     | I      | M (20) | 10 (stale)\n");
}

// 14. HDD Total Access Time Calculator
void hddAccessTimeDemo(void) {
    double seek_ms, rpm, size_mb, rate_mbs;
    printf("\n--- HDD Total Access Time Calculator ---\n");
    printf("Average Seek Time (ms, e.g., 8): "); scanf("%lf", &seek_ms);
    printf("Spindle Speed (RPM, e.g., 7200): "); scanf("%lf", &rpm);
    printf("Data Size to Transfer (MiB, e.g., 1): "); scanf("%lf", &size_mb);
    printf("Transfer Rate (MiB/s, e.g., 160): "); scanf("%lf", &rate_mbs);

    // Average rotational latency is half of a full revolution in ms
    double rot_latency = 0.5 * (60000.0 / rpm);
    // Data transfer time converted to milliseconds
    double transfer_ms = (size_mb / rate_mbs) * 1000.0;
    double total = seek_ms + rot_latency + transfer_ms;

    printf("\nAvg Rotational Latency = %.2f ms\n", rot_latency);
    printf("Data Transfer Time     = %.2f ms\n", transfer_ms);
    printf("Total Disk Access Time = %.2f ms\n", total);
}
