#ifndef RDRAM_H
#define RDRAM_H

#include <stdint.h>

#define MB(n) ((n) * 1024 * 1024)

typedef struct rdram_s {
    uint8_t buffer[MB(4)];
} rdram_t;

// all memory is accessed using big endian

uint8_t rdram_read8(rdram_t *rdram, uint32_t address);
void rdram_write8(rdram_t *rdram, uint32_t address, uint8_t value);

#endif // RDRAM_H