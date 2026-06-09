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
