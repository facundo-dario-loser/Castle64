#include "castle64.h"
#include "../game_pak/game_pak.h"

void castle64_reset(castle64_t *castle64) {
    if (castle64->debug_flag) {
        game_pak_header_t h;

        game_pak_parse_header(castle64->path_to_game_pak_file, &h);
        game_pak_print_header(&h);
    }

    // todo
}
