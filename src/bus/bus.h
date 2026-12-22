#ifndef BUS_H
#define BUS_H

#include <stdint.h>

// it represents the rcp to access any memory

#define KB(n) ((n) * 1024)
#define MB(n) ((n) * 1024 * 1024)

typedef struct bus_s {
    uint8_t rdram[MB(4)]; // it could be 8 mb
    uint8_t imem[KB(4)];   // for instructions
    uint8_t dmem[KB(4)];   // for data
} bus_t;

uint8_t bus_read8(bus_t *bus, uint32_t paddr);
uint16_t bus_read16(bus_t *bus, uint32_t paddr);
uint32_t bus_read32(bus_t *bus, uint32_t paddr);
uint64_t bus_read64(bus_t *bus, uint32_t paddr);

void bus_write8(bus_t *bus, uint32_t paddr, uint8_t value);
void bus_write16(bus_t *bus, uint32_t paddr, uint16_t value);
void bus_write32(bus_t *bus, uint32_t paddr, uint32_t value);
void bus_write64(bus_t *bus, uint32_t paddr, uint64_t value);

#endif // BUS_H
