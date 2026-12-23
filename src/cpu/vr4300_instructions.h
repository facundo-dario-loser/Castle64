#ifndef VR4300_INSTRUCTIONS_H
#define VR4300_INSTRUCTIONS_H

#include "vr4300.h"

void instruction_mtc0(vr4300_t *vr4300, uint8_t rt, uint8_t rd);
void instruction_lui(vr4300_t *vr4300, uint8_t rt, uint16_t immediate);
// void instruction_lui(vr4300_t *vr4300)

#endif // VR4300_INSTRUCTIONS_H