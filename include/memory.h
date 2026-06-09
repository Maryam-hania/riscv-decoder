#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

/* Load hex file into memory array, returns number of words loaded */
int load_hex_file(const char *filename, uint8_t *memory, size_t mem_size);

/* Read 4 bytes from memory at addr and return as 32-bit word */
uint32_t mem_read_word(const uint8_t *memory, uint32_t addr);

#endif /* MEMORY_H */
