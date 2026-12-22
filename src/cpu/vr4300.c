#include "vr4300.h"
#include <stdio.h>

void vr4300_reset(vr4300_t *vr4300) {
    // todo
}

// todo: add an align check

uint8_t vr4300_read8(vr4300_t *vr4300, uint32_t vaddr) {
    uint32_t paddr = cp0_translate_vaddr_to_paddr(&vr4300->cp0, vaddr);
    return bus_read8(vr4300->bus, paddr);
}

uint16_t vr4300_read16(vr4300_t *vr4300, uint32_t vaddr) {
    uint32_t paddr = cp0_translate_vaddr_to_paddr(&vr4300->cp0, vaddr);
    return bus_read16(vr4300->bus, paddr);
}

uint32_t vr4300_read32(vr4300_t *vr4300, uint32_t vaddr) {
    uint32_t paddr = cp0_translate_vaddr_to_paddr(&vr4300->cp0, vaddr);
    return bus_read32(vr4300->bus, paddr);
}

uint64_t vr4300_read64(vr4300_t *vr4300, uint32_t vaddr) {
    uint32_t paddr = cp0_translate_vaddr_to_paddr(&vr4300->cp0, vaddr);
    return bus_read64(vr4300->bus, paddr);
}

void vr4300_write8(vr4300_t *vr4300, uint32_t vaddr, uint8_t value) {
    uint32_t paddr = cp0_translate_vaddr_to_paddr(&vr4300->cp0, vaddr);
    bus_write8(vr4300->bus, paddr, value);
}

void vr4300_write16(vr4300_t *vr4300, uint32_t vaddr, uint16_t value) {
    uint32_t paddr = cp0_translate_vaddr_to_paddr(&vr4300->cp0, vaddr);
    bus_write16(vr4300->bus, paddr, value);
}

void vr4300_write32(vr4300_t *vr4300, uint32_t vaddr, uint32_t value) {
    uint32_t paddr = cp0_translate_vaddr_to_paddr(&vr4300->cp0, vaddr);
    bus_write32(vr4300->bus, paddr, value);
}

void vr4300_write64(vr4300_t *vr4300, uint32_t vaddr, uint64_t value) {
    uint32_t paddr = cp0_translate_vaddr_to_paddr(&vr4300->cp0, vaddr);
    bus_write64(vr4300->bus, paddr, value);
}

void vr4300_print_registers(vr4300_t *vr4300) {
    printf("\n[VR4300]:\n");

    for (size_t i = 0; i < 32; i++) {
        printf("gpr%lu: 0x%016lX\n", i, vr4300->gpr[i]);
    }

    printf("pc: 0x%016lX\n", vr4300->pc);
    printf("hi: 0x%016lX\n", vr4300->hi);
    printf("lo: 0x%016lX\n", vr4300->lo);
    printf("llbit: %d\n", vr4300->llbit ? 1 : 0);
    
    // todo: print cp0 & fpu
    //printf("\n");
}
