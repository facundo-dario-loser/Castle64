#include "rdram.h"

uint8_t rdram_read8(rdram_t *rdram, uint32_t address) {
    return rdram->buffer[address];
}

void rdram_write8(rdram_t *rdram, uint32_t address, uint8_t value) {
    rdram->buffer[address] = value;
}
