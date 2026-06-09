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
