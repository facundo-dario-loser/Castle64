#ifndef N64_H
#define N64_H

#include "../cpu/vr4300.h"
#include "../rcp/rcp.h"
#include "../bus/bus.h"

typedef struct n64_s {
    vr4300_t vr4300;
    rcp_t    rcp;
    bus_t    bus;
} n64_t;

void n64_reset(n64_t *n64);
void n64_run(n64_t *n64);

#endif // N64_H
