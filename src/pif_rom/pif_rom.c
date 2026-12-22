#include "pif_rom.h"
#include <stdio.h>
#include <stdlib.h>

void pif_rom_simulate(n64_t *n64, const char *path_to_game_pak_file) {

    // set gpr's
    for (size_t i = 0; i < 32; i++) {
        if (i == 11) {
            n64->vr4300.gpr[11] = 0xFFFFFFFFA4000040;
            continue;
        }

        if (i == 20) {
            n64->vr4300.gpr[20] = 0x0000000000000001;
            continue;
        }

        if (i == 22) {
            n64->vr4300.gpr[22] = 0x000000000000003F;
            continue;
        }
        
        if (i == 29) {
            n64->vr4300.gpr[29] = 0xFFFFFFFFA4001FF0;
            continue;
        }

        n64->vr4300.gpr[i] = 0;
    }

    // set cp0 regs
    for (size_t i = 0; i < 32; i++) {
        if (i == 1) {
            n64->vr4300.cp0.reg[i] = 0x0000001F;
            continue;
        }

        if (i == 12) {
            n64->vr4300.cp0.reg[i] = 0x34000000;
            continue;
        }

        if (i == 15) {
            n64->vr4300.cp0.reg[i] = 0x00000B00;
            continue;
        }

        if (i == 16) {
            n64->vr4300.cp0.reg[i] = 0x0006E463;
            continue;
        }

        n64->vr4300.cp0.reg[i] = 0;
    }

    FILE *game_pak_file = fopen(path_to_game_pak_file, "rb");

    if (!game_pak_file) {
        printf("[error]: couldn't open file '%s'\n", path_to_game_pak_file);
        exit(EXIT_FAILURE);
    }

    fread(n64->bus.dmem, 1, 0x1000, game_pak_file);
    n64->vr4300.pc = 0xA4000040;

    fclose(game_pak_file);
}
