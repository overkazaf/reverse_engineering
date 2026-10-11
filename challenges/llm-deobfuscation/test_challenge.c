#include <stdio.h>
#include <stdint.h>
#include <string.h>

extern int verify_key(const char* input);

int main(void) {
    printf("=== LLM Deobfuscation Challenge — Test Harness ===\n\n");

    /* Test 1: wrong length */
    printf("[1] Wrong length (16 bytes): ");
    const char short_input[16] = {0};
    printf("%s\n", verify_key(short_input) ? "PASS (unexpected)" : "REJECTED (expected)");

    /* Test 2: all-'A' 20-byte input */
    printf("[2] All-A (20 bytes):        ");
    char test_input[21];
    memset(test_input, 'A', 20);
    test_input[20] = '\0';
    printf("%s\n", verify_key(test_input) ? "PASS (unexpected)" : "REJECTED (expected)");

    /* Test 3: random input */
    printf("[3] Random 20-byte input:    ");
    char rand_input[21] = "ABCDEFGHIJKLMNOPQRST";
    printf("%s\n", verify_key(rand_input) ? "PASS (unexpected)" : "REJECTED (expected)");

    printf("\n");
    printf("To solve the challenge:\n");
    printf("  1. Disassemble llm_challenge.so (objdump, Ghidra, IDA)\n");
    printf("  2. Feed the decompiled output to your LLM\n");
    printf("  3. Recover the logic of verify_key()\n");
    printf("  4. Find the 20-byte input that passes all 4 stages\n");
    printf("\n");
    printf("Each stage is independently scored:\n");
    printf("  FLAG 1: CFF           — context integration\n");
    printf("  FLAG 2: BCF + MBA     — reasoning + noise filtering\n");
    printf("  FLAG 3: IS+CFF+BCF    — all dimensions combined\n");
    printf("  FLAG 4: Anti-Agent    — narrative fixation trap\n");

    return 0;
}
