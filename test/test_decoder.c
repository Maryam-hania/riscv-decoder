#include <stdio.h>
#include <stdint.h>
#include "decoder.h"

static int tests_run = 0, tests_passed = 0;

#define TEST_EQUAL(label, got, expected) do { \
    tests_run++; \
    if ((got) == (expected)) { printf("  [PASS] %s\n", label); tests_passed++; } \
    else { printf("  [FAIL] %s: got %d, expected %d\n", label, (int)(got), (int)(expected)); } \
} while(0)

static void test_sign_extend(void) {
    printf("\n--- sign_extend ---\n");
    TEST_EQUAL("0xFFF,12 == -1",    sign_extend(0xFFF, 12), -1);
    TEST_EQUAL("0x7FF,12 == 2047",  sign_extend(0x7FF, 12), 2047);
    TEST_EQUAL("0x005,12 == 5",     sign_extend(0x005, 12), 5);
    TEST_EQUAL("0x800,12 == -2048", sign_extend(0x800, 12), -2048);
}

static void test_r_type(void) {
    printf("\n--- R-type: add x4, x5, x10 ---\n");
    decoded_instr_t d;
    decode_instruction(0x00A28233, &d);
    TEST_EQUAL("opcode==0x33", d.opcode, 0x33);
    TEST_EQUAL("rd==4",        d.rd,     4);
    TEST_EQUAL("rs1==5",       d.rs1,    5);
    TEST_EQUAL("rs2==10",      d.rs2,    10);
    TEST_EQUAL("valid==1",     d.valid,  1);
}

static void test_i_type(void) {
    printf("\n--- I-type: addi x2, x0, 5 ---\n");
    decoded_instr_t d;
    decode_instruction(0x00500113, &d);
    TEST_EQUAL("opcode==0x13", d.opcode, 0x13);
    TEST_EQUAL("rd==2",        d.rd,     2);
    TEST_EQUAL("rs1==0",       d.rs1,    0);
    TEST_EQUAL("imm==5",       d.imm,    5);
    TEST_EQUAL("valid==1",     d.valid,  1);
}

static void test_s_type(void) {
    printf("\n--- S-type: sw x2, 0(x1) ---\n");
    decoded_instr_t d;
    decode_instruction(0x0020A023, &d);
    TEST_EQUAL("opcode==0x23", d.opcode, 0x23);
    TEST_EQUAL("rs1==1",       d.rs1,    1);
    TEST_EQUAL("rs2==2",       d.rs2,    2);
    TEST_EQUAL("imm==0",       d.imm,    0);
    TEST_EQUAL("valid==1",     d.valid,  1);
}

static void test_unknown(void) {
    printf("\n--- Unknown: opcode=0x7F ---\n");
    decoded_instr_t d;
    decode_instruction(0xFFFFFFFF, &d);
    TEST_EQUAL("valid==0", d.valid, 0);
}

int main(void) {
    printf("========================================\n");
    printf("  RISC-V Decoder Unit Tests\n");
    printf("========================================\n");
    test_sign_extend();
    test_r_type();
    test_i_type();
    test_s_type();
    test_unknown();
    printf("\n========================================\n");
    printf("  Results: %d / %d tests passed\n", tests_passed, tests_run);
    printf("========================================\n");
    return (tests_passed == tests_run) ? 0 : 1;
}
