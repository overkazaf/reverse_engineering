---
title: "学习资源 (Learning Resources)"
date: 2024-12-05
lastmod: 2026-12-24
type: posts
tags: ["Native层", "浏览器指纹", "签名验证", "Frida", "学术论文", "技术频道", "资源"]
weight: 10
---

# 学习资源 (Learning Resources)

本页面（编号 **X02**）汇总了 Android 逆向工程与移动安全对抗领域的高质量学习资源，涵盖经典书籍、一线安全团队博客、活跃技术社区、交互式训练营（Dojo）、国内外视频频道、峰会资料库以及 **100% 权威核验的核心顶会论文精选表**。

> **进阶延伸**：如需查看 30+ 篇顶会论文的突破点深度批注、开源复现仓库（Artifact）、本书配方映射表以及论文精读工作流，请直接阅读姊妹篇 **[X06: 顶会论文、技术频道与研究站点精读全景](./academic_papers_and_channels.md)**。

---

## 书籍 (Books)

### 入门与基础

- **《Android 软件安全与逆向分析》**（丰生强 / 非虫）  
  中文 Android 逆向领域的启蒙经典，系统涵盖 APK 结构、DEX/Smali 语法、静态分析与早期动态调试方法论。
- **《Android 安全攻防实战》**（EaaLaboratory）  
  偏向实战演练，包含大量应用审计、Hook 注入与常见保护分析案例。
- **《Practical Binary Analysis》**（Dennis Andriesse）  
  深入浅出地讲解 ELF 二进制结构、反汇编原理、动态二进制插桩（DBI）、污点分析与符号执行，是补齐 Android Native SO 逆向底座的绝佳读物。

### 进阶与深入

- **《Android Internals: A Confectioner's Cookbook》**（Jonathan Levin）  
  [官方网站 (`newandroidbook.com`)](http://newandroidbook.com/)  
  深入剖析 Android 启动链、Binder IPC、ART 运行时与系统服务底层机制的权威著作。
- **《Android Hacker's Handbook》**（Joshua J. Drake 等）  
  全面拆解 Android 安全沙箱边界、系统级攻击面、内核漏洞挖掘与利用技术。
- **《OWASP MASTG - Mobile Application Security Testing Guide》**（OWASP）  
  [在线文档 (`mas.owasp.org/MASTG`)](https://mas.owasp.org/MASTG/) | [GitHub (`OWASP/owasp-mastg`)](https://github.com/OWASP/owasp-mastg)  
  全球移动应用安全测试与逆向评估的行业黄金标准参考文档，随 Android 14–16 隐私与硬件密钥机制持续迭代。

---

## 博客与研究团队 (Blogs & Research Labs)

### 顶尖个人研究员博客

- **Romain Thomas**（[romainthomas.fr](https://romainthomas.fr/)）  
  `LIEF`、`O-MVLL`（开源移动 LLVM 混淆器）与 `dProtect` 作者，深度剖析 R8 字节码保护与 ARM64 Native 编译期混淆原理。
- **Maddie Stone**（[Google Project Zero](https://googleprojectzero.blogspot.com/)）  
  长期深耕在野 0-day 漏洞与高复杂度 Android 恶意软件逆向分析，逻辑极其严密。
- **Evilpan（有价值炮灰）**（[evilpan.com](https://evilpan.com/)）  
  国内高质量原创二进制与 Android 系统底层博客，涵盖 JNI/ART 内部机制、内核调试与硬件逆向。
- **canyie**（[blog.canyie.top](https://blog.canyie.top/)）  
  `Pine` ART Hook 作者、Magisk 与 LSPosed 核心开发者，对 Android ART 虚拟机、Zygisk 注入与 Root 隐藏对抗有源码级透彻解读。
- **r0ysue（肉丝）**  
  国内知名 Android 逆向讲师，`r0capture` 作者，围绕 Frida、Unidbg 与 AOSP 定制脱壳输出了丰富的实战笔记。
- **Orange Tsai**  
  享誉国际的攻防研究员，其跨协议解析差异与攻击面发现思路对客户端协议逆向同样极具启发性。

### 安全实验室与厂商技术博客

- **Quarkslab Blog**（[blog.quarkslab.com](https://blog.quarkslab.com/)）  
  `QBDI`、`Triton` 与众多 OLLVM/MBA 反混淆及白盒密码还原技术的发源地，Native 逆向必读。
- **Google Project Zero**（[googleprojectzero.blogspot.com](https://googleprojectzero.blogspot.com/)）  
  发布大量关于 Android Linux 内核、Binder 驱动、GPU 固件、TEE 与基带芯片的顶级漏洞逆向报告。
- **Hex-Rays Blog**（[hex-rays.com/blog](https://hex-rays.com/blog/)）  
  IDA Pro 官方技术专栏，学习 Hex-Rays Microcode API 与自动化去混淆插件（如 `gooMBA`）的第一手资料。
- **Trail of Bits Blog**（[blog.trailofbits.com](https://blog.trailofbits.com/)）  
  在二进制提升（LLVM IR Lifting）、符号执行与密码学工程审计方面造诣深厚。
- **Check Point Research**（[research.checkpoint.com](https://research.checkpoint.com/)）  
  高频披露最新 Android 银行木马家族、商业间谍软件壳形态与移动芯片 TrustZone 漏洞。

---

## 课程、交互式训练营与在线速查站 (Courses, Dojos & Lookup Sites)

### 系统化公开课与交互式靶场

- **Android App Reverse Engineering 101**（Maddie Stone）  
  [在线课程主页 (`maddiestone.github.io/AndroidAppRE`)](https://maddiestone.github.io/AndroidAppRE/) | [GitHub 讲义与样本 (`maddiestone/AndroidAppRE`)](https://github.com/maddiestone/AndroidAppRE)  
  由浅入深的工作坊式开源教程，配套真实样本演练 DEX 静态分析、Native JNI 追踪与反混淆基础。
- **OpenSecurityTraining2 (OST2)**  
  [ost2.fyi](https://ost2.fyi/)  
  完全免费的系统级底层安全课程平台，提供体系化的架构汇编、Ghidra 进阶逆向、调试器原理与内核安全视频及实验。
- **pwn.college**  
  [pwn.college](https://pwn.college/)  
  亚利桑那州立大学（`angr` 核心团队）出品的交互式二进制与 Linux 安全训练场（Dojo），支持浏览器直连在线环境闯关。
- **Frida 官方文档**（[frida.re/docs/home](https://frida.re/docs/home/)）与 **OWASP MAS Crackmes**（[mas.owasp.org/crackmes](https://mas.owasp.org/crackmes/)）  
  掌握 `Interceptor`、`Stalker`、`Java`/`ObjC` API 并配合标准分级 CrackMe 检验反篡改与密钥提取能力。

### 逆向高频在线速查工具

- **AOSP Code Search**（[cs.android.com](https://cs.android.com/)）：在线毫秒级检索 Android 各版本 `art`、`bionic/linker`、`keystore2` 与系统服务源码。
- **Compiler Explorer**（[godbolt.org](https://godbolt.org/)）：实时对比 C/C++ 代码在 `ARM64 Clang -O2` 与混淆编译参数下生成的汇编模式。
- **ARM64 Syscall Table**（[arm64.syscall.sh](https://arm64.syscall.sh/)）：快速反查加固壳内联 `SVC #0` 指令中 `x8` 寄存器对应的 Linux/Android ARM64 系统调用号与参数约定。

---

## 视频频道与安全峰会资料库 (Video Channels & Conference Archives)

### 国内外高质量视频频道

| 平台 | 频道 / 专栏 | 链接 | 核心看点 |
| :--- | :--- | :--- | :--- |
| **YouTube** | **LaurieWired** | [@lauriewired](https://www.youtube.com/@lauriewired) | Android APK/SO 逆向、ARM64 汇编、OLLVM 拆解与 `GhidraMCP` AI 逆向实战 |
| **YouTube** | **OALabs** | [@OALabs](https://www.youtube.com/@OALabs) | IDA Pro / Ghidra 恶意代码脱壳、IDAPython 自动化解密脚本编写 |
| **YouTube** | **LiveOverflow** | [@LiveOverflow](https://www.youtube.com/@LiveOverflow) | 逆向心智模型培养、二进制漏洞利用与硬件故障注入可视化解析 |
| **YouTube** | **Off By One Security** | [@OffByOneSecurity](https://www.youtube.com/@OffByOneSecurity) | 内核漏洞挖掘、Fuzzing 与顶级二进制研究员长篇实操访谈 |
| **YouTube** | **Stacksmashing** / **Low Level** | [@stacksmashing](https://www.youtube.com/@stacksmashing) · [@LowLevelTV](https://www.youtube.com/@LowLevelTV) | 硬件安全芯片破解、固件逆向、ELF 加载机制与底层系统调用 |
| **YouTube** | **John Hammond** | [@_JohnHammond](https://www.youtube.com/@_JohnHammond) | 真实恶意样本与多层脚本混淆载荷的快速剥离演练 |
| **Bilibili / 国内** | **看雪学苑（看雪 SDC 峰会）** | [kanxue.com](https://www.kanxue.com/) | 历届看雪安全开发者峰会移动安全、VMP 还原、eBPF 与风控对抗演讲回放 |
| **Bilibili / 国内** | **r0ysue（肉丝）/ 先知与补天大会公开课** | Bilibili 检索对应专栏 | Frida 通杀抓包、Unidbg 补环境仿真、AOSP 脱壳定制与端安全实战分享 |
| **Podcast** | **DAY[0]** / **Unnamed RE Podcast** | [dayzerosec.com](https://dayzerosec.com/) · [unnamedre.com](https://reverseengineering.unnamedre.com/) | 每周最新二进制漏洞利用深度复盘与软硬件逆向工程专题对谈 |

### 顶级学术会议与工业峰会开放归档

- **USENIX Security Open Access**（[usenix.org/conferences](https://www.usenix.org/conferences)）：100% 免费开放论文 PDF、演讲视频与开源 Artifact。
- **NDSS Symposium & BAR Workshop**（[ndss-symposium.org](https://www.ndss-symposium.org/)）：免费获取移动恶意代码分析、网络指纹及二进制分析工作坊（BAR）全部论文。
- **IEEE S&P Oakland SoK 专库**（[oaklandsok.github.io](https://oaklandsok.github.io/)）：历年安全体系化综述（SoK）一站式 PDF 索引。
- **IACR Cryptology ePrint**（[eprint.iacr.org](https://eprint.iacr.org/)）：白盒密码设计、CHES 侧信道（DCA）与差分故障分析（DFA）权威预印本库。
- **DEF CON Media Server**（[media.defcon.org](https://media.defcon.org/)）与 **DBLP 文献索引**（[dblp.org](https://dblp.org/)）：历届 DEF CON 演讲胶片/工具包直链下载，以及权威计算机论文元数据核验入口。

---

## 论坛与社区 (Forums & Communities)

- **看雪论坛 (Kanxue)**（[bbs.kanxue.com](https://bbs.kanxue.com/)）：国内历史最悠久的二进制安全社区，Android 安全版块汇聚了大量脱壳、Unidbg、OLLVM 还原与内核对抗精品帖。
- **吾爱破解 (52pojie)**（[52pojie.cn](https://www.52pojie.cn/)）：国内活跃度极高的逆向入门与工具分享社区，适合初学者循序渐进练习移动安全分析。
- **XDA Forums**（[xdaforums.com](https://xdaforums.com/)）：全球最大的 Android ROM 定制、Bootloader 解锁、KernelSU / Magisk 模块与 GKI 内核开发社区。
- **Reddit `r/ReverseEngineering`**（[reddit.com/r/ReverseEngineering](https://www.reddit.com/r/ReverseEngineering/)）：国际逆向工程技术讨论区，第一时间同步最新反编译插件、顶会论文与硬件破解动态。

---

## 学术论文精选 (Verified Flagship Academic Papers)

以下精选 **18 篇** 经过严格核验的移动安全与逆向工程标志性论文（详细技术拆解与开源复现指南见 **[X06: 顶会论文、技术频道与研究站点精读全景](./academic_papers_and_channels.md)**）：

| 专题方向 | 论文标题与作者 | 发表会议 / 年份 | 权威链接与开源仓库 |
| :--- | :--- | :--- | :--- |
| **二进制分析与符号执行** | *SoK: (State of) The Art of War: Offensive Techniques in Binary Analysis* (Shoshitaishvili et al.) | IEEE S&P 2016 | [PDF](https://oaklandsok.github.io/papers/shoshitaishvili2016.pdf) · [`angr/angr`](https://github.com/angr/angr) |
| **符号执行综述** | *A Survey of Symbolic Execution Techniques* (Baldoni et al.) | ACM CSUR 2018 | [arXiv:1610.00502](https://arxiv.org/abs/1610.00502) |
| **编译期代码混淆** | *Obfuscator-LLVM — Software Protection for the Masses* (Junod et al.) | IEEE/ACM SPRO 2015 | [DOI](https://doi.org/10.1109/SPRO.2015.10) · [`obfuscator`](https://github.com/obfuscator-llvm/obfuscator) |
| **程序合成反混淆** | *Syntia: Synthesizing the Semantics of Obfuscated Code* (Blazytko et al.) | USENIX Security 2017 | [USENIX](https://www.usenix.org/conference/usenixsecurity17/technical-sessions/presentation/blazytko) · [`RUB-SysSec/syntia`](https://github.com/RUB-SysSec/syntia) |
| **VMP 虚拟化还原** | *VMHunt: A Verifiable Approach to Partially-Virtualized Binary Code Simplification* (Xu et al.) | ACM CCS 2018 | [DOI](https://doi.org/10.1145/3243734.3243827) |
| **MBA 表达式代数化简** | *MBA-Blast: Unveiling and Simplifying Mixed Boolean-Arithmetic Obfuscation* (Liu et al.) | USENIX Security 2021 | [PDF](https://www.usenix.org/system/files/sec21-liu-binbin.pdf) · [`MBA-Blast`](https://github.com/softsec-unh/MBA-Blast) |
| **Android 主动脱壳** | *DexHunter: Toward Extracting Hidden Code from Packed Android Applications* (Zhang et al.) | ESORICS 2015 | [DOI](https://doi.org/10.1007/978-3-319-24177-7_15) · [`DexHunter`](https://github.com/zyq8709/DexHunter) |
| **Android 自适应脱壳** | *Adaptive Unpacking of Android Apps (PackerGrind)* (Xue et al.) | IEEE/ACM ICSE 2017 | [DOI](https://doi.org/10.1109/ICSE.2017.40) · [`adaptiveunpacker`](https://github.com/rewhy/adaptiveunpacker) |
| **Android 混淆生态实证** | *Understanding Android Obfuscation Techniques: A Large-Scale Investigation in the Wild* (Dong et al.) | SecureComm 2018 | [arXiv:1801.01633](https://arxiv.org/abs/1801.01633) |
| **ARM ETM 硬件脱壳** | *Happer: Unpacking Android Apps via a Hardware-Assisted Approach* (Xue et al.) | IEEE S&P 2021 | [DOI](https://doi.org/10.1109/SP40001.2021.00105) |
| **白盒密码 DCA 攻击** | *Differential Computation Analysis: Hiding Your White-Box Designs is Not Enough* (Bos et al.) | IACR CHES 2016 | [ePrint 2015/260](https://eprint.iacr.org/2015/260) · [`Deadpool`](https://github.com/SideChannelMarvels/Deadpool) |
| **TrustZone TEE 漏洞综述** | *SoK: Understanding the Prevailing Security Vulnerabilities in TrustZone-assisted TEE Systems* (Cerdeira et al.) | IEEE S&P 2020 | [PDF](https://oaklandsok.github.io/papers/cerdeira2020.pdf) |
| **Keymaster 硬件密钥逆向** | *Trust Dies in Darkness: Shedding Light on Samsung's TrustZone Keymaster Design* (Shakevsky et al.) | USENIX Security 2022 | [PDF](https://www.usenix.org/system/files/sec22-shakevsky.pdf) · [`keybuster`](https://github.com/shakevsky/keybuster) |
| **Widevine DRM 逆向** | *Exploring Widevine for Fun and Profit* (Patat et al.) | IEEE WOOT 2022 | [arXiv:2204.09298](https://arxiv.org/abs/2204.09298) |
| **跨端指纹与传感器指纹** | *Browser Fingerprinting: A Survey* (Laperdrix et al.) & *SensorID* (Zhang et al.) | ACM TWEB 2020 / IEEE S&P 2019 | [arXiv:1905.01051](https://arxiv.org/abs/1905.01051) · [SensorID DOI](https://doi.org/10.1109/SP.2019.00072) |
| **协议伪装与指纹一致性** | *The Parrot Is Dead* (Houmansadr et al.) & *FP-Inconsistent* (Venugopalan et al.) | IEEE S&P 2013 / arXiv 2025 | [Parrot PDF](https://people.cs.umass.edu/~amir/papers/parrot.pdf) · [arXiv:2406.07647](https://arxiv.org/abs/2406.07647) |
| **大模型二进制反编译** | *LLM4Decompile: Decompiling Binary Code with Large Language Models* (Tan et al.) | EMNLP 2024 | [arXiv:2403.05286](https://arxiv.org/abs/2403.05286) · [`LLM4Decompile`](https://github.com/albertan017/LLM4Decompile) |
| **大模型符号恢复与反混淆** | *ReSym* (Xie et al., CCS '24) & *CASCADE* (Jiang et al., ICSE-SEIP '26) | ACM CCS 2024 / ICSE 2026 | [ReSym PDF](https://www.cs.purdue.edu/homes/lintan/publications/resym-ccs24.pdf) · [arXiv:2507.17691](https://arxiv.org/abs/2507.17691) |

### 推荐阅读顺序

根据不同的实战定位，建议按以下顺序循序精读上述核验文献：

- **移动安全与脱壳研究员**：
  1. *Understanding Android Obfuscation Techniques* (`arXiv:1801.01633`) — 建立真实在野 APK 混淆与加固全局认知
  2. *DexHunter* (ESORICS '15) $\rightarrow$ *Happer* (IEEE S&P '21) — 贯通从 ART 主动调用脱壳到 ARM 硬件追踪脱壳的演进脉络
  3. *TrustZone TEE SoK* (IEEE S&P '20) & *Samsung Keymaster* (USENIX Security '22) — 深入 TEE 硬件信任根与 Key Attestation 边界

- **Native 逆向与算法还原工程师**：
  1. *Obfuscator-LLVM* (SPRO '15) & *angr SoK* (IEEE S&P '16) — 掌握 LLVM IR 混淆生成原理与符号执行基础
  2. *Syntia* (USENIX Security '17) & *MBA-Blast* (USENIX Security '21) — 攻克 VMP Handler 语义合成与 MBA 表达式代数化简
  3. *Differential Computation Analysis* (CHES '16) & *ReSym* (CCS '24) — 掌握白盒 AES 轨迹破密与剥离符号结构体恢复

- **风控对抗与采集架构工程师**：
  1. *The Parrot Is Dead* (IEEE S&P '13) — 理解为何表面模仿 `ClientHello` 难以逃过深度 TLS 状态机指纹识别
  2. *Browser Fingerprinting: A Survey* (`arXiv:1905.01051`) & *SensorID* (IEEE S&P '19) — 梳理软件层与传感器校准层指纹熵源
  3. *FP-Inconsistent* (`arXiv:2406.07647`) — 洞察现代反机器人引擎如何利用属性跨时空不自洽规则识别改机流量

---

## 官方源码与文档基准

- **Android Open Source Project (AOSP)**（[source.android.com](https://source.android.com/)）：阅读系统源码是解决一切 ART、Linker 与沙箱疑惑的终极途径，日常配合 [cs.android.com](https://cs.android.com/) 在线交叉检索效率最高。
- **Android Developers Documentation**（[developer.android.com/docs](https://developer.android.com/docs)）：逆向分析遇到陌生系统 API、Keystore 参数或生命周期回调时的第一权威参考。
