#include "castle64.h"
#include "../game_pak/game_pak.h"
#include "../pif_rom/pif_rom.h"
#include <stdio.h>

void castle64_reset(castle64_t *castle64) {
    
    if (castle64->debug_flag) {
        game_pak_header_t h;
    
        game_pak_parse_header(castle64->path_to_game_pak_file, &h);
        game_pak_print_header(&h);
    }

    pif_rom_simulate(&castle64->n64, castle64->path_to_game_pak_file);
    
    if (castle64->debug_flag) {
        printf("\n[log]: pif rom executed successfully\n");
        vr4300_print_registers(&castle64->n64.vr4300);
    }

    // todo: initialize vr4300 rdram with bus rdram
    // todo: initialize the other components
    // todo: fetch and decode 1 instruction
}
