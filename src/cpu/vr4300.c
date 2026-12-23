#include "vr4300.h"
#include "vr4300_instructions.h"
#include <stdio.h>
#include <stdlib.h>

#define TODO(msg)  { printf("[todo]: %s\n", msg); exit(EXIT_FAILURE); }
#define ERROR(msg) { printf("[error]: %s\n", msg); exit(EXIT_FAILURE); }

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

void vr4300_print_binary_representation(uint32_t data) {
    for (int i = 3; i >= 0; i--) {
        for (int j = 7; j >= 0; j--) {
            if ((data >> ((8*i)+j)) & 0x1) {
                printf("1");
            } else {
                printf("0");
            }
        }
        printf(" ");
    }
}

void vr4300_fetch_decode_and_execute_instruction(vr4300_t *vr4300) {
    uint32_t instruction = vr4300_read32(vr4300, vr4300->pc);
    uint8_t opcode = (instruction >> 26) & 0x3F;

    switch (opcode) {
        
        case 0b010000: {
            if ((instruction >> 25) & 0x1) TODO("COP0 instruction not implemented yet")
            uint8_t copz_opcode = (instruction >> 21) & 0x1F;

            switch (copz_opcode) {
                case 0b00100: instruction_mtc0(vr4300, (instruction >> 16) & 0x1F, (instruction >> 11) & 0x1F); break;
                default: TODO("copz rs instruction not implemented yet")
            }
        } break;

        case 0b001111: instruction_lui(vr4300, (instruction >> 16) & 0x1F, instruction & 0xFFFF);
                       break;

        default: {
            printf("[error]: opcode not implemented yet ");
            vr4300_print_binary_representation(instruction);
            printf("\n");
            exit(EXIT_FAILURE);
        }
    }

    vr4300->pc += 4;
    vr4300->gpr[0] = 0; // just in case
}
