#include "vr4300_instructions.h"

void instruction_mtc0(vr4300_t *vr4300, uint8_t rt, uint8_t rd) {
    vr4300->cp0.reg[rd] = vr4300->gpr[rt] & 0xFFFFFFFF;
}

void instruction_lui(vr4300_t *vr4300, uint8_t rt, uint16_t immediate) {
    vr4300->gpr[rt] = (uint64_t)(int64_t)(int32_t)((uint32_t)immediate << 16);
}
