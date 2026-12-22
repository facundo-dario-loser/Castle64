#ifndef VR4300_H
#define VR4300_H

#include <stdint.h>
#include "cp0.h"
#include "fpu.h"
#include "../bus/bus.h"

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

    bus_t   *bus; // it has to point to n64 bus
} vr4300_t;

void vr4300_reset(vr4300_t *vr4300);

uint8_t vr4300_read8(vr4300_t *vr4300, uint32_t vaddr);
uint16_t vr4300_read16(vr4300_t *vr4300, uint32_t vaddr);
uint32_t vr4300_read32(vr4300_t *vr4300, uint32_t vaddr);
uint64_t vr4300_read64(vr4300_t *vr4300, uint32_t vaddr);

void vr4300_write8(vr4300_t *vr4300, uint32_t vaddr, uint8_t value);
void vr4300_write16(vr4300_t *vr4300, uint32_t vaddr, uint16_t value);
void vr4300_write32(vr4300_t *vr4300, uint32_t vaddr, uint32_t value);
void vr4300_write64(vr4300_t *vr4300, uint32_t vaddr, uint64_t value);

void vr4300_print_registers(vr4300_t *vr4300);

void vr4300_fetch_decode_and_execute_instruction(vr4300_t *vr4300);

#endif // VR4300_H
