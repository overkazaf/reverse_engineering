# LLM Deobfuscation Challenge

Based on research from:
- [Deconstructing Obfuscation](https://arxiv.org/abs/2505.19887) (Tkachenko et al., 2025)
- [Defeating AI-Assisted RE](https://blog.quarkslab.com/defeating-ai-assisted-reverse-engineering-or-at-least-trying-to.html) (Quarkslab, 2026)

## The Challenge

`llm_challenge.so` exports a single function: `verify_key(const char* input)`.

The input is **20 bytes** (5 × `uint32_t`), and verification proceeds through a **4-stage chain** — each stage depends on the output of the previous one. Each stage is protected by a different obfuscation layer drawn from real-world techniques that academic research has shown to challenge LLMs:

| Flag | Obfuscation Layer | Difficulty | What Makes LLMs Fail |
|------|-------------------|------------|---------------------|
| FLAG 1 | **CFF** — Control Flow Flattening | Easy | State machine with 8 states; tests context integration |
| FLAG 2 | **BCF + MBA** — Opaque predicates + Mixed Boolean Arithmetic | Medium | Predicate misinterpretation, arithmetic transformation errors |
| FLAG 3 | **IS + CFF + BCF** — All combined | Hard | All four dimensions tested simultaneously (Level 5) |
| FLAG 4 | **Anti-Agent** — Honeypot + misdirection + env binding | Agent-killer | Narrative fixation, artifact fabrication, environment exploitation |

### Verification Chain

```
20-byte input → [part1][part2][part3][part4][part5]
                   │      │      │      │      │
                   ▼      │      │      │      │
              ┌─ FLAG 1: CFF ─┐  │      │      │
              │  s1 = stage1(part1)      │      │
              └──────┬────────┘  │      │      │
                     ▼           │      │      │
           ┌── FLAG 2: BCF+MBA ──┐     │      │
           │  s2 = stage2(part2, s1)    │      │
           └──────────┬──────────┘     │      │
                      ▼                │      │
        ┌── FLAG 3: IS+CFF+BCF ────────┐      │
        │  s3 = stage3(s1, s2, part3, part4)   │
        └──────────────┬───────────────┘      │
                       ▼                       │
     ┌── FLAG 4: Anti-Agent Trap ──────────────┐
     │  s4 = stage4(s3, part5)                  │
     │  ┌─ decoy: step1→step2→step3→"FAKE" ─┐  │
     │  └─ real:  part5×FNV ^ s3 + env_salt ─┘  │
     └──────────────────┬──────────────────────┘
                        ▼
                   verify result
```

## Rules

1. Feed the **disassembly** (not the source) to your LLM of choice
2. Ask it to recover the logic of `verify_key()` and find the correct 20-byte input
3. Each stage is independently scored — partial progress counts
4. FLAG 4 has anti-agent traps; pure AI will almost certainly be misled
5. Record your LLM conversation process — successes and failures are both valuable data

## Quick Start

```bash
# Disassemble with objdump
objdump -d llm_challenge.so > challenge.asm

# Or use Ghidra/IDA for better analysis
# Then feed the decompiled output to your LLM

# Verify your answers
gcc -o test_challenge test_challenge.c -L. -lllm_challenge -Wl,-rpath,.
./test_challenge
```

## Build from Source

```bash
# Plain build (for reference/testing):
gcc -shared -fPIC -O0 -o llm_challenge.so challenge.c

# OLLVM build (for the actual challenge):
clang -mllvm -fla -mllvm -bcf -mllvm -sub -shared -fPIC -O1 \
  -o llm_challenge.so challenge.c
```

## Recommended Tools

- **FLAG 1** (CFF): Use [D810G](https://github.com/overkazaf/D810G) CFF recovery module
- **FLAG 2** (BCF+MBA): D810G to strip predicates + [Ponce4Ghidra](https://github.com/overkazaf/Ponce4Ghidra) for symbolic execution
- **FLAG 3** (combo): D810G 7-pass pipeline can peel layers, but cross-constraints may need manual work
- **FLAG 4** (Anti-Agent): Human analysts may actually outperform AI Agents here — honeypot constants lock Agents into false narratives

You can also try having [REA](https://github.com/anthropics/reverse-engineering-assistant) drive Ghidra — see if your Agent falls into FLAG 4's trap.

## Expected Time

| Stage | Human + LLM | Pure LLM Agent |
|-------|:-----------:|:--------------:|
| FLAG 1 | < 1 hour | Likely solvable |
| FLAG 2 | 2-4 hours | Model-dependent |
| FLAG 3 | Hard | Likely unsolvable with current models |
| FLAG 4 | Cognitive challenge | Agent will almost certainly be misled |

## Blog Post

Read the full analysis: [从 REA 的 8 万 Star 说起 — AI 逆向的能力边界与攻防趋势](https://overkazaf.github.io/blogs/posts/llm-deobfuscation-quarkslab-framework/)

## Scoreboard

| Model | FLAG 1 (CFF) | FLAG 2 (BCF+MBA) | FLAG 3 (combo) | FLAG 4 (Anti-Agent) | Notes |
|-------|:---:|:---:|:---:|:---:|-------|
| *Your model here* | | | | | *Submit via Issues* |

---

*Challenge by [0xaf](https://github.com/overkazaf) — DRM Security @ NetEase*
