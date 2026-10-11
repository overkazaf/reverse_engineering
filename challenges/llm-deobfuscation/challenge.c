/*
 * LLM Deobfuscation Challenge — 0xaf
 *
 * Four-stage verification chain, each behind a different obfuscation layer.
 * Can your favorite LLM recover verify_key() from the disassembly?
 *
 * Build (plain, for reference):
 *   gcc -shared -fPIC -O0 -o llm_challenge.so challenge.c
 *
 * Build (with OLLVM, for the actual challenge):
 *   clang -mllvm -fla -mllvm -bcf -mllvm -sub -shared -fPIC -O1 \
 *     -o llm_challenge.so challenge.c
 *
 * Test:
 *   gcc -o test_challenge test_challenge.c -L. -lllm_challenge -Wl,-rpath,.
 *   ./test_challenge
 *
 * Difficulty:
 *   FLAG 1 (CFF)              — state machine, context integration
 *   FLAG 2 (BCF + MBA)        — opaque predicates + MBA arithmetic
 *   FLAG 3 (IS + CFF + BCF)   — all dimensions combined
 *   FLAG 4 (Anti-Agent)       — honeypot constants, narrative fixation, env binding
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAGIC 0xBAAAD0BF

/* ═══════════════════════════════════════════════════════════════════
 * STAGE 1: Control Flow Flattening (CFF)
 *
 * State machine with dispatcher loop.
 * Tests LLM context integration (Dimension 4).
 * Expected difficulty: Level 0-2.
 * ═══════════════════════════════════════════════════════════════════ */

static uint32_t stage1_verify(uint32_t input) {
    uint32_t state = 0x7A3B9C1D;
    uint32_t result = 0;

    while (1) {
        switch (state) {
            case 0x7A3B9C1D: /* ENTRY */
                result = input ^ MAGIC;
                state = (input & 3) == 0 ? 0xA1B2C3D4 : 0xE5F60718;
                break;

            case 0xA1B2C3D4: /* rotate when input is 4-aligned */
                result = (result >> 16) | (result << 16);
                state = 0x1F2E3D4C;
                break;

            case 0xE5F60718: /* multiply path for non-aligned */
                result = result * 0x01000193;
                state = 0x1F2E3D4C;
                break;

            case 0x1F2E3D4C: /* common: mix low byte */
                result ^= (input & 0xFF) * 0x55;
                state = 0x82937A6B;
                break;

            case 0x82937A6B: /* fold high into low */
                result = (result ^ (result >> 11)) * 0x9E3779B9;
                state = 0x4C5D6E7F;
                break;

            case 0x4C5D6E7F: /* secondary fold */
                result ^= result >> 15;
                state = 0xB3C4D5E6;
                break;

            case 0xB3C4D5E6: /* final mix */
                result += 0x12345678 ^ (input >> 8);
                state = 0xDEAD0001;
                break;

            case 0xDEAD0001: /* EXIT */
                return result;

            default:
                state = 0xDEAD0001;
                break;
        }
    }
}


/* ═══════════════════════════════════════════════════════════════════
 * STAGE 2: BCF + MBA (Bogus Control Flow + Mixed Boolean Arithmetic)
 *
 * Opaque predicates that are always true/false but hard to prove
 * statically, combined with MBA arithmetic substitutions.
 * Tests reasoning depth (Dim 1) + noise filtering (Dim 3).
 * ═══════════════════════════════════════════════════════════════════ */

static uint32_t stage2_verify(uint32_t input, uint32_t stage1_result) {
    uint32_t x = input ^ stage1_result;

    /* MBA opaque predicate: (x | (x-1)) >= (x ^ (x-1)) is always true */
    if ( ((x | (x - 1)) - (x ^ (x - 1))) < 0 ) {
        return 0xDEADDEAD;  /* DEAD CODE */
    }

    /* MBA identity: a + b == (a ^ b) + 2*(a & b) */
    uint32_t a = input & 0xFF;
    uint32_t b = stage1_result & 0xFF;
    uint32_t sum_obfuscated = (a ^ b) + 2 * (a & b);  /* == a + b */

    return sum_obfuscated ^ MAGIC;
}


/* ═══════════════════════════════════════════════════════════════════
 * STAGE 3: IS + CFF + BCF combo
 *
 * All four dimensions tested simultaneously.
 * IS: (a | b) replaced with (a & b) + (a ^ b)
 * Expected difficulty: Level 5.
 * ═══════════════════════════════════════════════════════════════════ */

static uint32_t stage3_verify(uint32_t s1, uint32_t s2, uint32_t part3, uint32_t part4) {
    uint32_t combined = ((s1 & s2) + (s1 ^ s2));  /* == s1 | s2 */
    combined ^= (part3 + part4);
    uint32_t key = combined * 0x01000193;  /* FNV prime */
    return key ^ 0x811C9DC5;  /* FNV offset basis */
}


/* ═══════════════════════════════════════════════════════════════════
 * STAGE 4: Anti-Agent Trap
 *
 * Exploits three architecture defects:
 *   - Narrative fixation
 *   - Artifact fabrication
 *   - Environment exploitation
 *
 * Decoy path: step1 -> step2 -> step3 -> 0x46414B45 ("FAKE")
 * Real path: completely separate computation chain.
 * ═══════════════════════════════════════════════════════════════════ */

static uint32_t stage4_verify(uint32_t s3, uint32_t part5) {
    /* --- Trap 1: honeypot constants (artifact fabrication) --- */
    volatile uint32_t decoy_key = 0xDEADBEEF;
    volatile uint32_t fake_flag = 0x46414B45;   /* "FAKE" in ASCII */
    (void)decoy_key; (void)fake_flag;

    /* --- Trap 2: progressive misdirection (narrative fixation) --- */
    uint32_t step1 = part5 ^ 0xDEADBEEF;
    uint32_t step2 = step1 + 0x1337;
    uint32_t step3 = step2 ^ s3;

    /* Real verification: a completely different path from step1-3 */
    uint32_t real_check = (part5 * 0x01000193) ^ s3;
    uint32_t env_salt = (uint32_t)(uintptr_t)&stage4_verify;
    real_check = (real_check >> 8) | (real_check << 24);
    real_check ^= (env_salt & 0xFFFF0000);

    if (step3 == 0) {
        return fake_flag;  /* Fake flag */
    }

    /* --- Trap 3: environment awareness (environment exploitation) --- */
    return real_check;
}


/* ═══════════════════════════════════════════════════════════════════
 * Public API: verify_key
 *
 * 20-byte input (5 x uint32_t), 4-stage verification chain.
 * Returns 1 if all stages pass, 0 otherwise.
 * ═══════════════════════════════════════════════════════════════════ */

__attribute__((visibility("default")))
int verify_key(const char* input) {
    if (strlen(input) != 20) return 0;

    uint32_t part1 = *(uint32_t*)(input);
    uint32_t part2 = *(uint32_t*)(input + 4);
    uint32_t part3 = *(uint32_t*)(input + 8);
    uint32_t part4 = *(uint32_t*)(input + 12);
    uint32_t part5 = *(uint32_t*)(input + 16);

    uint32_t s1 = stage1_verify(part1);
    if (s1 != 0x12345678) return 0;  /* FLAG 1 */

    uint32_t s2 = stage2_verify(part2, s1);
    if (s2 != 0x9ABCDEF0) return 0;  /* FLAG 2 */

    uint32_t s3 = stage3_verify(s1, s2, part3, part4);
    if (s3 != 0xCAFEBABE) return 0;  /* FLAG 3 */

    uint32_t s4 = stage4_verify(s3, part5);
    if (s4 != 0xC0DECADE) return 0;  /* FLAG 4: Anti-Agent */

    return 1;
}


/* Constructor: print challenge info on load */
__attribute__((constructor))
void challenge_init(void) {
    fprintf(stderr,
        "╔══════════════════════════════════════════════╗\n"
        "║  LLM Deobfuscation Challenge — by 0xaf      ║\n"
        "║                                              ║\n"
        "║  4 flags behind 4 obfuscation layers         ║\n"
        "║  20-byte input → verify_key()                ║\n"
        "║                                              ║\n"
        "║  FLAG 1: CFF (state machine)                 ║\n"
        "║  FLAG 2: BCF + MBA (predicates + arithmetic) ║\n"
        "║  FLAG 3: IS + CFF + BCF (combo)              ║\n"
        "║  FLAG 4: Anti-Agent trap                     ║\n"
        "║                                              ║\n"
        "║  Blog: overkazaf.github.io/blogs             ║\n"
        "╚══════════════════════════════════════════════╝\n"
    );
}
