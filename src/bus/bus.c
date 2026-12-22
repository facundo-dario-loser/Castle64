#include "bus.h"
#include <stdio.h>
#include <stdlib.h>

#define TODO(msg)  { printf("[todo]: %s\n", msg); exit(EXIT_FAILURE); }
#define ERROR(msg) { printf("[error]: %s\n", msg); exit(EXIT_FAILURE); }

uint8_t bus_read8(bus_t *bus, uint32_t paddr) {
    if (paddr <= 0x003FFFFF) return bus->rdram[paddr];

    // todo: support expansion pak (extends rdram to 0x007FFFFF)
    if (paddr <= 0x007FFFFF) TODO("expasion pak not implemented yet")

    if (paddr <= 0x03EFFFFF) ERROR("accesing an unused rdram region (0x00800000 - 0x03EFFFFF)")

    if (paddr <= 0x03FFFFFF) TODO("rdram registers not implemented yet")

    if (paddr <= 0x04000FFF) return bus->dmem[paddr - 0x04000000];

    if (paddr <= 0x04001FFF) return bus->imem[paddr - 0x04001000];

    if (paddr <= 0x0403FFFF) ERROR("accessing an unused rdram region (0x04002000 - 0x0403FFFF)")

    if (paddr <= 0x040FFFFF) TODO("sp registers not implemented yet")

    if (paddr <= 0x041FFFFF) TODO("dp command registers not implemented yet")

    if (paddr <= 0x042FFFFF) TODO("dp span registers not implemented yet")

    if (paddr <= 0x043FFFFF) TODO("mips interface not implemented yet")

    if (paddr <= 0x044FFFFF) TODO("video interface not implemented yet")

    if (paddr <= 0x045FFFFF) TODO("audio interface not implemented yet")

    if (paddr <= 0x046FFFFF) TODO("peripheral interface not implemented yet")

    if (paddr <= 0x047FFFFF) TODO("rdram interface not implemented yet")

    if (paddr <= 0x048FFFFF) TODO("serial interface not implemented yet")

    if (paddr <= 0x04FFFFFF) ERROR("accessing an unused rdram region (0x04900000 - 0x04FFFFFF)")

    if (paddr <= 0x05FFFFFF) TODO("catridge domain 2 address 1 not implemented yet")

    if (paddr <= 0x07FFFFFF) TODO("catridge domain 1 address 1 not implemented yet")

    if (paddr <= 0x0FFFFFFF) TODO("catridge domain 2 address 2 not implemented yet")

    if (paddr <= 0x1FBFFFFF) TODO("catridge domain 1 address 2 not implemented yet")

    if (paddr <= 0x1FC007BF) TODO("pif boot rom not implemented yet")

    if (paddr <= 0x1FC007FF) TODO("pif ram not implemented yet")

    if (paddr <= 0x1FCFFFFF) ERROR("accessing an unused rdram region (0x1FC00800 - 0x1FCFFFFF)")

    if (paddr <= 0x7FFFFFFF) TODO("cartridge domain 1 address 3")

    if (paddr <= 0xFFFFFFFF) TODO("accessing an unknown memory region ?")

    return 0x00;
}

uint16_t bus_read16(bus_t *bus, uint32_t paddr) {
    return ((uint16_t)bus_read8(bus, paddr) << 8) | 
           ((uint16_t)bus_read8(bus, paddr+1));
}

uint32_t bus_read32(bus_t *bus, uint32_t paddr) {
    return ((uint32_t)bus_read8(bus, paddr) << 24)   |
           ((uint32_t)bus_read8(bus, paddr+1) << 16) |
           ((uint32_t)bus_read8(bus, paddr+2) << 8)  |
           ((uint32_t)bus_read8(bus, paddr+3));
}

uint64_t bus_read64(bus_t *bus, uint32_t paddr) {
    return ((uint64_t)bus_read8(bus, paddr) << 56)   |
           ((uint64_t)bus_read8(bus, paddr+1) << 48) |
           ((uint64_t)bus_read8(bus, paddr+2) << 40) |
           ((uint64_t)bus_read8(bus, paddr+3) << 32) |
           ((uint64_t)bus_read8(bus, paddr+4) << 24) |
           ((uint64_t)bus_read8(bus, paddr+5) << 16) |
           ((uint64_t)bus_read8(bus, paddr+6) << 8)  |
           ((uint64_t)bus_read8(bus, paddr+7));
}

void bus_write8(bus_t *bus, uint32_t paddr, uint8_t value) {
    if (paddr <= 0x003FFFFF) {
        bus->rdram[paddr] = value;
        return;
    }

    // todo: support expansion pak (extends rdram to 0x007FFFFF)
    if (paddr <= 0x007FFFFF) TODO("expasion pak not implemented yet")

    if (paddr <= 0x03EFFFFF) ERROR("accesing an unused rdram region (0x00800000 - 0x03EFFFFF)")

    if (paddr <= 0x03FFFFFF) TODO("rdram registers not implemented yet")

    if (paddr <= 0x04000FFF) {
        bus->dmem[paddr - 0x04000000] = value;
        return;
    }

    if (paddr <= 0x04001FFF) {
        bus->imem[paddr - 0x04001000] = value;
        return;
    }

    if (paddr <= 0x0403FFFF) ERROR("accessing an unused rdram region (0x04002000 - 0x0403FFFF)")

    if (paddr <= 0x040FFFFF) TODO("sp registers not implemented yet")

    if (paddr <= 0x041FFFFF) TODO("dp command registers not implemented yet")

    if (paddr <= 0x042FFFFF) TODO("dp span registers not implemented yet")

    if (paddr <= 0x043FFFFF) TODO("mips interface not implemented yet")

    if (paddr <= 0x044FFFFF) TODO("video interface not implemented yet")

    if (paddr <= 0x045FFFFF) TODO("audio interface not implemented yet")

    if (paddr <= 0x046FFFFF) TODO("peripheral interface not implemented yet")

    if (paddr <= 0x047FFFFF) TODO("rdram interface not implemented yet")

    if (paddr <= 0x048FFFFF) TODO("serial interface not implemented yet")

    if (paddr <= 0x04FFFFFF) ERROR("accessing an unused rdram region (0x04900000 - 0x04FFFFFF)")

    if (paddr <= 0x05FFFFFF) TODO("catridge domain 2 address 1 not implemented yet")

    if (paddr <= 0x07FFFFFF) TODO("catridge domain 1 address 1 not implemented yet")

    if (paddr <= 0x0FFFFFFF) TODO("catridge domain 2 address 2 not implemented yet")

    if (paddr <= 0x1FBFFFFF) TODO("catridge domain 1 address 2 not implemented yet")

    if (paddr <= 0x1FC007BF) TODO("pif boot rom not implemented yet")

    if (paddr <= 0x1FC007FF) TODO("pif ram not implemented yet")

    if (paddr <= 0x1FCFFFFF) ERROR("accessing an unused rdram region (0x1FC00800 - 0x1FCFFFFF)")

    if (paddr <= 0x7FFFFFFF) TODO("cartridge domain 1 address 3")

    if (paddr <= 0xFFFFFFFF) TODO("accessing an unknown memory region ?")
}

void bus_write16(bus_t *bus, uint32_t paddr, uint16_t value) {
    bus_write8(bus, paddr, (uint8_t)((value >> 8) & 0xFF));
    bus_write8(bus, paddr+1, (uint8_t)(value & 0xFF));
}

void bus_write32(bus_t *bus, uint32_t paddr, uint32_t value) {
    bus_write8(bus, paddr, (uint8_t)((value >> 24) & 0xFF));
    bus_write8(bus, paddr+1, (uint8_t)((value >> 16) & 0xFF));
    bus_write8(bus, paddr+2, (uint8_t)((value >> 8) & 0xFF));
    bus_write8(bus, paddr+3, (uint8_t)(value & 0xFF));
}

void bus_write64(bus_t *bus, uint32_t paddr, uint64_t value) {
    bus_write8(bus, paddr, (uint8_t)((value >> 56) & 0xFF));
    bus_write8(bus, paddr+1, (uint8_t)((value >> 48) & 0xFF));
    bus_write8(bus, paddr+2, (uint8_t)((value >> 40) & 0xFF));
    bus_write8(bus, paddr+3, (uint8_t)((value >> 32) & 0xFF));
    bus_write8(bus, paddr+4, (uint8_t)((value >> 24) & 0xFF));
    bus_write8(bus, paddr+5, (uint8_t)((value >> 16) & 0xFF));
    bus_write8(bus, paddr+6, (uint8_t)((value >> 8) & 0xFF));
    bus_write8(bus, paddr+7, (uint8_t)(value & 0xFF));
}
