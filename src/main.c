#include <stdio.h>
#include <stdlib.h>
#include "castle64/castle64.h"

int main(int argc, char **argv) {

    if (argc < 2) {
        printf("[error]: the path to the game pak file was not provided\n");
        printf("usage: ./castle64 path_to_game_pak_file\n");
        exit(EXIT_FAILURE);
    }

    castle64_t castle64 = {
        .debug_flag            = true,
        .path_to_game_pak_file = argv[1],
    };

    castle64_reset(&castle64);
    
    return 0;
}
