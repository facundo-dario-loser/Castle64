#include "game_pak.h"

#include <stdio.h>
#include <stdlib.h>

uint16_t(*read16)(FILE *f);
uint32_t(*read32)(FILE *f);
uint64_t(*read64)(FILE *f);

uint16_t read16_from_file_little_endian(FILE *f) {
    uint8_t byte1, byte2;

    fread(&byte1, 1, 1, f);
    fread(&byte2, 1, 1, f);

    return ((uint16_t)byte1 >> 8) | (uint16_t)byte2;
}

uint32_t read32_from_file_little_endian(FILE *f) {
    uint8_t byte1, byte2, byte3, byte4;

    fread(&byte1, 1, 1, f);
    fread(&byte2, 1, 1, f);
    fread(&byte3, 1, 1, f);
    fread(&byte4, 1, 1, f);

    return ((uint32_t)byte1 >> 24) | 
           ((uint32_t)byte2 >> 16) | 
           ((uint32_t)byte3 >> 8)  | 
           (uint32_t)byte4;
}

uint64_t read64_from_file_little_endian(FILE *f) {
    uint8_t byte1, byte2, byte3, byte4, byte5, byte6, byte7, byte8;

    fread(&byte1, 1, 1, f);
    fread(&byte2, 1, 1, f);
    fread(&byte3, 1, 1, f);
    fread(&byte4, 1, 1, f);
    fread(&byte5, 1, 1, f);
    fread(&byte6, 1, 1, f);
    fread(&byte7, 1, 1, f);
    fread(&byte8, 1, 1, f);

    return ((uint64_t)byte1 >> 56) | 
           ((uint64_t)byte2 >> 48) | 
           ((uint64_t)byte3 >> 40) | 
           ((uint64_t)byte4 >> 32) | 
           ((uint64_t)byte5 >> 24) | 
           ((uint64_t)byte6 >> 16) | 
           ((uint64_t)byte7 >> 8)  | 
           (uint64_t)byte8;
}

uint16_t read16_from_file_big_endian(FILE *f) {
    uint8_t byte1, byte2;

    fread(&byte1, 1, 1, f);
    fread(&byte2, 1, 1, f);

    return ((uint16_t)byte1 << 8) | (uint16_t)byte2;
}

uint32_t read32_from_file_big_endian(FILE *f) {
    uint8_t byte1, byte2, byte3, byte4;

    fread(&byte1, 1, 1, f);
    fread(&byte2, 1, 1, f);
    fread(&byte3, 1, 1, f);
    fread(&byte4, 1, 1, f);

    return ((uint32_t)byte1 << 24) | 
           ((uint32_t)byte2 << 16) | 
           ((uint32_t)byte3 << 8)  | 
           (uint32_t)byte4;
}

uint64_t read64_from_file_big_endian(FILE *f) {
    uint8_t byte1, byte2, byte3, byte4, byte5, byte6, byte7, byte8;

    fread(&byte1, 1, 1, f);
    fread(&byte2, 1, 1, f);
    fread(&byte3, 1, 1, f);
    fread(&byte4, 1, 1, f);
    fread(&byte5, 1, 1, f);
    fread(&byte6, 1, 1, f);
    fread(&byte7, 1, 1, f);
    fread(&byte8, 1, 1, f);

    return ((uint64_t)byte1 << 56) | 
           ((uint64_t)byte2 << 48) | 
           ((uint64_t)byte3 << 40) | 
           ((uint64_t)byte4 << 32) | 
           ((uint64_t)byte5 << 24) | 
           ((uint64_t)byte6 << 16) | 
           ((uint64_t)byte7 << 16) | 
           (uint64_t)byte8;
}

void game_pak_parse_header(const char *path_to_game_pak_file, game_pak_header_t *h) {
    FILE *game_pak_file = fopen(path_to_game_pak_file, "rb");

    if (!game_pak_file) {
        printf("[error]: couldn't open file '%s'\n", path_to_game_pak_file);
        exit(EXIT_FAILURE);
    }

    // hardcoded for now
    read16 = read16_from_file_big_endian;
    read32 = read32_from_file_big_endian;
    read64 = read64_from_file_big_endian;

    fread(&h->reserved_0, 1, 1, game_pak_file);

    uint8_t pi_bsd_dom1_configuration_flags_byte1; // offset 0x1
    uint8_t pi_bsd_dom1_configuration_flags_byte2; // offset 0x2
    uint8_t pi_bsd_dom1_configuration_flags_byte3; // offset 0x3

    fread(&pi_bsd_dom1_configuration_flags_byte1, 1, 1, game_pak_file);
    fread(&pi_bsd_dom1_configuration_flags_byte2, 1, 1, game_pak_file);
    fread(&pi_bsd_dom1_configuration_flags_byte3, 1, 1, game_pak_file);

    h->pi_bsd_dom1_rls = (uint8_t)((pi_bsd_dom1_configuration_flags_byte1 & 0x30) >> 4);
    h->pi_bsd_dom1_pgs = pi_bsd_dom1_configuration_flags_byte1 & 0x0F;
    h->pi_bsd_dom1_pwd = pi_bsd_dom1_configuration_flags_byte2;
    h->pi_bsd_dom1_lat = pi_bsd_dom1_configuration_flags_byte3;

    h->clock_rate       = read32(game_pak_file);
    h->boot_address     = read32(game_pak_file);
    h->libultra_version = read32(game_pak_file);
    h->check_code       = read64(game_pak_file);
    
    for (size_t i = 0; i < 8; i++) {
        fread(&h->reserved_1[i], 1, 1, game_pak_file);
    }

    for (size_t i = 0; i < 0x14; i++) {
        fread(&h->game_title[i], 1, 1, game_pak_file);
    }

    for (size_t i = 0; i < 7; i++) {
        fread(&h->reserved_2[i], 1, 1, game_pak_file);
    }

    for (size_t i = 0; i < 4; i++) {
        fread(&h->game_code[i], 1, 1, game_pak_file);
    }

    fread(&h->rom_version, 1, 1, game_pak_file);

    fclose(game_pak_file);
}

void game_pak_print_header(game_pak_header_t *h) {
    printf("[GAME PAK HEADER]\n");
    printf("reserved 0: 0x%01X\n", h->reserved_0);
    printf("pi bsd dom1 configuration flags: ");
    printf("(rls: 0x%01X) ", h->pi_bsd_dom1_rls);
    printf("(pgs: 0x%01X) ", h->pi_bsd_dom1_pgs);
    printf("(pwd: 0x%01X) ", h->pi_bsd_dom1_pwd);
    printf("(lat: 0x%01X)\n", h->pi_bsd_dom1_lat);
    printf("clock rate: 0x%08X\n", h->clock_rate);
    printf("boot address: 0x%08X\n", h->boot_address);
    printf("libultra version: %u\n", h->libultra_version);
    printf("check code: 0x%lu\n", h->check_code);
    printf("reserved 1: 0x");

    for (size_t i = 0; i < 8; i++) {
        printf("%01X", h->reserved_1[i]);
    }

    printf("\n");
    
    printf("game title: ");

    for (size_t i = 0; i < 0x14; i++) {
        printf("%c", h->game_title[i]);
    }

    printf("\n");

    printf("reserved 2: 0x");

    for (size_t i = 0; i < 7; i++) {
        printf("%01X", h->reserved_2[i]);
    }

    printf("\n");

    printf("game code: ");

    for (size_t i = 0; i < 4; i++) {
        printf("%c", h->game_code[i]);
    }

    switch (h->game_code[0]) {
        case 'N': printf(" (Game Pak)");                        break;
        case 'D': printf(" (64DD Disk)");                       break;
        case 'C': printf(" (Expandable Game: Game Pak Part)");  break;
        case 'E': printf(" (Expandable Game: 64DD Disk Part)"); break;
        case 'Z': printf(" (Aleck64 Game Pak)");                break;
    }

    switch(h->game_code[3]) {
        case 'A': printf(" (All)"); break;
        case 'B': printf(" (Brazil)"); break;
        case 'C': printf(" (China)"); break;
        case 'D': printf(" (Germany)"); break;
        case 'E': printf(" (North America)"); break;
        case 'F': printf(" (France)"); break;
        case 'G': printf(" (Gateway 64 (NTSC))"); break;
        case 'H': printf(" (Netherlands)"); break;
        case 'I': printf(" (Italy)"); break;
        case 'J': printf(" (Japan)"); break;
        case 'K': printf(" (Korea)"); break;
        case 'L': printf(" (Gateway 64 (PAL))"); break;
        case 'N': printf(" (Canada)"); break;
        case 'P': printf(" (Europe)"); break;
        case 'S': printf(" (Spain)"); break;
        case 'U': printf(" (Australia)"); break;
        case 'W': printf(" (Scandinavia)"); break;
        case 'X': printf(" (Europe)"); break;
        case 'Y': printf(" (Europe)"); break;
        case 'Z': printf(" (Europe)"); break; 
    }

    printf("\n");

    printf("rom version: %u\n", h->rom_version);
}
