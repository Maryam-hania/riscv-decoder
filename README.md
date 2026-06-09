# RISC-V RV32I Instruction Decoder

A command-line tool that reads a hex file of RISC-V machine code and prints
human-readable assembly. Built for MEDS Module 2, UET Lahore (Summer 2026).

## Build

    make          # standard build
    make debug    # with debug logging
    make release  # optimised
    make clean    # remove build files

## Usage

    ./bin/riscv-decoder <hex_file> [--verbose]

## Sample Output

    ./bin/riscv-decoder test/programs/mixed.hex

    RISC-V RV32I Instruction Decoder
    ================================
    Loaded 8 instructions from test/programs/mixed.hex

    0x00000000  00500113  addi   x2, x0, 5
    0x00000004  00A00193  addi   x3, x0, 10
    0x00000008  003100B3  add    x1, x2, x3
    0x0000000C  40310133  sub    x2, x2, x3
    0x00000010  0020A023  sw     x2, 0(x1)
    0x00000014  0000A103  lw     x2, 0(x1)
    0x00000018  FE209CE3  bne    x1, x2, -8
    0x0000001C  004000EF  jal    x1, 4

    Decoded 8 instructions (8 valid, 0 unknown)

## Testing

    make test       # run all tests
    make valgrind   # check for memory leaks

## Supported Instructions

| Type   | Instructions |
|--------|-------------|
| R-type | add, sub, and, or, xor, sll, srl, sra, slt, sltu |
| I-arith| addi, andi, ori, xori, slti, sltiu, slli, srli, srai |
| Load   | lb, lh, lw, lbu, lhu |
| Store  | sb, sh, sw |
| Branch | beq, bne, blt, bge, bltu, bgeu |
| Upper  | lui, auipc |
| Jump   | jal, jalr |
