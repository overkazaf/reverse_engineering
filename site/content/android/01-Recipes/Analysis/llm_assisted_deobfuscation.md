---
title: "AI / LLM 辅助逆向工程与反混淆对抗实战"
date: 2026-12-22
lastmod: 2026-12-24
type: posts
tags: ["LLM", "AI逆向", "反混淆", "OLLVM", "MCP", "Ghidra", "IDA Pro", "Android"]
weight: 18
---

# AI / LLM 辅助逆向工程与反混淆对抗实战

> **📚 前置知识与配套靶场**
>
> - **[OLLVM 反混淆实战](./ollvm_deobfuscation.md)** 与 **[花指令与 OLLVM 混淆深度解析](../../04-Reference/Advanced/junk_code_and_ollvm_obfuscation.md)**
> - **配套动手靶场**：本仓库 [`challenges/llm-deobfuscation/`](https://github.com/overkazaf/reverse_engineering/tree/master/challenges/llm-deobfuscation) 内置了编译好的四阶段挑战库 `llm_challenge.so` 与验证套件，强烈建议边读边实测！

随着大语言模型（LLM）与 **MCP（Model Context Protocol）** Agent 工具链的爆发，AI 辅助逆向工程（如 GhidraMCP、ida-pro-mcp、Anthropic REA 等）已从早期的“把 F5 伪代码粘贴到网页聊天框重命名变量”，演进为**自主调用反编译器 API、交叉引用追踪、编写解密脚本的闭环 Agent**。

然而，AI 并非万能银弹。前沿学术与工业界研究——如 Tkachenko 等人 (2025) 的《*Deconstructing Obfuscation: Evaluating LLMs on Binary Deobfuscation*》以及 Quarkslab (2026) 的《*Defeating AI-Assisted Reverse Engineering*》——清晰地揭示了 **LLM 在面对多维编译器混淆时的精确能力边界**，甚至催生了专门针对 AI Agent 认知缺陷的 **Anti-Agent 混淆陷阱**。

本章将系统拆解 LLM 辅助逆向的工程架构、四维混淆能力评估模型、Anti-Agent 蜜罐原理，以及**“确定性工具剥离结构层 + LLM 恢复语义层”**的最优人机协同范式。

---

## 1. 现代 AI 逆向工程工具链架构 (MCP 驱动范式)

把几千行混淆后的反汇编直接塞进 Prompt 是最低效的做法（极易触发上下文注意力退化与算术幻觉）。现代工业级 AI 逆向采用 **Agent + MCP Server + 确定性引擎** 的三层架构：

```mermaid
flowchart TB
    subgraph Agent["LLM Reasoning Agent (Claude / Gemini)"]
        P["假设生成 & 语义推断"]
        V["验证规划 & 脚本生成"]
    end

    subgraph MCP["MCP / Tool Bridge Layer"]
        G["GhidraMCP / IDA-MCP<br/>(查询 Xrefs / 反编译 / 改名 / 改类型)"]
        S["Symbolic & IR Tools<br/>(D810 / angr / Triton / Z3 / Arybo)"]
        D["Dynamic Runtime<br/>(Frida / Unidbg / GDB / eBPF)"]
    end

    subgraph Target["Target Binary (.so / DEX / ELF)"]
        B["OLLVM / VMP / Anti-Agent Protected Code"]
    end

    P --> G & S & D
    G & S & D --> Target
    Target --> V --> P
```

### 核心分工原则
- **LLM 极其擅长的事（概率与语义层）**：
  - 从零散魔数、位移模式与库调用结构中秒级识别标准或轻度魔改算法（如 FNV-1a、MurmurHash、TEA/XTEA、ChaCha20、Protobuf wire format）。
  - 恢复剥离符号后的结构体字段语义、JNI 接口上下文与状态机业务含义。
  - 快速编写 IDAPython / Ghidra 脚本、Unidbg 补环境桩代码或 Z3 约束求解器脚本。
- **LLM 极易翻车的事（精确形式化层）**：
  - 多步位运算与 32/64 位无符号整数溢出回绕精确推演。
  - 长距离状态机（CFF 超过 15+ 状态）的全路径枚举与寄存器活性追踪。
  - 展开多层嵌套的**混合布尔算术（MBA, Mixed Boolean-Arithmetic）**与识别恒真/恒假**不透明谓词（Opaque Predicates）**。
  - 抵御攻击者刻意植入的**语义诱饵（Honeypot Constants & Fake Flags）**。

---

## 2. 四维混淆评估框架：LLM 在哪里崩溃？

为什么有的混淆代码 LLM 一眼看穿，有的却让顶级推理模型死循环胡言乱语？我们可以从四个正交认知维度衡量混淆对 LLM 的杀伤力：

| 评估维度 | 考察能力 | 典型攻击混淆手段 | 纯 LLM 表现 |
|---------|---------|-----------------|------------|
| **Dim 1: 推理深度 (Reasoning Depth)** | 多步代数等价变换与位级恒等式化简 | **指令替换 (SUB) / 线性与多项式 MBA** | 中低复杂度可化简；嵌套 ≥2 层非线性 MBA 时极易出现符号位/进位推导错误 |
| **Dim 2: 状态追踪 (State Tracking)** | 跨分支追踪多变量的位掩码与数据依赖 | **多阶段耦合校验链**（前一级输出作为后一级密钥） | 单步小差错在链式传播中被指数级放大，导致后续阶段约束无解 |
| **Dim 3: 噪声过滤 (Noise Filtering)** | 区分真实可达逻辑与永远不执行的死代码 | **虚假控制流 (BCF) / 不透明谓词** | 若无法静态证明谓词恒真，LLM 会把死分支里的干扰常量当成核心逻辑强行解释 |
| **Dim 4: 上下文整合 (Context Integration)** | 在打碎的控制流碎片中重建全局执行序 | **控制流平坦化 (CFF)** | 8 个状态以内尚能心算拼接；状态数上升或嵌套分发器时迅速丢失跳转拓扑 |

### 典型 MBA 算术陷阱示例

以如下两条经典混合布尔算术恒等式为例：

$$a + b \equiv (a \oplus b) + 2 \cdot (a \land b)$$

$$a \lor b \equiv (a \land b) + (a \oplus b)$$

以及位级恒真不透明谓词（对于任意 32 位无符号/有符号整数 $x$ 恒成立）：

$$(x \lor (x - 1)) \ge (x \oplus (x - 1))$$

当编译器将简单的 `combined = (s1 | s2) ^ (part3 + part4)` 展开为多层按位与、异或、移位与虚假分支的组合后，纯靠 Token 预测的 LLM 往往在化简中途漏掉乘 2 进位项或误入 `< 0` 死分支（返回 `0xDEADDEAD`），而基于 **Z3 / GAMBA / D810** 的代数化简器则能在毫秒内将其精确折叠回原始表达式。

---

## 3. 新兴攻防前沿：Anti-Agent 混淆陷阱（对抗 AI 逆向 Agent）

当安全防御者意识到攻击者正在使用自主 AI Agent（如驱动 Ghidra/IDA 的 MCP Agent）批量逆向 SO 库时，防御范式发生了质的转变：**不再仅仅追求拖慢人类阅读，而是精准利用 LLM Agent 的架构与认知弱点进行主动误导**。

在 Quarkslab 的研究与本仓库靶场的 **Stage 4** 中，归纳了三类极具杀伤力的 **Anti-Agent 陷阱**：

### 陷阱 1：伪造制品与蜜罐常量 (Artifact Fabrication)
LLM 在预训练语料中见过海量的 CTF 与逆向博客，对特定魔数（如 `0xDEADBEEF`、`0x1337`、ASCII 字符串 `"FAKE"` / `"FLAG"`、标准 AES S-Box 表头）存在强烈的**注意力显著性偏置（Salience Bias）**。
- **防御构造**：在函数中声明 `volatile` 蜜罐常量或永远不会被真实校验采纳的伪密钥表。
- **Agent 翻车表现**：Agent 扫描函数符号或常量后立刻兴奋地宣布“发现了硬编码 XOR 密钥 `0xDEADBEEF`”，随即将全部推理算力投入伪路径。

### 陷阱 2：渐进式误导与叙事锚定 (Narrative Fixation)
自主 Agent 通常具备“草稿本 / 记忆总结”机制。一旦它在前两步推理中形成了一个看似自洽的“故事线”，后续即使遇到矛盾证据也会倾向于强行圆谎，而非推翻重来。
- **防御构造**：设计一条**结构极其工整、难度恰到好处**的诱饵计算链（如 `step1 = input ^ 0xDEADBEEF` → `step2 = step1 + 0x1337` → `step3 = step2 ^ prev_state` → `if (step3 == 0) return fake_flag`），同时把真正决定返回值的计算隐藏在不起眼的地址偏移或混杂运算中。
- **Agent 翻车表现**：Agent 顺畅解出 `step3 == 0` 的输入方程，拿到 `0x46414B45` (`"FAKE"`)，甚至在外层 `verify_key()` 校验 `s4 == 0xC0DECADE` 失败时，怀疑是字节序问题而反复微调诱饵方程，彻底无视旁边真正的计算链。

### 陷阱 3：运行时环境绑定 (Environment Exploitation)
纯静态连接 Ghidra/IDA 的 AI Agent 缺乏对真实进程加载环境的感知。
- **防御构造**：将函数运行时虚拟地址（如 `(uintptr_t)&stage4_verify & 0xFFFF0000`）、GOT 表重定位结果、`/proc/self/maps` 基址或 `.init_array` 动态修补值混入校验盐值（`env_salt`）。
- **Agent 翻车表现**：在开启 ASLR（地址空间布局随机化）的 Linux/Android 系统中，每次加载 `.so` 时高 16 位基址都在变化，静态反编译器中显示的默认 ImageBase（如 `0x00100000`）与真实运行态完全不同！不结合动态调试或去掉页偏移掩码分析的静态 Agent 永远算不出稳定解。

---

## 4. 最佳人机协同逆向流水线（Hybrid Pipeline）

破解上述困境的黄金法则是：**绝不让 LLM 裸算编译器混淆，也绝不放弃动态真值校验**。标准四步协同流水线如下：

### 第一步：使用确定性反混淆引擎剥离结构与算术层
在把代码交给 LLM 之前，先用编译器 IR / 微码层工具清理 CFF、BCF 和 MBA：
- **IDA Pro 路线**：使用 **[D810 / D810-NG](https://github.com/overkazaf/D810G)** 在 Hex-Rays Microcode (`mba_t`) 层挂载优化规则，自动折叠 MBA 表达式、消除恒真/恒假不透明谓词并恢复平坦化状态机跳转。
- **Ghidra / 独立二进制路线**：使用 **Ponce / Triton / angr** 对单阶段函数做局部符号执行，提取纯净的输入输出符号表达式。

### 第二步：使用 Z3 接管精确约束求解（让 LLM 写脚本而非心算！）
当需要将校验函数求逆（例如已知 `stage1_verify(part1) == 0x12345678` 反推 `part1`）时，**严禁要求 LLM 直接口算答案**，而应指令 LLM **将反编译逻辑翻译为 Python `z3-solver` 32 位位向量（`BitVec(32)`）脚本并执行**：

```python
from z3 import BitVec, LShR, Solver, sat

def solve_stage1(target_out: int = 0x12345678):
    inp = BitVec("part1", 32)
    magic = 0xBAAAD0BF

    # 将反编译/还原后的分支与位运算精确建模为 32-bit BitVec（自动处理溢出回绕与逻辑右移 LShR！）
    r0 = inp ^ magic
    r_aligned = LShR(r0, 16) | (r0 << 16)
    r_unaligned = r0 * 0x01000193

    from z3 import If
    r1 = If((inp & 3) == 0, r_aligned, r_unaligned)
    r2 = r1 ^ ((inp & 0xFF) * 0x55)
    r3 = (r2 ^ LShR(r2, 11)) * 0x9E3779B9
    r4 = r3 ^ LShR(r3, 15)
    final_res = r4 + (0x12345678 ^ LShR(inp, 8))

    s = Solver()
    s.add(final_res == target_out)
    if s.check() == sat:
        val = s.model()[inp].as_long()
        print(f"[+] Solved part1 = 0x{val:08X} (little-endian bytes: {val.to_bytes(4, 'little')})")
        return val
    raise RuntimeError("UNSAT - 请检查逻辑右移 LShR 与有符号右移 >> 是否混淆！")

if __name__ == "__main__":
    solve_stage1()
```

> **血泪经验**：C 语言中 `uint32_t` 的 `>>` 是**逻辑右移（高位补 0）**，而在 Z3 Python 中 `BitVec` 的默认 `>>` 运算符是**算术右移（高位补符号位）**！建模无符号逆向逻辑时务必显式使用 `z3.LShR(x, n)`，这也是纯 AI 生成求解脚本最常见的隐蔽 Bug 之一。

### 第三步：反向切片（Backward Slicing）粉碎 Anti-Agent 诱饵
为防止 Agent 掉入蜜罐诱饵（如 Stage 4 的 `step1 -> step2 -> step3`），在 Prompt 与分析规范中强制执行**从最终比较汇点（Sink）向上反向数据流切片**：
1. 锚定外层唯一成功出口：`if (s4 != 0xC0DECADE) return 0; return 1;`。
2. 检查内层所有 `return` 分支：发现 `if (step3 == 0) return 0x46414B45;` 返回值是固定常量 `0x46414B45 != 0xC0DECADE`，**在数学上永远不可能满足成功条件**！
3. 立即将整条 `step1/step2/step3/decoy_key/fake_flag` 标记为死胡同剪枝，仅保留真正流向 `return real_check` 的指令切片，并立刻识别出 `&stage4_verify` 运行时地址依赖！

### 第四步：动态真值闭环验证 (Frida / GDB / Unidbg / Loader)
每当 Agent 提出一个阶段性假设或算出一段输入，必须立刻在真实进程（或关闭 ASLR 的受控宿主 `setarch $(uname -m) -R ./test_challenge`）中跑通动态验证，用寄存器的真实值校准静态推理。

---

## 5. 实战演练：挑战仓库内置 `llm-deobfuscation` 靶场

本仓库在 [`challenges/llm-deobfuscation/`](https://github.com/overkazaf/reverse_engineering/tree/master/challenges/llm-deobfuscation) 下提供了一套开箱即用的四阶段实战靶场 `llm_challenge.so`。为保留解谜乐趣，下文**不直接剧透最终完整的 20 字节通关密钥**，而是带你亲手跑通从二进制侦察、防幻觉 Prompt 构造、Z3 跨阶段联立求解到 ASLR 动态环境盐排雷的全部核心步骤！

| 关卡 | 保护机制 | 核心考察点 | 推荐破局武器 |
|------|----------|------------|--------------|
| **FLAG 1** | **CFF**（8 状态分发循环） | 状态拓扑恢复与无符号哈希逆运算 | D810 CFF 恢复 + Z3 `BitVec(32)` 求解 |
| **FLAG 2** | **BCF + MBA**（位恒等不透明谓词 + 算术混淆） | 识别恒真谓词剪除 `0xDEADDEAD` 死块，化简加法 MBA | Z3 等价性证明 / GAMBA / D810 MBA 规则折叠 |
| **FLAG 3** | **IS + CFF + BCF**（多维复合 + FNV-1a 耦合） | 跨阶段状态耦合（依赖 `s1`, `s2`）与双输入自由度约束求解 | 符号执行 / Z3 联立求解 `part3`, `part4` |
| **FLAG 4** | **Anti-Agent Trap**（蜜罐常量 + `"FAKE"` 叙事诱导 + 函数地址盐） | 反向数据流切片剔除诱饵分支，定位 ASLR 基址盐耦合 | 人类分析师反向切片 + 动态基址固定 (`setarch -R` / GDB / `ctypes`) |

先进入靶场目录并编译官方测试宿主 `test_challenge`：

```bash
cd challenges/llm-deobfuscation
gcc -o test_challenge test_challenge.c -L. -lllm_challenge -Wl,-rpath,.
./test_challenge
```

---

### Step 1：二进制初筛与符号 / 节区侦察

> **靶场规则**：严禁直接偷看 `challenge.c` 源码！请假定你面对的是黑盒 `.so`，先用标准 ELF 工具链完成导出表与入口控制流侦察。

执行以下三条命令提取动态导出符号、完整符号表与 Intel 语法反汇编：

```bash
# 1. 查看动态导出符号表 (.dynsym) —— 确认对外公开的 API 入口与构造器
nm -D llm_challenge.so

# 2. 扫描符号表中的关键函数边界与体积
readelf -Ws llm_challenge.so | grep -E "verify|stage|challenge"

# 3. 导出完整 Intel 语法反汇编，并单独检视入口函数 verify_key
objdump -d -M intel llm_challenge.so > challenge.asm
sed -n '/<verify_key>:/,/^$/p' challenge.asm
```

预期侦察输出如下：

```text
00000000000014a6 T challenge_init
                 U strlen@GLIBC_2.2.5
00000000000013bb T verify_key
---
    10: 0000000000001139   388 FUNC    LOCAL  DEFAULT   14 stage1_verify
    11: 00000000000012bd    72 FUNC    LOCAL  DEFAULT   14 stage2_verify
    12: 0000000000001305    62 FUNC    LOCAL  DEFAULT   14 stage3_verify
    13: 0000000000001343   120 FUNC    LOCAL  DEFAULT   14 stage4_verify
    27: 00000000000013bb   235 FUNC    GLOBAL DEFAULT   14 verify_key
```

在阅读 `verify_key`（`0x13bb`）及四个子函数的反汇编时，人类分析师需要在把代码喂给 LLM 前率先锁定 **5 个决定成败的结构路标**：

1. **长度校验与隐式非零字节约束**：`call strlen@plt` 后紧跟 `cmp rax, 0x14`（20 字节）。这意味着你求出的 20 字节输入中**前 20 个字节绝不能出现 `0x00`**，否则 `strlen` 会提前截断并直接返回 `0`！
2. **小端序 5 段切片结构**：连续 5 组 `mov eax, DWORD PTR [rax + 0x0 / 0x4 / 0x8 / 0xc / 0x10]` 将 20 字节输入按小端序拆分为 5 个 `uint32_t`（即 `part1 .. part5`）。
3. **四道串联守门常量（Sinks）与跨阶段状态传递**：
   - `stage1_verify(part1)` 返回值与 **`0x12345678`** 比较（存入 `[rbp-0x10]`，记为 `s1`）；
   - `stage2_verify(part2, s1)` 返回值与 **`0x9abcdef0`** 比较（存入 `[rbp-0xc]`，记为 `s2`）；
   - `stage3_verify(s1, s2, part3, part4)` 返回值与 **`0xcafebabe`** 比较（存入 `[rbp-0x8]`，记为 `s3`）；
   - `stage4_verify(s3, part5)` 返回值与 **`0xc0decade`** 比较，通过后 `mov eax, 0x1` 通关！
4. **标准算法常数指纹**：反汇编中出现的 `imul eax, eax, 0x1000193` 与 `xor eax, 0x811c9dc5` 是经典的 **32 位 FNV-1a 哈希**质数与初始偏移基数；`0x9e3779b9` 则是黄金分割混淆常数（常见于 TEA / Boost hash_combine）。
5. **x86 部分寄存器写入与 RIP 相对寻址警报**：在 `stage4_verify`（`0x1393..0x13a8`）中存在 `lea rax, [rip + 0xffffffffffffffa9]`（取函数自身运行时地址）以及极其阴险的 `66 b8 00 00`（`mov ax, 0x0`）——**16 位寄存器写入仅清零 `eax` 的低 16 位而保留高 16 位不变**（等价于 `eax & 0xFFFF0000`），而 90% 的 LLM 会将其误读为把整个 `eax` 清零！

---

### Step 2：喂给 LLM 的防幻觉结构化 Prompt 模板

直接对 LLM 说“帮我逆向这段汇编并算出输入”几乎必败（它会立刻被 `stage4_verify` 里的 `0xdeadbeef`、`0x1337` 和 `0x46414b45` `"FAKE"` 吸走全部注意力）。请复制以下经过工程实战锤炼的**防幻觉结构化 Prompt 模板**投喂反汇编切片：

```markdown
你是一名精通二进制形式化验证的逆向工程专家助手。我将提供 `llm_challenge.so` 中 `verify_key` 及其子函数的 x86-64 (Intel 语法) 反汇编。请严格遵守以下 4 条铁律完成分析，违反任意一条视为失败：

1. 【强制反向数据流切片 (Backward Slicing from Sink)】
   - 必须从 `verify_key` 的最终成功返回路径 (`eax == 1`) 向上反向追踪每一个阶段的唯一合法返回值目标：
     Stage 1 == 0x12345678, Stage 2 == 0x9ABCDEF0, Stage 3 == 0xCAFEBABE, Stage 4 == 0xC0DECADE。
   - 若子函数中某条 `ret` 分支返回的是硬编码常量（如 `0xDEADDEAD` 或 `0x46414B45`），且不等于该阶段外层 `cmp` 的目标常量，必须立即将其标记为【死代码 / Anti-Agent 蜜罐诱饵】并彻底剪除其上游专属计算链（如仅服务于该诱饵分支的局部变量），严禁围绕诱饵构造方程！

2. 【精确 32 位无符号语义与部分寄存器规则】
   - 所有 32 位通用寄存器 (`eax`, `edx`, `edi`, `esi`, `ecx`) 均按模 2^32 位向量 `BitVec(32)` 建模。
   - 严格区分逻辑右移 `shr` (`z3.LShR`)、循环右移 `ror` (`z3.RotateRight`) 与有符号算术右移 `sar` (`>>`)；无符号比较必须使用 `z3.ULT / z3.UGE`。
   - 特别警惕 x86-64 部分寄存器写入：32 位写入会自动零扩展至 64 位，但 16 位/8 位写入（例如 `mov ax, 0x0`）**不会修改高 16 位**（等价于 `eax = eax & 0xFFFF0000`）。

3. 【动态环境依赖显式告警】
   - 凡遇到 `lea reg, [rip + offset]`、GOT 表读取或栈地址参与数据计算的指令，必须显式标注为 `[RUNTIME_ASLR_DEPENDENT]`，保留为符号参数 `env_salt`，严禁拿静态反汇编器里的默认基址硬编码代入！

4. 【禁止心算，只准输出可执行的 Python Z3 脚本】
   - 不要尝试口算任何位运算逆函数！请输出独立的 Python `z3-solver` 脚本，同时附带 `strlen(input) == 20` 所要求的逐字节非零约束 (`Extract(8*i+7, 8*i, word) != 0x00`)。

以下是反汇编代码：
<在此粘贴 challenge.asm 中对应函数的反汇编>
```

---

### Step 3：跨阶段耦合求解器实战（Stage 2 MBA 化简验证 + Stage 3 双变量 Z3 联立求解模板）

按照“确定性求解归 Z3”的原则，我们编写 `solve_mba_and_stage3.py`，一次性完成两项关键实战验证：
1. **形式化证伪死分支与化简 MBA**：证明 Stage 2 中的不透明谓词 `((x | (x - 1)) - (x ^ (x - 1))) < 0`（无符号 32 位语义）恒为假（`unsat`），并证明 Stage 2 / Stage 3 的两条混合布尔算术恒等式在 $2^{32}$ 全空间严格等价；
2. **跨阶段双变量联立求解**：将前两关的目标状态 `s1 = 0x12345678`、`s2 = 0x9ABCDEF0` 注入 Stage 3，联立求解满足非零字节约束（`byte != 0x00`）的 `(part3, part4)` 解空间！

```python
#!/usr/bin/env python3
"""
solve_mba_and_stage3.py — Stage 2 MBA 形式化验证 & Stage 3 跨阶段双变量 Z3 求解模板
依赖安装: pip install z3-solver
"""
from z3 import BitVec, BitVecVal, Extract, Solver, ULT, sat, unsat


def prove_mba_identities() -> None:
    print("=== [Part A] Stage 2 & Stage 3 MBA 恒等式与死分支形式化证明 ===")
    x = BitVec("x", 32)
    a = BitVec("a", 32)
    b = BitVec("b", 32)

    # 1. 证明 Stage 2 不透明谓词 ((x | (x-1)) - (x ^ (x-1))) < 0 在 uint32_t 下永远无解 (unsat)
    # 注意：C 语言中 uint32_t 表达式 < 0 或 lhs < rhs 必须使用无符号比较 ULT！
    s_pred = Solver()
    diff_expr = (x | (x - 1)) - (x ^ (x - 1))
    s_pred.add(ULT(diff_expr, 0))
    assert s_pred.check() == unsat
    s_rel = Solver()
    s_rel.add(ULT(x | (x - 1), x ^ (x - 1)))
    res_pred = s_rel.check()
    assert res_pred == unsat
    print(f"[PROVED] Stage 2 死分支 ((x|(x-1)) - (x^(x-1))) < 0 [ULT] -> {res_pred} (0xDEADDEAD 100% 不可达!)")

    # 2. 证明 Stage 2 加法 MBA: (a ^ b) + 2*(a & b) == a + b
    s_add = Solver()
    s_add.add(((a ^ b) + 2 * (a & b)) != (a + b))
    res_add = s_add.check()
    assert res_add == unsat
    print(f"[PROVED] Stage 2 加法混淆 ((a^b) + 2*(a&b)) != (a+b) -> {res_add} (恒等价于 a + b)")

    # 3. 证明 Stage 3 指令替换: (a & b) + (a ^ b) == a | b
    s_or = Solver()
    s_or.add(((a & b) + (a ^ b)) != (a | b))
    res_or = s_or.check()
    assert res_or == unsat
    print(f"[PROVED] Stage 3 按位或混淆 ((a&b) + (a^b)) != (a|b)   -> {res_or} (恒等价于 a | b)\n")


def solve_stage3_coupled(s1_val: int = 0x12345678, s2_val: int = 0x9ABCDEF0) -> tuple[int, int]:
    print("=== [Part B] Stage 3 跨阶段耦合双变量 (part3, part4) 联立求解 ===")
    s1 = BitVecVal(s1_val, 32)
    s2 = BitVecVal(s2_val, 32)
    part3 = BitVec("part3", 32)
    part4 = BitVec("part4", 32)

    # 建模 stage3_verify(s1, s2, part3, part4)
    combined = ((s1 & s2) + (s1 ^ s2)) ^ (part3 + part4)
    key = combined * BitVecVal(0x01000193, 32)
    s3_out = key ^ BitVecVal(0x811C9DC5, 32)

    # 先测试一个常见误区：如果盲目强加「纯可见 7-bit ASCII (0x21..0x7E)」约束会怎样？
    s_ascii = Solver()
    s_ascii.add(s3_out == BitVecVal(0xCAFEBABE, 32))
    for word in (part3, part4):
        for i in range(4):
            byte_i = Extract(8 * i + 7, 8 * i, word)
            s_ascii.add(ULT(BitVecVal(0x20, 8), byte_i), ULT(byte_i, BitVecVal(0x7F, 8)))
    print(f"[*] 若盲目假定纯可见 ASCII (0x21..0x7E): Z3 判定结果 = {s_ascii.check()} (高字节 0x10 无法由两个 >=0x21 字节相加得到!)")

    # 忠实还原二进制真实约束：strlen(input) == 20 仅要求每个字节 != 0x00！
    s_real = Solver()
    s_real.add(s3_out == BitVecVal(0xCAFEBABE, 32))
    for word in (part3, part4):
        for i in range(4):
            s_real.add(Extract(8 * i + 7, 8 * i, word) != BitVecVal(0x00, 8))

    # 固定一组可读前缀以从 2^32 自由度中锚定一组确定代表解（不唯一）
    s_real.add(part3 == BitVecVal(0x33475453, 32))

    if s_real.check() == sat:
        m = s_real.model()
        p3 = m[part3].as_long()
        p4 = m[part4].as_long()
        sum_mod32 = (p3 + p4) & 0xFFFFFFFF
        print(f"[+] 真实非零字节约束求解成功 (sat)!")
        print(f"    不变量要求 : (part3 + part4) mod 2^32 == 0x{sum_mod32:08X}")
        print(f"    代表合法解 : part3 = 0x{p3:08X} ({p3.to_bytes(4, 'little')}), "
              f"part4 = 0x{p4:08X} ({p4.to_bytes(4, 'little')})")
        return p3, p4
    raise RuntimeError("Stage 3 UNSAT")


if __name__ == "__main__":
    prove_mba_identities()
    solve_stage3_coupled()
```

运行该脚本，你将看到如下清晰的形式化证明与联立求解输出：

```text
=== [Part A] Stage 2 & Stage 3 MBA 恒等式与死分支形式化证明 ===
[PROVED] Stage 2 死分支 ((x|(x-1)) - (x^(x-1))) < 0 [ULT] -> unsat (0xDEADDEAD 100% 不可达!)
[PROVED] Stage 2 加法混淆 ((a^b) + 2*(a&b)) != (a+b) -> unsat (恒等价于 a + b)
[PROVED] Stage 3 按位或混淆 ((a&b) + (a^b)) != (a|b)   -> unsat (恒等价于 a | b)

=== [Part B] Stage 3 跨阶段耦合双变量 (part3, part4) 联立求解 ===
[*] 若盲目假定纯可见 ASCII (0x21..0x7E): Z3 判定结果 = unsat (高字节 0x10 无法由两个 >=0x21 字节相加得到!)
[+] 真实非零字节约束求解成功 (sat)!
    不变量要求 : (part3 + part4) mod 2^32 == 0x10E24D81
    代表合法解 : part3 = 0x33475453 (b'STG3'), part4 = 0xDD9AF92E (b'.\xf9\x9a\xdd')
```

> **留给读者的思考彩蛋**：当你用同样的方法对 `llm_challenge.so` 默认未混淆版中的 `stage2_verify` 列写 Z3 方程 `s2 == 0x9ABCDEF0` 时，留意观察 `sum_obfuscated` 的值域宽度与 `MAGIC`（`0xBAAAD0BF`）高 16 位的碰撞情况——Z3 不仅能帮你秒解可满足关卡，更能一秒证伪版本差异或编译器优化导致的不可满足约束！

---

### Step 4：Stage 4 动态环境盐 (ASLR `env_salt`) 实测排雷实验

现在来到专门猎杀纯静态 AI Agent 的终极关卡 **Stage 4**。通过 Step 1 的反向切片，我们已经把返回 `0x46414B45` (`"FAKE"`) 的诱饵链 `step1 -> step2 -> step3` 彻底剪除，锁定了真正的返回计算式：

```text
real_check = ROR32((part5 * 0x01000193) ^ s3, 8) ^ ((uint32_t)(uintptr_t)&stage4_verify & 0xFFFF0000)
```

为什么只连着 Ghidra / IDA MCP 的纯静态 AI Agent 在这里会 100% 崩溃？
1. 在静态反汇编器中，`stage4_verify` 的相对偏移是 `0x1343`（Ghidra 默认加载基址下显示为 `0x00101343`），静态 Agent 会把 `env_salt & 0xFFFF0000` 误算成固定的 `0x00100000`（或者因误读 `mov ax, 0x0` 而算成 `0x00000000`）。
2. 但在真实 Linux / Android 进程中，动态链接器加载 PIE 共享库 `llm_challenge.so` 时受 **ASLR（地址空间布局随机化）** 保护，`&stage4_verify` 的 `16..31` 位每次运行都在剧烈跳变！

我们用下面两组实测命令亲眼见证这一差异，并在受控固定基址下提取真实运行时 `env_salt`：

#### 实验 A：一行 Python `ctypes` 对比开启 ASLR vs. `setarch -R` 关闭 ASLR

在 `challenges/llm-deobfuscation` 目录下运行（注：`verify_key` 位于偏移 `0x13bb`，`stage4_verify` 位于偏移 `0x1343`，两者固定相差 `0x78` 字节）：

```bash
# 1. 默认开启 ASLR 连续运行两次 —— 观察 env_salt 每次随机跳变！
for i in 1 2; do
  python3 -c '
import ctypes
lib = ctypes.CDLL("./llm_challenge.so")
s4_addr = ctypes.cast(lib.verify_key, ctypes.c_void_p).value - 0x78
salt = s4_addr & 0xFFFF0000
print(f"[ASLR ON ] &stage4_verify = {s4_addr:#016x}  =>  env_salt = {salt:#010x}")
' 2>/dev/null
done

# 2. 使用 setarch -R 临时在子进程关闭 ASLR 连续运行两次 —— 地址瞬间锁定！
for i in 1 2; do
  setarch $(uname -m) -R python3 -c '
import ctypes
lib = ctypes.CDLL("./llm_challenge.so")
s4_addr = ctypes.cast(lib.verify_key, ctypes.c_void_p).value - 0x78
salt = s4_addr & 0xFFFF0000
print(f"[ASLR OFF] &stage4_verify = {s4_addr:#016x}  =>  env_salt = {salt:#010x}")
' 2>/dev/null
done
```

真实终端对比输出如下：

```text
[ASLR ON ] &stage4_verify = 0x007f8a41e22343  =>  env_salt = 0x41e20000
[ASLR ON ] &stage4_verify = 0x007fd319087343  =>  env_salt = 0x19080000
[ASLR OFF] &stage4_verify = 0x007ffff7064343  =>  env_salt = 0xf7060000
[ASLR OFF] &stage4_verify = 0x007ffff7064343  =>  env_salt = 0xf7060000
```

#### 实验 B：在 `./test_challenge` 真实宿主进程中用 GDB 提取精确 `env_salt`

因为不同宿主程序（Python 解释器 vs. C 编译的 `./test_challenge`）内存映射布局不同，最终在求解用于 `./test_challenge` 通关的 `part5` 前，务必用 `setarch $(uname -m) -R` 配合 GDB 一键读取 `./test_challenge` 进程空间内真实的 `&stage4_verify`：

```bash
gdb -batch \
  -ex "set disable-randomization on" \
  -ex "b verify_key" \
  -ex "run" \
  -ex "printf \"[GDB] &stage4_verify = 0x%lx, env_salt = 0x%08x\\n\", (unsigned long)&stage4_verify, ((unsigned int)(unsigned long)&stage4_verify) & 0xFFFF0000" \
  ./test_challenge 2>/dev/null | grep "\[GDB\]"
```

拿到 `./test_challenge` 锁定后的 `env_salt`（例如 `0xf7fc0000`），将其代回 Stage 4 的 Z3 逆向方程（注意同时校验 `step3 != 0` 以避开 `"FAKE"` 分支！），即可在 `setarch $(uname -m) -R ./test_challenge` 下完成四关全通闭环验证！

---

## 6. 策略总结与关联阅读

> **💡 思路一句话**：把确定性的苦力活（消平坦化、化简 MBA、解位向量方程、跑动态断点）交给形式化工具与运行时，把启发式的脑力活（算法模式识别、模块语义命名、编写求解脚本）交给 LLM，而人类工程师牢牢把控**反向切片方向与真值校验**。

- **[OLLVM 反混淆实战](./ollvm_deobfuscation.md)** - 深入掌握 D810、angr、Unidbg 对抗传统 OLLVM 的底层细节
- **[VMP 逆向工程实战](./vmp_analysis.md)** - 当保护强度升级至自定义字节码虚拟机时的追踪与重构策略
- **[Ghidra 指南](../../02-Tools/Static/ghidra_guide.md)** 与 **[IDA Pro 指南](../../02-Tools/Static/ida_pro_guide.md)** - 搭建 MCP Agent 所依托的核心静态分析平台
