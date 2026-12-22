#include "cp0.h"
#include <stdio.h>
#include <stdlib.h>

#define TODO(msg)  { printf("[todo]: %s\n", msg); exit(EXIT_FAILURE); }
#define ERROR(msg) { printf("[error]: %s\n", msg); exit(EXIT_FAILURE); }

void cp0_reset(cp0_t *cp0) {
    // cp0->index undefined initial value
    // todo
}

uint32_t cp0_translate_vaddr_to_paddr(cp0_t *cp0, uint32_t vaddr) {
    if (vaddr <= 0x7FFFFFFF) TODO("vaddr translation for KUSEG not implemented yet")
    if (vaddr <= 0x9FFFFFFF) return (vaddr - 0x80000000); // KSEG0
    if (vaddr <= 0xBFFFFFFF) return (vaddr - 0xA0000000); // KSEG1
    if (vaddr <= 0xDFFFFFFF) TODO("vaddr translation for KSSEG not implemented yet")
    if (vaddr <= 0xFFFFFFFF) TODO("vaddr translation for KSEG3 not implemented yet")
}
