#ifndef DISASSEMBLER_H
#define DISASSEMBLER_H

// note: this module is not fully implemented 

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

typedef enum instruction_type_e {
    INSTRUCTION_TYPE_UNKNOWN,
    INSTRUCTION_TYPE_LUI,
    INSTRUCTION_TYPE_ORI,
    INSTRUCTION_TYPE_SW,
    INSTRUCTION_TYPE_JAL,
    INSTRUCTION_TYPE_SLL,
} instruction_type_t;

typedef struct instruction_s {
    instruction_type_t type;
    uint32_t           data;
    uint32_t           immediate;
    uint32_t           rs;
    uint32_t           rt;
    uint32_t           rd;
    uint32_t           sa;
    uint32_t           base;
    uint32_t           offset;
    uint32_t           target;
} instruction_t;

typedef struct disassembler_config_s {
    const char *file_path;
    const char *output_path;
    size_t      begin_offset; // inclusive
    size_t      end_offset;   // inclusive
} disassembler_config_t;

instruction_t decode_instruction(uint32_t data);
instruction_t decode_special_instruction(uint32_t data);
void print_instruction(instruction_t *i);
void disassemble(disassembler_config_t *config);
uint32_t read32_big_endian(FILE *f);
uint32_t read32_little_endian(FILE *f);
void print_binary_representation(uint32_t data);

#endif
