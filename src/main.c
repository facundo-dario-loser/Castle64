#include <stdio.h>
#include <stdlib.h>
#include "game_pak/game_pak.h"

int main(int argc, char **argv) {

    if (argc < 2) {
        printf("[error]: the path to the game pak file was not provided\n");
        printf("usage: ./castle64 path_to_game_pak_file\n");
        exit(EXIT_FAILURE);
    }

    game_pak_header_t h;

    game_pak_parse_header(argv[1], &h);
    game_pak_print_header(&h);
    
    return 0;
}
