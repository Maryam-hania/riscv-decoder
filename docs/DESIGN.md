# Design Notes — RISC-V RV32I Instruction Decoder

## Module Structure

- memory.c  — hex file loading, byte-level memory access
- decoder.c — field extraction, immediate decoding, formatted output
- main.c    — CLI parsing, memory lifecycle, instruction loop

## Key Decisions

### Fixed-width types everywhere
uint32_t for all register/instruction values, int32_t for signed immediates.
Never plain int — size is compiler-dependent.

### EXTRACT_BITS macro
All bit-field extraction uses EXTRACT_BITS(val, high, low) from common.h.
Maps directly to RISC-V spec notation inst[high:low].

### Per-format immediate decoders
Each format (I, S, B, U, J) has its own static decode_imm_x() function.
B-type and J-type have scrambled bit layouts — keeping them separate makes
bugs easier to find and fix.

### opcode_t enum
Named constants (OP_R_TYPE, OP_LOAD etc.) instead of magic hex numbers
in switch statements.

### Memory always freed
calloc used for zero-initialised memory. free() always called before exit,
pointer set to NULL immediately after.

## Immediate Encoding

| Format | Bits | Notes |
|--------|------|-------|
| I | [31:20] | 12-bit, straightforward |
| S | [31:25]+[11:7] | Split across two fields |
| B | [31][7][30:25][11:8] | Scrambled, bit 0 always 0 |
| U | [31:12] | Upper 20 bits, lower 12 zero |
| J | [31][19:12][20][30:21] | Most scrambled, bit 0 always 0 |
