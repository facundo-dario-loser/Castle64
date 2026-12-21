#ifndef GAME_PAK_H
#define GAME_PAK_H

#include <stdint.h>

typedef struct game_pak_header_s {
    uint8_t  reserved_0;
    uint8_t  pi_bsd_dom1_rls;
    uint8_t  pi_bsd_dom1_pgs;
    uint8_t  pi_bsd_dom1_pwd;
    uint8_t  pi_bsd_dom1_lat;
    uint32_t clock_rate;
    uint32_t boot_address;
    uint32_t libultra_version;
    uint64_t check_code;
    uint8_t  reserved_1[8];
    uint8_t  game_title[0x14];
    uint8_t  reserved_2[7];
    uint8_t  game_code[4];
    uint8_t  rom_version;
    //uint8_t  ipl3[0xFC0];
} game_pak_header_t;

void game_pak_parse_header(const char *path_to_game_pak_file, game_pak_header_t *h);
void game_pak_print_header(game_pak_header_t *h);

#endif // GAME_PAK_H