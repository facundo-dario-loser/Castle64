#ifndef VR4300_H
#define VR4300_H

#include <stdint.h>
#include "cp0.h"
#include "fpu.h"

// notes:
// r0 is hardwired to a value of zero.
// r31 is the link register used by JAL and JALR instructions.
// CPU registers can operate as either 32-bit or 64-bit registers, depending on the VR4300 processor mode of operation.

typedef struct vr4300_s {
    uint64_t gpr[32]; // general purpose registers
    
    // special registers:
    uint64_t pc;
    uint64_t hi;
    uint64_t lo;
    uint8_t  llbit; // is just 1 bit
    cp0_t    cp0;
    fpu_t    fpu;
} vr4300_t;

void vr4300_reset(vr4300_t *vr4300);

#endif // VR4300_H
