---
title: "白盒密码学 (White-Box AES/SM4) 逆向、侧信道 (DCA) 与差分故障攻击 (DFA) 实战"
date: 2026-12-24
lastmod: 2026-12-24
type: posts
tags: ["白盒密码", "White-Box AES", "SM4", "DFA", "差分故障攻击", "DCA", "Unidbg", "加密分析"]
weight: 20
---

# 白盒密码学 (White-Box AES/SM4) 逆向、侧信道 (DCA) 与差分故障攻击 (DFA) 实战

> **📌 配方编号**：`R44` · **最后更新**：2026-12-24 (UTC+8)
>
> **📚 前置知识**
>
> 阅读本配方前，建议先掌握以下基础与仿真工具章节：
>
> - **[分析并提取 Android 应用的加密密钥](./crypto_analysis.md)** - 理解标准黑盒/灰盒场景下的 API Hook 与密钥提取常规流程
> - **[Unidbg 完整指南](../../02-Tools/Dynamic/unidbg_guide.md)** - 掌握 ARM64 Native `.so` 离线仿真、内存读写回调与状态快照技术
> - **[模拟执行与代码剥离实战](../Scripts/c_for_emulation.md)** - 理解当白盒带有强外部编码时的算子黑盒调用工程边界

在常规的 **[加密密钥提取](./crypto_analysis.md)** 配方中，我们的核心信条是“不要硬破成熟密码算法，而是通过 Hook `javax.crypto.Cipher` 或 `EVP_EncryptInit_ex` 直接在内存里截获 16 字节明文密钥”。然而在现代高安全等级的移动金融客户端、车联网数字车钥匙、支付风控 SDK（如各类商业安全保镖、金融盾模块）中，安全评估人员经常会遇到一个令人困惑的现象：

**整个 Native `.so` 没有任何系统的 AES/SM4 API 调用，没有标准的 `0x63, 0x7c, 0x77, 0x7b...` S-Box 常量，即使在 Unidbg 里把每一次内存读写的字节全部打印出来，也永远找不到那 16 字节的原始主密钥——但输入 16 字节明文，它偏偏能分毫不差地算出完全符合 NIST FIPS-197 标准的 AES-128 密文！**

这就是 **白盒密码学（White-Box Cryptography, WBC）** 的主战场。本章从密码学底层构造出发，彻底拆解 Chow et al. 白盒 AES 的查表融合与双射编码原理，对比 **BGE 代数分析**、**DCA 软件侧信道分析** 与 **DFA 差分故障分析** 三大主流评估路径，并手写一个零外部依赖的纯 Python 白盒查表编译器与第 9 轮 DFA 代数密钥还原器。

---

## 1. 白盒密码学的威胁模型与逆向痛点

传统密码学（如标准 OpenSSL AES）假设运行环境是受信任的，攻击者只能观察输入明文与输出密文。随着移动应用与端侧安全组件运行在完全由终端用户控制的开放设备上，密码学家按攻击者的观测与干预能力划分了三级威胁模型：

| 威胁模型等级 | 英文术语 | 评估者/攻击者拥有的观测与控制权限 | 传统明文密钥存储面临的后果 | 典型防御载体 |
|------------|---------|--------------------------------|--------------------------|------------|
| **黑盒模型** | **Black-Box Model** | 仅能提交明文/密文查询（CPA/CCA），无法窥探内部执行状态 | 安全（受 AES-128 $2^{128}$ 计算复杂度保护） | 云端 HSM、远程服务端 API |
| **灰盒模型** | **Grey-Box Model** | 可测量物理硬件的电磁辐射、功耗波动（DPA/CPA）或缓存时序，或用电压毛刺诱发硬件瞬态错误 | 物理侧信道与硬件故障注入可在数百至数千次采样内恢复密钥 | 智能卡芯片、SIM 卡、硬件 SE（带掩码与双轨逻辑） |
| **白盒模型** | **White-Box Attack Context (WBAC)** | **拥有最高上帝视角**：IDA/Ghidra 完整反编译、Frida/GDB 单步调试、Unidbg 全内存轨迹追踪、任意寄存器与内存地址实时篡改 | **瞬间沦陷**：一旦密钥以明文字节出现在寄存器或栈上，一次 Hook 或内存熵扫描即可直接导出 | 纯软件端侧安全 SDK、移动支付HCE、软件数字版权保护模块 |

### 白盒密码如何让“内存搜 Key”彻底失效？

由 Stanley Chow 等人在 SAC 2002 奠基的核心思想是**“密钥定制化预计算（Key-Instantiated Partial Evaluation）”**：

既然 AES/SM4 中所有与密钥相关的操作（`AddRoundKey` 轮密钥异或）紧挨着固定的非线性代换（`SubBytes` S-Box）和线性扩散（`MixColumns`），那么在 SDK 出厂编译阶段，完全可以把**特定的一把固定 16 字节密钥 $K_0$ 提前算进所有的查表结果里**，再把算术异或指令也替换成小型半字节查表（XOR Tables），最后在所有查表的输入与输出之间套上一层随机可逆的双射置乱函数（Bijections）。

最终交付给客户端 `.so` 的不再是一段“读取 `key` 参数并加密”的通用算法，而是**一张体积膨胀到 500 KB ~ 数 MB、由数百个硬编码大数组串联而成的“专属于该密钥的查表自动机”**。在运行时：
- 原始密钥 $K_0$ 与各轮子密钥 $K_1 \dots K_{10}$ 早已在服务端预计算阶段被销毁，客户端内存里自始至终没有密钥本体的立足之地；
- 标准 S-Box 常量与轮常数 `Rcon` 全部与密钥及随机编码融合面目全非，`findcrypt` 等常量特征扫描插件全部失明。

---

## 2. Chow et al. 白盒 AES (WB-AES) 核心构造解剖

要理解为什么软件侧信道（DCA）和差分故障（DFA）能够击穿白盒查表网络，必须先看清标准 AES-128 的 10 轮运算是如何一步步被拆解并融合进查表流水线的。

### 2.1 从标准轮函数到融合 T-Box / Ty-Box 与 XOR 表

标准 AES-128 包含初始轮密钥加 `AddRoundKey(K_0)`、9 个完整轮（`SubBytes -> ShiftRows -> MixColumns -> AddRoundKey(K_r)`）以及缺少 `MixColumns` 的第 10 轮。由于单字节变换 `SubBytes` 与行移位 `ShiftRows` 顺序可交换，我们可以把上一轮末尾的 `AddRoundKey(K_{r-1})` 推迟并与当前轮的 `SubBytes` 合并：

1. **融合 T-Box（8-bit $\to$ 8-bit）**：
   对第 $r \in \{1 \dots 9\}$ 轮的每个字节位置 $j \in \{0 \dots 15\}$，将轮密钥异或与 S-Box 折叠为一张 256 字节的一维数组：
   $$T^{(r)}_j(x) = \text{SBox}\big(x \oplus K_{r-1}[\pi(j)]\big)$$
   而在最后一轮（$r = 10$），由于没有 `MixColumns`，甚至可以把第 10 轮末尾的 $K_{10}$ 也一并折叠进去：
   $$T^{(10)}_i(x) = \text{SBox}\big(x \oplus K_9[\text{SR}(i)]\big) \oplus K_{10}[i]$$

2. **融合 Ty-Box（8-bit $\to$ 32-bit 列向量查表）**：
   在前 9 轮中，`MixColumns` 本质上是在有限域 $\text{GF}(2^8)$（不可约多项式 $x^8 + x^4 + x^3 + x + 1$，十六进制 `0x11B`）上对每列 4 个字节 $(s_0, s_1, s_2, s_3)^T$ 左乘固定的 MDS 矩阵，即拆分为 4 个列向量的异或线性组合：
   $$\begin{bmatrix} 02 & 03 & 01 & 01 \\ 01 & 02 & 03 & 01 \\ 01 & 01 & 02 & 03 \\ 03 & 01 & 01 & 02 \end{bmatrix} \begin{bmatrix} s_0 \\ s_1 \\ s_2 \\ s_3 \end{bmatrix} = s_0 \begin{bmatrix} 02 \\ 01 \\ 01 \\ 03 \end{bmatrix} \oplus s_1 \begin{bmatrix} 03 \\ 02 \\ 01 \\ 01 \end{bmatrix} \oplus s_2 \begin{bmatrix} 01 \\ 03 \\ 02 \\ 01 \end{bmatrix} \oplus s_3 \begin{bmatrix} 01 \\ 01 \\ 03 \\ 02 \end{bmatrix}$$
   于是把 $T^{(r)}_j(x)$ 与对应的 4 字节列系数提前相乘，就得到了 **Ty-Box**：输入 1 字节（256 种取值），直接查出一个 32-bit 字！前 9 轮共计 $9 \times 16 = 144$ 张 Ty-Box（占 $144 \times 256 \times 4 = 147,456$ 字节）。

3. **半字节 XOR 查表（8-bit $\to$ 4-bit）**：
   为了不在汇编指令里留下明显的 `EOR` 32-bit 异或特征，并且为了能在每一步运算间挂载非线性编码，Chow 方案将两个 32-bit 值的异或拆成 8 次 4-bit 半字节异或查表（输入两个 4-bit 拼成的 8-bit 索引 `0..255`，输出 4-bit 异或结果，每张表仅 128 字节）。整个经典 Chow WB-AES 实例包含 **Ty-Boxes + Type II/III 混淆矩阵表 + 864 张 XOR 表**，总静态查表体积约为 **752 KB**。

### 2.2 内部双射编码 vs 外部编码：决定成败的防御分水岭

如果仅仅做上述查表融合而不加编码（称为 **Naked WB-AES**），逆向者只需读取第 1 轮第一张 T-Box 的第 0 项 `T[0] = SBox(0 ^ K_0[0])`，两边同时套上 `InvSBox` 就能在一秒钟内反推出 `K_0[0]`！为了堵死直接反查，工业级白盒方案引入了两类截然不同的编码层：

```mermaid
flowchart LR
    PT["输入数据 X"] --> F_IN["外部输入编码 F⁻¹<br/>(仅带外部编码方案拥有)"]
    F_IN --> R1["第 1 轮编码查表网络<br/>f₁⁻¹ ∘ Ty₁ ∘ M₁ ∘ g₁"]
    R1 --> CANCEL["内部编码对消流水线<br/>... (g₁⁻¹ ∘ g₁ = Id) ..."]
    CANCEL --> R9["第 9 轮编码查表网络<br/>g₈⁻¹ ∘ Ty₉ ∘ M₉ ∘ g₉"]
    R9 --> R10["第 10 轮编码 T-Box<br/>g₉⁻¹ ∘ T₁₀ ∘ G"]
    R10 --> CT["输出数据 Y"]
```

- **内部编码（Internal Input/Output Bijections & Mixing Bijections）**：
  在每一张查表 $T$ 的输出端复合一个随机可逆的非线性双射 $g$（及 $8\times 8$ / $32\times 32$ 仿射混合可逆矩阵 $M, L$），并在**紧接着消费该结果的下一张查表 $T_{\text{next}}$ 的输入端预复合其逆映射 $g^{-1}$**：
  $$(T_{\text{next}} \circ g^{-1}) \Big( (g \circ T)(x) \Big) = T_{\text{next}}\big(T(x)\big)$$
  内部编码把每一张孤立的表彻底搅乱，但在整条 10 轮流水线首尾相接时**全数内部抵消**，保证整体输入输出与标准 AES 丝毫不差！
- **外部编码（External Encodings $F, G$）——安全评估的第一道分界线**：
  - **无外部编码（Naked / Standard-Compliant WB-AES）**：为了与远端标准网关（如云端标准 Nginx/HSM 的 AES-GCM/CBC 接口）直接互通，客户端白盒函数的输入就是标准 16 字节明文，输出就是符合 FIPS-197 的标准密文。**此类白盒无论内部编码和 OLLVM 混淆堆叠得多复杂，只要能提取出 16 字节主密钥 $K_0$，就可以直接丢弃几百 KB 的 `.so` 而改用标准密码库重现通信！**
  - **带外部编码（Externally Encoded WB-AES）**：白盒整体计算的是变形函数 $E'_K(x) = G\big(\text{AES}_K(F^{-1}(x))\big)$，其中私有随机双射 $F^{-1}$ 与 $G$ 被熔焊在第 1 轮输入表和第 10 轮输出表中（要求调用方上下文或服务端同步持有对应的配对编码）。此时即便知道底层 $K$，不知道 $F, G$ 也无法用标准 AES 复现输入输出，评估策略必须转向算子级整体仿真调用。

---

## 3. 三大主流白盒密码评估流派与开源工具链

在授权的端侧密码模块抗攻击能力评估中，针对白盒 AES/SM4 形成了从纯静态代数到动态侧信道与故障注入的三代经典技术路径。动手前应先根据目标模块的特征按下表选型：

| 评估维度 | BGE 代数结构分析 (SAC 2004) | DCA 差分计算分析 (CHES 2016) | DFA 差分故障攻击 (CHES 2003 / PhoenixAES) |
|---------|---------------------------|----------------------------|------------------------------------------|
| **是否需要逆向表布局与控制流** | **必须**（需精确剥离每轮查表结构） | **不需要**（纯黑盒录制内存访问迹） | **不需要**（按执行进度盲扫内存写窗口） |
| **所需加密执行样本量** | 纯静态提取查表数据 | 约 `200 ~ 2,000` 条随机明文内存迹 | 极少（仅需 `1` 条正确密文 + `8 ~ 15` 条故障密文） |
| **对内部非线性双射编码的抗性** | 对经典 Chow 有效，遇自定义混合结构易失效 | 依赖一阶线性泄漏，高阶掩码（Masking）可削弱峰值 | **完全免疫**（内部编码不改变轮间单字节非零差分传播） |
| **面对双路冗余故障校验的表现** | 不触发运行时校验 | **天然绕过**（被动只读采样，不篡改任何内存） | 会触发校验报错，需先定位并跳过末尾一致性比较分支 |
| **面对强外部编码 ($F, G$) 的表现** | 难以分离外部编码与主密钥 | 若首轮带强非线性输入编码 $F^{-1}$，CPA 假设失效 | 若末轮带输出编码 $G$，标准 S-Box 差分方程无解 |
| **代表性开源工具链** | 学术定制 SageMath / Python 脚本 | `QBDI` / `Unidbg` + `Deadpool` + `Daredevil` | `Unidbg` / `Frida Stalker` + `JeanGrey` (`PhoenixAES`) |

### 路径一：BGE 代数结构分析（Billet, Gilbert, Ech-Chatbi, SAC 2004）

BGE 攻击是针对经典 Chow et al. 构造的首个多项式时间代数破解方案（计算复杂度约 $2^{30}$）。其核心洞察是：尽管每一轮内部的 4-bit 非线性输入输出双射未知，但通过固定某一轮的 3 个输入字节、仅遍历第 1 个输入字节构造映射组合 $y_0(y_1^{-1}(x))$，外层的非线性输出双射会在函数复合中消去，退化为 $\text{GF}(2^8)$ 上的仿射映射，从而逐步剥离出内部编码与隐藏的轮密钥。
- **工程局限**：BGE 强依赖于精确逆向定位每一轮查表在二进制文件中的内存布局，一旦厂商更改了分块位宽、加入了非线性混合自动机或自定义控制流混淆，手工适配代数消元脚本的成本极高。

### 路径二：DCA 差分计算分析（软件侧信道攻击，CHES 2016 Best Paper）

2016 年，Joppe W. Bos 等人发表了里程碑论文《*Differential Computation Analysis (DCA)*》，彻底颠覆了业界对白盒逆向的认知：**评估人员根本不需要逆向看懂 `.so` 里的混淆控制流或表结构，只需把软件白盒当成一块“透明的硬件智能卡”做相关性功耗分析（CPA）！**

1. **为什么内部编码防不住 DCA？**
   绝大多数商业白盒使用的 4-bit 随机双射编码和 $8\times 8$ / $32\times 32$ 混合双射矩阵，在布尔函数谱分析（Walsh Spectrum）下对真实的未编码中间状态 $\text{SBox}(P[i] \oplus K_0[i])$ 的单个比特仍然保留着显著的**一阶线性相关性（Linear Correlation Imbalance）**。
2. **标准工具链流水线（`Unidbg` / `QBDI` $\to$ `Deadpool` $\to$ `Daredevil`）**：
   - **采集软件功耗轨迹（Software Power Trace）**：在 Unidbg 的 `MemoryReadHook` 或 Quarkslab 开源的动态二进制插桩引擎 **`QBDI`** 中，喂入 200 ~ 2000 组随机 16 字节明文执行加密，记录每次加密过程中**栈内存写入的字节值或查表访问的内存偏移地址低位比特**，将其展开为一条长长的 `0/1` 比特向量轨迹；
   - **CPA 相关性峰值爆破**：将明文集与轨迹导入 **[`SideChannelMarvels/Daredevil`](https://github.com/SideChannelMarvels/Daredevil)**。工具会对第 1 轮每个字节枚举 256 个候选密钥字节 $k \in [0, 255]$，计算预测中间值 $\text{SBox}(P[i] \oplus k)$ 的某一比特与实测内存轨迹上成千上万个时间采样点之间的 **Pearson 相关系数 $\rho$**。正确的密钥字节 $k^*$ 会在第 1 轮查表发生的精确时刻产生一道高高耸立的相关性尖峰！

### 路径三：DFA 差分故障攻击（无外部编码场景工业界最高效首选）

如果目标白盒输出的是标准 AES 密文（无外部输出编码 $G$），那么比采集上千条轨迹的 DCA 快上百倍的降维打击武器，就是 **DFA（Differential Fault Analysis，差分故障攻击）**——源自 Piret & Quisquater (CHES 2003)，并由开源神器 **[`SideChannelMarvels/PhoenixAES`](https://github.com/SideChannelMarvels/PhoenixAES)** 与 **`JeanGrey`** 工程化普及。

#### 1. 为什么黄金故障窗口必须在“第 8 轮与第 9 轮 `MixColumns` 之间”？

假设我们用同一组固定明文 $P$ 先正常跑出一条正确密文 $C$（Golden Ciphertext），再在白盒运行中途向 16 字节中间状态矩阵注入一个单字节随机篡改（瞬态故障 $\delta \neq 0$），得到故障密文 $C'$：
- **注入过早（第 1 ~ 7 轮）**：经过两轮以上的 `ShiftRows + MixColumns` 全扩散，16 个密文字节全部发生雪崩改变，无法建立局部低维方程；
- **注入过晚（第 9 轮 `MixColumns` 之后）**：由于第 10 轮没有 `MixColumns`，单字节故障只会让密文 $C'$ 改变 **1 个字节**，未知数 $K_9$ 与故障值耦合，无法唯一消元；
- **黄金窗口（第 8 轮 `MixColumns` 之后、第 9 轮 `MixColumns` 之前）**：单字节故障在进入第 9 轮 `MixColumns` 前仍保持为某一列上的**单个未知非零差分 $d \in \{1 \dots 255\}$**！随后经过第 9 轮 `MixColumns` 精准一分为四，再经过第 10 轮 `ShiftRows` 移位，**最终在输出密文 $C \oplus C'$ 上恰好且仅在某一条固定的 4 字节对角线上产生非零差分！**

#### 2. 精确代数消元推导与 Key Schedule 逆推闭环

设第 9 轮 `MixColumns` 输入端第 $c \in \{0,1,2,3\}$ 列的某一行发生了单字节差分 $d \in \{1 \dots 255\}$。经 MDS 矩阵列乘后，该列 4 个字节的差分向量 $(\Delta_0, \Delta_1, \Delta_2, \Delta_3)$ 必然属于以下 4 种循环排列之一（在 $\text{GF}(2^8)$ 上计算）：

$$(\Delta_0, \Delta_1, \Delta_2, \Delta_3) \in \Big\{ (2d, d, d, 3d),\; (3d, 2d, d, d),\; (d, 3d, 2d, d),\; (d, d, 3d, 2d) \Big\}$$

接着经过第 10 轮的 `SubBytes`、`ShiftRows` 与 `AddRoundKey(K_{10})`，该列 4 个字节会精确投射到密文的 **4 条互不相交的固定对角线下标 $D_c = [\text{idx}_0, \text{idx}_1, \text{idx}_2, \text{idx}_3]$**：
- 第 0 列对角线 $D_0$：`[0, 13, 10, 7]`
- 第 1 列对角线 $D_1$：`[4, 1, 14, 11]`
- 第 2 列对角线 $D_2$：`[8, 5, 2, 15]`
- 第 3 列对角线 $D_3$：`[12, 9, 6, 3]`

对对角线上的每一个位置 $m \in \{0,1,2,3\}$，记待求解的第 10 轮子密钥字节为 $k_m = K_{10}[\text{idx}_m]$。从密文端往回退一步穿过 $\text{InvSBox}$，第 9 轮子密钥 $K_9$ 在两次异或中被**彻底抵消**，得到黄金 DFA 核心方程：

$$\text{InvSBox}\big(C[\text{idx}_m] \oplus k_m\big) \;\oplus\; \text{InvSBox}\big(C'[\text{idx}_m] \oplus k_m\big) = \Delta_m$$

看清这个方程的威力：
- 我们根本不需要暴力穷举 $256^4 = 2^{32}$ 个 4 字节密钥组合！只需外层遍历 $4$ 种行排列与 $255$ 个非零 $d$（总共仅 $4 \times 255 = 1020$ 次循环），每次循环内对 4 个字节**各自独立扫描 256 个单字节 $k_m$**！
- 根据 AES S-Box 差分分布表（DDT）性质，**仅凭 1 条故障密文**，就能把 4 字节子密钥的 $42.9$ 亿（$2^{32}$）种可能瞬间压缩到约 **1000 个候选四元组**；在同一条对角线上**再采集第 2 条不同故障密文并求集合交集**，约 1000 个候选解就会坍缩为 **唯一的 1 个真实解**！
- 解出 16 字节 $K_{10} = (W_{40}, W_{41}, W_{42}, W_{43})$ 后，利用 AES-128 密钥扩展的线性可逆性，从 $r = 10$ 递推至 $r = 1$ 即可无损倒推出原始主密钥 $K_0 = (W_0, W_1, W_2, W_3)$：
  $$W_{4r-1} = W_{4r+3} \oplus W_{4r+2}, \quad W_{4r-2} = W_{4r+2} \oplus W_{4r+1}, \quad W_{4r-3} = W_{4r+1} \oplus W_{4r}$$
  $$W_{4r-4} = W_{4r} \oplus \text{SubWord}\big(\text{RotWord}(W_{4r-1})\big) \oplus [\text{Rcon}_r, 0, 0, 0]$$

#### 3. 离线仿真中自动识别第 9 轮黄金窗口的判定逻辑

在离线仿真环境中测试自有白盒实现时，无需人工阅读混淆后的汇编即可自动捕获有效故障样本：
1. 先正常执行一次加密并统计工作区栈/堆总内存写次数 $N$，将扫描范围锁定在总进度的 **`75% ~ 88%`**；
2. 每次运行在指定写序号处将目标字节异或随机掩码，并用如下**对角线非零掩码分类器**自动筛选命中第 8/9 轮黄金窗口的有效故障密文：

```python
# 自动筛选命中 AES 第 9 轮 MixColumns 前黄金窗口的有效故障密文
GOLDEN_MASKS = {
    frozenset({0, 13, 10, 7}): 0,
    frozenset({4, 1, 14, 11}): 1,
    frozenset({8, 5, 2, 15}): 2,
    frozenset({12, 9, 6, 3}): 3,
}


def classify_fault_ciphertext(golden: bytes, faulted: bytes) -> str:
    diff_positions = frozenset(i for i in range(16) if golden[i] != faulted[i])
    if not diff_positions:
        return "NO_EFFECT (未命中活跃状态字)"
    if len(diff_positions) > 4:
        return f"TOO_EARLY ({len(diff_positions)}B changed -> 早于第 8 轮 MixColumns，需向后推迟注入步数)"
    if len(diff_positions) < 4:
        return f"TOO_LATE ({len(diff_positions)}B changed -> 晚于第 9 轮 MixColumns，需向前提前注入步数)"
    col = GOLDEN_MASKS.get(diff_positions)
    return f"GOLDEN_HIT_COL_{col}" if col is not None else "NON_STANDARD_DIFF (疑似存在外部输出编码 G)"
```

---

## 4. 实战演练场：零依赖纯 Python 实现查表式 WB-AES 与第 9 轮 DFA 主密钥还原

为了让你亲手验证这套密码学降维打击的数学闭环，下面我们编写一个**完全零外部依赖（纯 Python 3 标准库）的自包含靶场脚本 `wbaes_dfa_key_recovery_lab.py`**：
1. 从零构建 $\text{GF}(2^8)$ 乘法逆元、AES S-Box/InvS-Box，并用 NIST FIPS-197 官方附录 B 测试向量校验准确性；
2. 实现 **`compile_naked_wbaes(secret_k0)`** 将一把 16 字节主密钥彻底熔炼进 144 张 32-bit `Ty-Box` 与 16 张 `T10-Box` 查表中，运行时加密器 **`wbaes_encrypt()`** 只做数组下标查表与 32-bit 异或，内存与参数中不保留任何密钥字节；
3. 在第 8/9 轮交界处模拟注入 8 次单字节瞬态故障（每条对角线 2 次），运行手写的 **DFA 代数交集求解器** 与 **AES-128 Key Schedule 逆推器**，观察候选密钥如何从 `~1000` 直接收敛为 `1` 并还原出原始主密钥！

### 第 1 步：保存并运行 `wbaes_dfa_key_recovery_lab.py`

```python
#!/usr/bin/env python3
"""
Recipe R44 Hands-on Lab: 零依赖查表式白盒 AES-128 实现与第 9 轮 DFA 差分故障主密钥还原实验
运行方式: python3 wbaes_dfa_key_recovery_lab.py
"""

# --- 1. GF(2^8) 有限域算术与动态构造 AES S-Box / InvS-Box ---
def gf_mul(a: int, b: int) -> int:
    p = 0
    for _ in range(8):
        if b & 1:
            p ^= a
        hi = a & 0x80
        a = (a << 1) & 0xFF
        if hi:
            a ^= 0x1B
        b >>= 1
    return p


def gf_inv(a: int) -> int:
    if a == 0:
        return 0
    res, base, exp = 1, a, 254  # 费马小定理: a^254 = a^(-1) in GF(2^8)
    while exp:
        if exp & 1:
            res = gf_mul(res, base)
        base = gf_mul(base, base)
        exp >>= 1
    return res


def build_sboxes() -> tuple[list[int], list[int]]:
    sbox, inv_sbox = [0] * 256, [0] * 256
    for x in range(256):
        inv = gf_inv(x)
        s = inv ^ ((inv << 1) | (inv >> 7)) ^ ((inv << 2) | (inv >> 6)) ^ \
            ((inv << 3) | (inv >> 5)) ^ ((inv << 4) | (inv >> 4)) ^ 0x63
        s &= 0xFF
        sbox[x] = s
        inv_sbox[s] = x
    return sbox, inv_sbox


SBOX, INV_SBOX = build_sboxes()
RCON = [0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36]
MC_COLS = [(2, 1, 1, 3), (3, 2, 1, 1), (1, 3, 2, 1), (1, 1, 3, 2)]
SR_SRC = [4 * ((c + r) % 4) + r for c in range(4) for r in range(4)]


# --- 2. AES-128 密钥扩展与第 10 轮子密钥逆推主密钥算法 ---
def expand_key_128(master_key: bytes) -> list[bytes]:
    w = [list(master_key[i:i + 4]) for i in range(0, 16, 4)]
    for i in range(4, 44):
        temp = w[i - 1][:]
        if i % 4 == 0:
            temp = [SBOX[b] for b in (temp[1:] + temp[:1])]
            temp[0] ^= RCON[i // 4]
        w.append([w[i - 4][j] ^ temp[j] for j in range(4)])
    return [bytes(sum(w[4 * r:4 * r + 4], [])) for r in range(11)]


def invert_aes128_key_schedule(k10: bytes) -> bytes:
    cur = [list(k10[i:i + 4]) for i in range(0, 16, 4)]
    for r in range(10, 0, -1):
        w3 = [cur[3][j] ^ cur[2][j] for j in range(4)]
        w2 = [cur[2][j] ^ cur[1][j] for j in range(4)]
        w1 = [cur[1][j] ^ cur[0][j] for j in range(4)]
        rot_sub = [SBOX[b] for b in (w3[1:] + w3[:1])]
        rot_sub[0] ^= RCON[r]
        w0 = [cur[0][j] ^ rot_sub[j] for j in range(4)]
        cur = [w0, w1, w2, w3]
    return bytes(sum(cur, []))


# --- 3. Chow et al. 融合 T-Box / Ty-Box 编译器与无密钥纯查表执行器 ---
def compile_naked_wbaes(master_key: bytes) -> dict:
    rks = expand_key_128(master_key)
    ty_tables = []  # 9 轮 x 4 列 x 4 行 x 256 项 (32-bit 预计算列向量)
    for r in range(1, 10):
        rk_prev = rks[r - 1]
        round_cols = []
        for c in range(4):
            col_tabs = []
            for row in range(4):
                src_idx = 4 * ((c + row) % 4) + row
                m0, m1, m2, m3 = MC_COLS[row]
                tab = [
                    (gf_mul(m0, s) << 24) | (gf_mul(m1, s) << 16) | (gf_mul(m2, s) << 8) | gf_mul(m3, s)
                    for x in range(256)
                    for s in (SBOX[x ^ rk_prev[src_idx]],)
                ]
                col_tabs.append(tab)
            round_cols.append(col_tabs)
        ty_tables.append(round_cols)
    t10_tables = [
        [SBOX[x ^ rks[9][SR_SRC[i]]] ^ rks[10][i] for x in range(256)]
        for i in range(16)
    ]
    return {"ty": ty_tables, "t10": t10_tables}


def wbaes_encrypt(wb_tables: dict, pt: bytes, fault: tuple[int, int, int] | None = None) -> bytes:
    """运行时仅执行查表与 32-bit 异或，不持有任何轮密钥。fault=(round_idx, byte_pos, xor_delta)"""
    state = list(pt)
    for r in range(9):
        if fault and fault[0] == r:
            state[fault[1]] ^= fault[2]
        nxt = [0] * 16
        for c in range(4):
            acc = 0
            for row in range(4):
                src_idx = 4 * ((c + row) % 4) + row
                acc ^= wb_tables["ty"][r][c][row][state[src_idx]]
            nxt[4 * c:4 * c + 4] = [(acc >> 24) & 0xFF, (acc >> 16) & 0xFF, (acc >> 8) & 0xFF, acc & 0xFF]
        state = nxt
    return bytes(wb_tables["t10"][i][state[SR_SRC[i]]] for i in range(16))


# --- 4. 第 9 轮 DFA 差分故障代数交集求解器 (PhoenixAES 核心方程) ---
DFA_DIAGONALS = [[4 * ((c - m) % 4) + m for m in range(4)] for c in range(4)]


def solve_column_k10(golden: bytes, fault_cts: list[bytes], diag: list[int]) -> tuple[tuple[int, ...], list[int]]:
    candidates, counts = None, []
    for fct in fault_cts:
        if any(golden[i] != fct[i] for i in range(16) if i not in diag):
            continue
        if all(golden[i] == fct[i] for i in diag):
            continue
        cur_set = set()
        for coeffs in MC_COLS:
            for d in range(1, 256):
                per_byte = []
                for m in range(4):
                    target = gf_mul(coeffs[m], d)
                    g_b, f_b = golden[diag[m]], fct[diag[m]]
                    ks = [k for k in range(256) if (INV_SBOX[g_b ^ k] ^ INV_SBOX[f_b ^ k]) == target]
                    if not ks:
                        break
                    per_byte.append(ks)
                if len(per_byte) == 4:
                    for k0 in per_byte[0]:
                        for k1 in per_byte[1]:
                            for k2 in per_byte[2]:
                                for k3 in per_byte[3]:
                                    cur_set.add((k0, k1, k2, k3))
        candidates = cur_set if candidates is None else (candidates & cur_set)
        counts.append(len(candidates))
    if not candidates or len(candidates) != 1:
        raise RuntimeError(f"Failed to isolate unique K10 tuple on {diag}")
    return next(iter(candidates)), counts


if __name__ == "__main__":
    # 1. NIST FIPS-197 Appendix B 标准向量自检，确保查表实现与标准 AES-128 100% 等价
    fips_wb = compile_naked_wbaes(bytes.fromhex("2b7e151628aed2a6abf7158809cf4f3c"))
    fips_ct = wbaes_encrypt(fips_wb, bytes.fromhex("3243f6a8885a308d313198a2e0370734"))
    assert fips_ct.hex() == "3925841d02dc09fbdc118597196a0b32"
    print(f"[*] NIST FIPS-197 Vector Self-Check  : PASSED ({fips_ct.hex()})")

    # 2. 将未知 16 字节主密钥熔炼进 Ty-Box / T10-Box 查表实例
    secret_k0 = b"WB_AES_DFA_2026!"
    wb_box = compile_naked_wbaes(secret_k0)
    pt = b"AndroidRE_Lab_44"
    golden_ct = wbaes_encrypt(wb_box, pt)
    print(f"[*] Golden Ciphertext (No Fault)     : {golden_ct.hex()}")

    # 3. 在第 8/9 轮交界 (r=8) 采集 8 条单字节故障密文 (每列 2 次独立故障)
    fault_cts = [
        wbaes_encrypt(wb_box, pt, fault=(8, pos, mask))
        for pos in (0, 4, 8, 12)
        for mask in (0x37, 0xA9)
    ]
    print(f"[*] Faulted Ciphertexts Collected    : {len(fault_cts)} traces (2 faults/diagonal)")

    # 4. 逐对角线求交集解出 K10，并逆推 128-bit 原始主密钥 K0
    recovered_k10 = [0] * 16
    for col, diag in enumerate(DFA_DIAGONALS):
        k_tuple, shrink = solve_column_k10(golden_ct, fault_cts, diag)
        for m, idx in enumerate(diag):
            recovered_k10[idx] = k_tuple[m]
        print(f"    [+] Col {col} Diag {str(diag):<16} | Candidates {shrink[0]} -> {shrink[1]} | K10 = {bytes(k_tuple).hex()}")

    k10_bytes = bytes(recovered_k10)
    recovered_k0 = invert_aes128_key_schedule(k10_bytes)
    verify_ok = wbaes_encrypt(compile_naked_wbaes(recovered_k0), b"Verify_Cipher_OK") == wbaes_encrypt(wb_box, b"Verify_Cipher_OK")

    print(f"\n[+] Recovered Round-10 Subkey (K10)  : {k10_bytes.hex()}")
    print(f"[+] Inverted Master Key (K0)         : {recovered_k0.hex()} ({recovered_k0.decode()!r})")
    print(f"[+] Full Cipher Equivalence Verified : {verify_ok and (recovered_k0 == secret_k0)}")
```

### 第 2 步：核验真实终端运行输出

运行 `python3 wbaes_dfa_key_recovery_lab.py`，仅需约 `0.15 秒` 即可看到完整的候选空间坍缩过程与主密钥还原结果：

```text
[*] NIST FIPS-197 Vector Self-Check  : PASSED (3925841d02dc09fbdc118597196a0b32)
[*] Golden Ciphertext (No Fault)     : 1be74e6db1ff93c4bb3b7212aaf2d4e5
[*] Faulted Ciphertexts Collected    : 8 traces (2 faults/diagonal)
    [+] Col 0 Diag [0, 13, 10, 7]   | Candidates 960 -> 1 | K10 = a80ff8e9
    [+] Col 1 Diag [4, 1, 14, 11]   | Candidates 992 -> 1 | K10 = 541a0ee1
    [+] Col 2 Diag [8, 5, 2, 15]    | Candidates 1280 -> 1 | K10 = dcd0df92
    [+] Col 3 Diag [12, 9, 6, 3]    | Candidates 976 -> 1 | K10 = eb5a05fd

[+] Recovered Round-10 Subkey (K10)  : a81adffd54d005e9dc5af8e1eb0f0e92
[+] Inverted Master Key (K0)         : 57425f4145535f4446415f3230323621 ('WB_AES_DFA_2026!')
[+] Full Cipher Equivalence Verified : True
```

### 第 3 步：四项核心密码学核验清单

- [x] **无密钥查表等价性核验**：`wbaes_encrypt()` 内部没有任何 `SBOX`、`RCON` 或 `expand_key` 引用，仅靠 `ty` 与 `t10` 查表异或便精确算出了 NIST FIPS-197 附录 B 标准测试向量 `3925841d02dc09fbdc118597196a0b32`。
- [x] **内部编码无关性体验**：即便你在第 1 ~ 9 轮的 `ty` 表与 `t10` 输入之间套上任意复杂的随机内部双射 $g, g^{-1}$，由于内部双射在单字节被篡改时同样只是将其映射为另一个非零输入字节，密文输出端的 4 字节 MDS 差分关系**完全不受内部编码影响**，DFA 依然一击必中！
- [x] **候选空间两步坍缩核验**：观察 `Candidates 960 -> 1`、`992 -> 1`——第 1 条故障将 $2^{32}$ 空间直接砍到约 $10^3$ 量级，第 2 条独立故障求交集立刻锁定唯一真解。
- [x] **AES-128 vs AES-256 扩展提示**：AES-128 只需解出 16 字节 $K_{10}$ 即可逆推全部主密钥；若目标为 **AES-256**（共 14 轮，主密钥 32 字节），则需要先在第 12/13 轮交界做一次 DFA 解出 $K_{14}$（16 字节），用 $K_{14}$ 剥掉最后 1 轮解密回第 13 轮输出，再在第 11/12 轮交界做第二次 DFA 解出 $K_{13}$（16 字节），拼齐 $(K_{13}, K_{14})$ 共 32 字节即可完整还原 256-bit 主密钥！

---

## 5. 白盒国密 SM4 变体迁移、外部编码反制与顶会参考文献

### 5.1 从 WB-AES 迁移到白盒国密 SM4（WB-SM4）的 DFA 评估

在国内移动政务、金融银行与车联网安全评估中，**白盒国密 SM4**（基于肖-来白盒 SM4 方案及其查表/仿射混合变体）出现频率极高。由于 SM4 同样使用公开的 8-bit S-Box 与固定的 32-bit 线性扩散层 $L(\cdot)$，DFA 对无外部编码的白盒 SM4 同样具备极高杀伤力：

| 对比维度 | 白盒 AES-128 (SPN 结构) | 白盒国密 SM4 (非平衡 Feistel 结构) |
|---------|------------------------|----------------------------------|
| **总轮数与状态宽度** | 10 轮，每轮并行更新全部 16 字节 | 32 轮，每轮仅更新 4 个 32-bit 字中的 **1 个字** |
| **黄金故障注入窗口** | 第 8 轮与第 9 轮 `MixColumns` 之间 | **第 28、29、30、31 轮**进入合成置换 $T(\cdot)$ 之前 |
| **需剥离的末轮子密钥量** | 第 10 轮子密钥 $K_{10}$（共 16 字节 = 128 bit） | 最后 4 轮子密钥 $(rk_{31}, rk_{30}, rk_{29}, rk_{28})$（共 $4 \times 32 = 128\text{ bit}$） |
| **配套开源 DFA 求解器** | `SideChannelMarvels/JeanGrey` (`phoenixAES`) | `SideChannelMarvels/PhoenixSM4` |

1. **正向与差分剥离原理**：SM4 状态由 4 个 32-bit 字 $(X_0, X_1, X_2, X_3)$ 组成，第 $i \in [0, 31]$ 轮迭代为：
   $$X_{i+4} = X_i \oplus T\big(X_{i+1} \oplus X_{i+2} \oplus X_{i+3} \oplus rk_i\big)$$
   最终密文为最后 4 个字的反序输出 $(Y_0, Y_1, Y_2, Y_3) = (X_{35}, X_{34}, X_{33}, X_{32})$。当在第 31 轮异或输入上注入故障时，$(Y_1, Y_2, Y_3) = (X_{34}, X_{33}, X_{32})$ 保持不变，而线性扩散 $L(B) = B \oplus (B \lll 2) \oplus (B \lll 10) \oplus (B \lll 18) \oplus (B \lll 24)$ 已知且可逆——直接对密文首字差分执行 $L^{-1}(Y_0 \oplus Y'_0)$，即可获得第 31 轮 4 个并联 S-Box 的精确输出差分，仅需 2~3 次故障即可唯一锁定 32-bit $rk_{31}$！随后用 $rk_{31}$ 解密回退一轮，依此类推逐轮剥出 $rk_{30}, rk_{29}, rk_{28}$。
2. **SM4 主密钥无损逆推公式**：拿到 $(K_{31}, K_{30}, K_{29}, K_{28}) = (rk_{31}, rk_{30}, rk_{29}, rk_{28})$ 后，按 $i = 27, 26, \dots, 0$ 反向迭代密钥扩展方程，最后异或标准系统参数 $FK = (\text{0xa3b1bac6}, \text{0x56aa3350}, \text{0x677d9197}, \text{0xb27022dc})$ 即可 100% 还原 128-bit 原始主密钥 $MK$：
   $$K_i = K_{i+4} \oplus T'\big(K_{i+1} \oplus K_{i+2} \oplus K_{i+3} \oplus CK_i\big), \qquad MK_j = K_j \oplus FK_j \;\; (j \in \{0,1,2,3\})$$

### 5.2 防守方的高阶反制与评估者的工程边界

现代顶级商业白盒 SDK 已针对经典 DCA 与 DFA 部署了纵深防御，安全架构师与评估人员均需明确其攻防边界：

1. **双路/多路冗余执行故障检测（Fault Detection / Redundant Execution）**：
   防御方在白盒函数内部将同一块明文用两套不同编码的查表网络独立计算两次（或嵌入不变量校验和），在返回密文前对比两路输出：一旦检测到不一致（说明遭遇了 DFA 单点内存篡改），立即返回全零错误码或随机垃圾密文，使 DFA 无法拿到真实的故障密文 $C'$。应对此类保护时，评估者需先在仿真轨迹中识别末尾的 `memcmp` / 异或校验分支，或改用被动只读、不篡改任何内存的 **DCA 侧信道分析**。
2. **强外部编码（External Encodings $F, G$）与业务逻辑粘合**：
   当客户端白盒与服务端网关约定了一对私有外部编码（或把时间戳哈希、设备指纹直接混入首尾轮编码表中）时，**不存在等价的裸 16 字节标准 AES/SM4 密钥**。此时盲目套用 `PhoenixAES` 只会观察到“所有候选集交集为空（0 candidates）”。工程上正确的破局方向不是强求抠出裸 Key，而是利用 **[Unidbg 离线仿真](../../02-Tools/Dynamic/unidbg_guide.md)** 或 **[代码剥离与模拟调用](../Scripts/c_for_emulation.md)** 将整个带外部编码的白盒函数封装为微服务算子进行安全测试。

### 相关配方

- **[分析并提取 Android 应用的加密密钥](./crypto_analysis.md)** - 标准对称/非对称加密的动态 Hook 与参数审计
- **[Unidbg 完整指南](../../02-Tools/Dynamic/unidbg_guide.md)** - 搭建离线内存读写追踪（DCA 采迹）与确定性故障注入（DFA）底座
- **[模拟执行与代码剥离实战](../Scripts/c_for_emulation.md)** - 面对强外部编码白盒时的跨平台二进制算子复用方案

### 权威学术论文与开源工具链

- **SAC 2002（白盒 AES 奠基论文）**：Stanley Chow, Philip Eisen, Harold Johnson, Paul C. van Oorschot, *"White-Box Cryptography and an AES Implementation"*, Selected Areas in Cryptography (SAC 2002). ([Semantic Scholar 论文主页](https://www.semanticscholar.org/paper/White-Box-Cryptography-and-an-AES-Implementation-Chow-Eisen/8714edde0892559602ad4239e80ec226a1bbe8d8))
- **SAC 2004（BGE 代数攻击）**：Olivier Billet, Henri Gilbert, Charaf Ech-Chatbi, *"Cryptanalysis of a White Box AES Implementation"*, SAC 2004. ([Springer LNCS 链接](https://link.springer.com/chapter/10.1007/978-3-540-30564-4_16))
- **CHES 2003（AES 差分故障分析原理）**：Gilles Piret, Jean-Jacques Quisquater, *"A Differential Fault Attack Technique against SPN Structures, with Application to the AES and KHAZAD"*, CHES 2003. ([Springer LNCS 链接](https://link.springer.com/chapter/10.1007/978-3-540-45238-6_7))
- **CHES 2016 Best Paper（DCA 软件侧信道攻击）**：Joppe W. Bos, Charles Hubain, Wil Michiels, Philippe Teuwen, *"Differential Computation Analysis: Hiding Your White-Box Designs is Not Enough"*, CHES 2016. ([IACR ePrint 2015/260](https://eprint.iacr.org/2015/260) · [Deadpool 配套实验库](https://github.com/SideChannelMarvels/Deadpool))
- **SideChannelMarvels 开源评估套件**：包含 [`PhoenixAES`](https://github.com/SideChannelMarvels/JeanGrey) / `JeanGrey`（自动化 DFA 求解器）与 [`Daredevil`](https://github.com/SideChannelMarvels/Daredevil)（高阶 CPA/DCA 相关性分析引擎），汇总于 <https://github.com/SideChannelMarvels>。
