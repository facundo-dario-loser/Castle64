#ifndef FPU_H
#define FPU_H

#include <stdint.h>

// this is the cp1

typedef struct fpu_s {
    uint64_t fpr[32]; // floating point operation registers
    uint32_t fcr0;
    uint32_t fcr31;
} fpu_t;

void fpu_reset(fpu_t *fpu);

#endif // FPU_H