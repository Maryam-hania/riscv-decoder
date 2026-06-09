#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "memory.h"
#include "decoder.h"

static void print_usage(const char *prog)
{
    fprintf(stderr, "Usage: %s <hex_file> [--verbose]\n", prog);
}

int main(int argc, char *argv[])
{
    if (argc < 2) { print_usage(argv[0]); return EXIT_FAILURE; }

    const char *hex_file = argv[1];
    int verbose = 0;
    for (int i = 2; i < argc; i++)
        if (strcmp(argv[i], "--verbose") == 0 || strcmp(argv[i], "-v") == 0)
            verbose = 1;

    /* Allocate and zero-initialise memory */
    uint8_t *memory = calloc(MEMORY_SIZE, sizeof(uint8_t));
    if (memory == NULL) {
        fprintf(stderr, "Error: could not allocate memory\n");
        return EXIT_FAILURE;
    }

    int num_instructions = load_hex_file(hex_file, memory, MEMORY_SIZE);
    if (num_instructions < 0) { free(memory); return EXIT_FAILURE; }

    printf("RISC-V RV32I Instruction Decoder\n");
    printf("================================\n");
    printf("Loaded %d instruction%s from %s\n\n",
           num_instructions, num_instructions == 1 ? "" : "s", hex_file);

    if (verbose)
        printf("Memory: %d bytes | PC start: 0x%08X\n\n", MEMORY_SIZE, PC_START);

    printf("%-12s %-10s %s\n", "Addr", "Hex", "Assembly");
    printf("---------- ---------- -------------------------\n");

    int valid_count = 0, unknown_count = 0;
    for (int i = 0; i < num_instructions; i++) {
        uint32_t addr = (uint32_t)(i * 4);
        uint32_t raw  = mem_read_word(memory, addr);
        decoded_instr_t instr;
        decode_instruction(raw, &instr);
        print_instruction(addr, &instr);
        if (instr.valid) valid_count++;
        else             unknown_count++;
    }

    printf("\nDecoded %d instruction%s (%d valid, %d unknown)\n",
           num_instructions, num_instructions == 1 ? "" : "s",
           valid_count, unknown_count);

    free(memory);
    memory = NULL;
    return EXIT_SUCCESS;
}
