#include "disassembler.h"
#include <stdlib.h>

instruction_t decode_instruction(uint32_t data) {
    uint8_t opcode = (uint8_t)((data >> 26) & 0x3F);

    instruction_t i = {
        .data = data,
    };

    switch (opcode) {
        case 0b001111: {
            i.type      = INSTRUCTION_TYPE_LUI;
            i.rt        = (data >> 16) & 0x1F;
            i.immediate = data & 0xFFFF;
        } break;

        case 0b001101: {
            i.type      = INSTRUCTION_TYPE_ORI;
            i.rs        = (data >> 21) & 0x1F;
            i.rt        = (data >> 16) & 0x1F;
            i.immediate = data & 0xFFFF;
        } break;

        case 0b101011: {
            i.type   = INSTRUCTION_TYPE_SW;
            i.base   = (data >> 21) & 0x1F;
            i.rt     = (data >> 16) & 0x1F;
            i.offset = data & 0xFFFF;
        } break;

        case 0b000011: {
            i.type   = INSTRUCTION_TYPE_JAL;
            i.target = data & 0x3FFFFFF;
        } break;

        case 0b000000: return decode_special_instruction(data);

        default: {
            i.type = INSTRUCTION_TYPE_UNKNOWN;
        }
    }

    return i;
}

instruction_t decode_special_instruction(uint32_t data) {
    uint8_t opcode = data & 0x3F;

    instruction_t i = {
        .data = data,
    };

    switch (opcode) {
        case 0b000000: {
            i.type = INSTRUCTION_TYPE_SLL;
            i.rt   = (data >> 16) & 0x1F;
            i.rd   = (data >> 11) & 0x1F;
            i.sa   = (data >> 6) & 0x1F;
        } break;

        default: {
            i.type = INSTRUCTION_TYPE_UNKNOWN;
        }
    }

    return i;
}

void print_instruction(instruction_t *i) {
    switch (i->type) {
        case INSTRUCTION_TYPE_LUI: {
            printf("LUI {rt: 0x%02X, immediate: 0x%04X}\n", i->rt, i->immediate);
        } break;

        case INSTRUCTION_TYPE_ORI: {
            printf("ORI {rs: 0x%02X, rt: 0x%02X, immediate: 0x%04X}\n", i->rs, i->rt, i->immediate);
        } break;

        case INSTRUCTION_TYPE_SW: {
            printf("SW {base: 0x%02X, rt: 0x%02X, offset: 0x%04X}\n", i->base, i->rt, i->offset);
        } break;

        case INSTRUCTION_TYPE_JAL: {
            printf("JAL {target: 0x%07X}\n", i->target);
        } break;

        case INSTRUCTION_TYPE_SLL: {
            printf("SLL {rt: 0x%02X, rd: 0x%02X, sa: 0x%02X}\n", i->rt, i->rd, i->sa);
        } break;
    }
}

void disassemble(disassembler_config_t *config) {
    FILE *f = fopen(config->file_path, "rb");

    if (!f) {
        printf("[error]: couldn't open file '%s'\n", config->file_path);
        exit(EXIT_FAILURE);
    }

    // check file size
    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    
    if ((file_size % 4) != 0) {
        printf("[error]: file size of '%ld' is not a multiple of 4 bytes\n", file_size);
    }

    fseek(f, 0x1000, SEEK_SET);
    size_t current_offset = 0x1000;

    while (current_offset <= 0x1000 + (4 * 20)) {
        uint32_t data             = read32_big_endian(f);
        instruction_t instruction = decode_instruction(data);

        if (instruction.type == INSTRUCTION_TYPE_UNKNOWN) {
            printf("[0x%08lX]: 0x%08X (", current_offset, instruction.data);
            print_binary_representation(instruction.data);
            printf(") Unknown\n");

            fclose(f);
            exit(EXIT_FAILURE);
        }

        printf("[0x%08lX]: ", current_offset);
        print_instruction(&instruction);

        current_offset += 4;
    }

    fclose(f);
}

uint32_t read32_big_endian(FILE *f) {
    uint8_t b1, b2, b3, b4;

    fread(&b1, 1, 1, f);
    fread(&b2, 1, 1, f);
    fread(&b3, 1, 1, f);
    fread(&b4, 1, 1, f);

    return ((uint32_t)b1 << 24) | ((uint32_t)b2 << 16) | ((uint32_t)b3 << 8) | (uint32_t)b4; 
}

uint32_t read32_little_endian(FILE *f) {
    printf("[error]: uint32_t read32_little_endian(FILE *f) not implemented yet\n");
    exit(EXIT_FAILURE);
}

void print_binary_representation(uint32_t data) {
    for (int i = 3; i >= 0; i--) {
        for (int j = 7; j >= 0; j--) {
            if ((data >> ((8*i)+j)) & 0x1) {
                printf("1");
            } else {
                printf("0");
            }
        }
        printf(" ");
    }
}
