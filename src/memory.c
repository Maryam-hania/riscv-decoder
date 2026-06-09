#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Load hex file into memory array.
   Each line contains one 32-bit word in hex.
   Stored as little-endian (RISC-V convention).
   Returns number of words loaded, or -1 on error. */
int load_hex_file(const char *filename, uint8_t *memory, size_t mem_size)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) { perror("Error opening hex file"); return -1; }

    char line[64];
    uint32_t addr = 0;
    int words_loaded = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        /* Skip blank lines and comments */
        if (line[0] == '\n' || line[0] == '/' || line[0] == '#') continue;

        if (addr + 3 >= mem_size) {
            fprintf(stderr, "Warning: hex file exceeds memory size\n");
            break;
        }

        uint32_t word = (uint32_t)strtoul(line, NULL, 16);

        /* Little-endian: least significant byte at lowest address */
        memory[addr + 0] = (word >>  0) & 0xFF;
        memory[addr + 1] = (word >>  8) & 0xFF;
        memory[addr + 2] = (word >> 16) & 0xFF;
        memory[addr + 3] = (word >> 24) & 0xFF;

        LOG("Loaded 0x%08X at addr 0x%08X", word, addr);
        addr += 4;
        words_loaded++;
    }

    fclose(fp);
    return words_loaded;
}

/* Read 4 bytes from memory and reassemble into 32-bit word */
uint32_t mem_read_word(const uint8_t *memory, uint32_t addr)
{
    uint32_t word = 0;
    word |= (uint32_t)memory[addr + 0] <<  0;
    word |= (uint32_t)memory[addr + 1] <<  8;
    word |= (uint32_t)memory[addr + 2] << 16;
    word |= (uint32_t)memory[addr + 3] << 24;
    return word;
}
