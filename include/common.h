#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

/* Number of registers and memory size constants */
#define NUM_REGISTERS   32
#define MEMORY_SIZE     65536
#define PC_START        0x00000000
#define OPCODE_MASK     0x7F

/* Extract bits [high:low] from a 32-bit value */
#define EXTRACT_BITS(val, high, low) \
    (((val) >> (low)) & ((1U << ((high) - (low) + 1)) - 1))

/* Debug logging - only active when compiled with -DDEBUG */
#ifdef DEBUG
    #define LOG(fmt, ...) \
        fprintf(stderr, "[DEBUG %s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#else
    #define LOG(fmt, ...)
#endif

#endif /* COMMON_H */
