#ifndef CP0_H
#define CP0_H

#include <stdint.h>

// has the MMU and TLB

typedef struct cp0_s {
    // note: some regs are 32 bits. In that case i can just perform a cast
    uint64_t reg[32];
} cp0_t;

#endif // CP0_H