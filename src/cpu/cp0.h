#ifndef CP0_H
#define CP0_H

#include <stdint.h>

// has the MMU and TLB

typedef union cp0_e {
    // note: some regs are 32 bits. In that case i can just perform a cast
    uint64_t reg[32];

    struct {
        uint64_t index;        // 32 bits
        uint64_t random;       // 32 bits
        uint64_t entry_lo0;    // 32 or 64 bits depending on mode
        uint64_t entry_lo1;    // 32 or 64 bits depending on mode
        uint64_t context;      // 32 or 64 bits depending on mode
        uint64_t page_mask;    // 32 bits
        uint64_t wired;        // 32 bits
        uint64_t r7;           // ?
        uint64_t bad_v_addr;   // 32 or 64 bits depending on mode
        uint64_t count;        // 32 bits
        uint64_t entry_hi;     // 32 or 64 bits depending on mode
        uint64_t compare;      // 32 bits
        uint64_t status;       // 32 bits
        uint64_t cause;        // 32 bits
        uint64_t epc;          // 32 or 64 bits depending on mode
        uint64_t prid;         // 32 bits
        uint64_t config;       // 32 bits
        uint64_t lladdr;       // 32 bits
        uint64_t watch_lo;     // 32 bits
        uint64_t watch_hi;     // 32 bits
        uint64_t x_context;
        uint64_t r21;          // ?
        uint64_t r22;          // ?
        uint64_t r23;          // ?
        uint64_t r24;          // ?
        uint64_t r25;          // ?
        uint64_t parity_error; // 32 bits
        uint64_t cache_error;  // 32 bits
        uint64_t tag_lo;       // 32 bits
        uint64_t tag_hi;       // 32 bits
        uint64_t error_epc;    // 32 or 64 bits depending on mode
        uint64_t r31;          // ?
    };
} cp0_t;

void cp0_reset(cp0_t *cp0);
uint32_t cp0_translate_vaddr_to_paddr(cp0_t *cp0, uint32_t vaddr);

#endif // CP0_H