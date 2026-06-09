#ifndef DECODER_H
#define DECODER_H

#include "common.h"

/* RV32I opcode values - bits [6:0] of every instruction */
typedef enum {
    OP_R_TYPE  = 0x33,
    OP_I_ARITH = 0x13,
    OP_LOAD    = 0x03,
    OP_STORE   = 0x23,
    OP_BRANCH  = 0x63,
    OP_JAL     = 0x6F,
    OP_JALR    = 0x67,
    OP_LUI     = 0x37,
    OP_AUIPC   = 0x17,
    OP_SYSTEM  = 0x73
} opcode_t;

/* Holds all decoded fields of one 32-bit instruction */
typedef struct {
    uint32_t raw;
    uint32_t opcode;
    uint32_t rd;
    uint32_t funct3;
    uint32_t rs1;
    uint32_t rs2;
    uint32_t funct7;
    int32_t  imm;
    int      valid;
} decoded_instr_t;

/* Function prototypes */
void    decode_instruction(uint32_t raw, decoded_instr_t *out);
void    print_instruction(uint32_t addr, const decoded_instr_t *instr);
int32_t sign_extend(uint32_t val, int bit_width);

#endif /* DECODER_H */
