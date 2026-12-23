#include "n64.h"
#include <stdbool.h>

void n64_reset(n64_t *n64) {
    n64->vr4300.bus = &n64->bus;
    
    // todo
}

void n64_run(n64_t *n64) {
    while (true) {
        vr4300_fetch_decode_and_execute_instruction(&n64->vr4300);
    }
}
