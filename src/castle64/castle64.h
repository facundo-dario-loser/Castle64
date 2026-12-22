#ifndef CASTLE64_H
#define CASTLE64_H

#include <stdbool.h>
#include "../n64/n64.h"

typedef struct castle64_s {
    n64_t       n64;
    bool        debug_flag;
    const char *path_to_game_pak_file;
} castle64_t;

typedef struct castle64_config_s {
    bool        debug_flag;
    const char *path_to_game_pak_file;
} castle64_config_t;

void castle64_reset(castle64_t *castle64);

#endif // CASTLE_64