#include <stdio.h>
#include "castle64.h"
#include "../game_pak/game_pak.h"
#include "../pif_rom/pif_rom.h"

void castle64_run(castle64_t *castle64) {
    
    if (castle64->debug_flag) {
        game_pak_header_t h;
    
        game_pak_parse_header(castle64->path_to_game_pak_file, &h);
        game_pak_print_header(&h);
    }

    n64_reset(&castle64->n64);

    // execute ipl2 & ipl3
    pif_rom_simulate(&castle64->n64, castle64->path_to_game_pak_file);
    
    if (castle64->debug_flag) {
        printf("\n[log]: pif rom executed successfully\n");
        //vr4300_print_registers(&castle64->n64.vr4300);
    }

    n64_run(&castle64->n64);
}
