#ifndef N64_H
#define N64_H

#include "../cpu/vr4300.h"
#include "../rdram/rdram.h"

typedef struct n64_s {
    vr4300_t vr4300;
    rdram_t  rdram;
} n64_t;

#endif // N64_H