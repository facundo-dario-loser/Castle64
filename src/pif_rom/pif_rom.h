#ifndef PIF_ROM_H
#define PIF_ROM_H

#include "../n64/n64.h"

// ipl1 & ipl2
void pif_rom_simulate(n64_t *n64, const char *path_to_game_pak_file);

#endif // PIF_ROM_H