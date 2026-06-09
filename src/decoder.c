#include "decoder.h"
#include <stdio.h>
#include <string.h>

/* Sign-extend a value from bit_width bits to full 32 bits.
   Example: 0xFFF in 12 bits = -1 after sign extension */
int32_t sign_extend(uint32_t val, int bit_width)
{
    uint32_t sign_bit = 1U << (bit_width - 1);
    return (int32_t)((val ^ sign_bit) - sign_bit);
}

/* I-type: immediate is bits [31:20], sign-extended to 32 bits */
static int32_t decode_imm_i(uint32_t raw)
{
    return sign_extend(EXTRACT_BITS(raw, 31, 20), 12);
}

/* S-type: immediate split across [31:25] and [11:7] */
static int32_t decode_imm_s(uint32_t raw)
{
    uint32_t imm = (EXTRACT_BITS(raw, 31, 25) << 5) | EXTRACT_BITS(raw, 11, 7);
    return sign_extend(imm, 12);
}

/* B-type: scrambled bits [12|10:5|4:1|11] - bit 0 always zero */
static int32_t decode_imm_b(uint32_t raw)
{
    uint32_t imm = (EXTRACT_BITS(raw, 31, 31) << 12) |
                   (EXTRACT_BITS(raw,  7,  7) << 11) |
                   (EXTRACT_BITS(raw, 30, 25) <<  5) |
                   (EXTRACT_BITS(raw, 11,  8) <<  1);
    return sign_extend(imm, 13);
}

/* U-type: upper 20 bits placed at [31:12], lower 12 bits are zero */
static int32_t decode_imm_u(uint32_t raw)
{
    return (int32_t)(raw & 0xFFFFF000);
}

/* J-type: scrambled bits [20|10:1|11|19:12] - bit 0 always zero */
static int32_t decode_imm_j(uint32_t raw)
{
    uint32_t imm = (EXTRACT_BITS(raw, 31, 31) << 20) |
                   (EXTRACT_BITS(raw, 19, 12) << 12) |
                   (EXTRACT_BITS(raw, 20, 20) << 11) |
                   (EXTRACT_BITS(raw, 30, 21) <<  1);
    return sign_extend(imm, 21);
}

/* Master decode function - extracts all fields from raw 32-bit instruction */
void decode_instruction(uint32_t raw, decoded_instr_t *out)
{
    memset(out, 0, sizeof(*out));
    out->raw    = raw;
    out->valid  = 1;

    /* Extract common fields present in all instruction formats */
    out->opcode = EXTRACT_BITS(raw,  6,  0);
    out->rd     = EXTRACT_BITS(raw, 11,  7);
    out->funct3 = EXTRACT_BITS(raw, 14, 12);
    out->rs1    = EXTRACT_BITS(raw, 19, 15);
    out->rs2    = EXTRACT_BITS(raw, 24, 20);
    out->funct7 = EXTRACT_BITS(raw, 31, 25);

    /* Decode immediate based on instruction type */
    switch ((opcode_t)out->opcode) {
        case OP_R_TYPE:                          break;
        case OP_I_ARITH:
        case OP_LOAD:
        case OP_JALR:   out->imm = decode_imm_i(raw); break;
        case OP_STORE:  out->imm = decode_imm_s(raw); break;
        case OP_BRANCH: out->imm = decode_imm_b(raw); break;
        case OP_LUI:
        case OP_AUIPC:  out->imm = decode_imm_u(raw); break;
        case OP_JAL:    out->imm = decode_imm_j(raw); break;
        default:        out->valid = 0;                break;
    }
}

/* R-type: register-register operations */
static void print_r_type(const decoded_instr_t *d)
{
    const char *name = "UNKNOWN";
    if      (d->funct7 == 0x00 && d->funct3 == 0x0) name = "add";
    else if (d->funct7 == 0x20 && d->funct3 == 0x0) name = "sub";
    else if (d->funct7 == 0x00 && d->funct3 == 0x7) name = "and";
    else if (d->funct7 == 0x00 && d->funct3 == 0x6) name = "or";
    else if (d->funct7 == 0x00 && d->funct3 == 0x4) name = "xor";
    else if (d->funct7 == 0x00 && d->funct3 == 0x1) name = "sll";
    else if (d->funct7 == 0x00 && d->funct3 == 0x5) name = "srl";
    else if (d->funct7 == 0x20 && d->funct3 == 0x5) name = "sra";
    else if (d->funct7 == 0x00 && d->funct3 == 0x2) name = "slt";
    else if (d->funct7 == 0x00 && d->funct3 == 0x3) name = "sltu";
    printf("%-6s x%u, x%u, x%u", name, d->rd, d->rs1, d->rs2);
}

/* I-type arithmetic: immediate operations */
static void print_i_arith(const decoded_instr_t *d)
{
    const char *name = "UNKNOWN";
    if      (d->funct3 == 0x0) name = "addi";
    else if (d->funct3 == 0x7) name = "andi";
    else if (d->funct3 == 0x6) name = "ori";
    else if (d->funct3 == 0x4) name = "xori";
    else if (d->funct3 == 0x2) name = "slti";
    else if (d->funct3 == 0x3) name = "sltiu";
    else if (d->funct3 == 0x1) name = "slli";
    else if (d->funct3 == 0x5) name = (d->funct7 == 0x20) ? "srai" : "srli";

    if (d->funct3 == 0x1 || d->funct3 == 0x5)
        printf("%-6s x%u, x%u, %d", name, d->rd, d->rs1, d->imm & 0x1F);
    else
        printf("%-6s x%u, x%u, %d", name, d->rd, d->rs1, d->imm);
}

/* Load: rd = Memory[rs1 + imm] */
static void print_load(const decoded_instr_t *d)
{
    const char *name = "UNKNOWN";
    if      (d->funct3 == 0x0) name = "lb";
    else if (d->funct3 == 0x1) name = "lh";
    else if (d->funct3 == 0x2) name = "lw";
    else if (d->funct3 == 0x4) name = "lbu";
    else if (d->funct3 == 0x5) name = "lhu";
    printf("%-6s x%u, %d(x%u)", name, d->rd, d->imm, d->rs1);
}

/* Store: Memory[rs1 + imm] = rs2 */
static void print_store(const decoded_instr_t *d)
{
    const char *name = "UNKNOWN";
    if      (d->funct3 == 0x0) name = "sb";
    else if (d->funct3 == 0x1) name = "sh";
    else if (d->funct3 == 0x2) name = "sw";
    printf("%-6s x%u, %d(x%u)", name, d->rs2, d->imm, d->rs1);
}

/* Branch: if (rs1 op rs2) PC += imm */
static void print_branch(const decoded_instr_t *d)
{
    const char *name = "UNKNOWN";
    if      (d->funct3 == 0x0) name = "beq";
    else if (d->funct3 == 0x1) name = "bne";
    else if (d->funct3 == 0x4) name = "blt";
    else if (d->funct3 == 0x5) name = "bge";
    else if (d->funct3 == 0x6) name = "bltu";
    else if (d->funct3 == 0x7) name = "bgeu";
    printf("%-6s x%u, x%u, %d", name, d->rs1, d->rs2, d->imm);
}

/* Print one decoded instruction in required output format */
void print_instruction(uint32_t addr, const decoded_instr_t *d)
{
    printf("0x%08X  %08X  ", addr, d->raw);

    if (!d->valid) { printf("UNKNOWN\n"); return; }

    switch ((opcode_t)d->opcode) {
        case OP_R_TYPE:  print_r_type(d);  break;
        case OP_I_ARITH: print_i_arith(d); break;
        case OP_LOAD:    print_load(d);    break;
        case OP_STORE:   print_store(d);   break;
        case OP_BRANCH:  print_branch(d);  break;
        case OP_LUI:
            printf("%-6s x%u, 0x%X", "lui", d->rd, (uint32_t)d->imm >> 12);
            break;
        case OP_AUIPC:
            printf("%-6s x%u, 0x%X", "auipc", d->rd, (uint32_t)d->imm >> 12);
            break;
        case OP_JAL:
            printf("%-6s x%u, %d", "jal", d->rd, d->imm);
            break;
        case OP_JALR:
            printf("%-6s x%u, %d(x%u)", "jalr", d->rd, d->imm, d->rs1);
            break;
        default:
            printf("UNKNOWN");
            break;
    }
    printf("\n");
}
