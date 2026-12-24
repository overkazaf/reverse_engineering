---
title: "逆向工程 Cookbook"
date: 2025-03-03
lastmod: 2026-12-24
tags: ["WebAssembly", "加密分析", "Hook", "DEX", "IDA Pro", "反混淆", "eBPF", "LLM"]
---

## 写在前面

**逆向工程**，这门充满神秘色彩的技术艺术，一直是安全研究者、开发者和技术爱好者心中的"圣杯"。它不仅需要扎实的编程功底，更需要对系统底层的深刻理解，以及那份在迷宫中寻找出口的耐心与智慧。然而，市面上的逆向工程资料要么过于零散，要么晦涩难懂，让许多初学者望而却步。

本书的诞生，源于我近期阅读 r0ysue 的多本逆向书籍（如《Frida Android SO逆向深入实践》、《unidbg逆向工程原理与实践》等）之后的冲动，以及个人多年逆向实战中的朴素愿望：*将散落在各处的知识碎片，系统地串联成一条清晰的学习路径*。

有人说 AI 让知识变得"廉价"了，但我更愿意这样理解：**AI 时代，知识不是更廉价，而是更易获取**。真正稀缺的，从来不是信息本身，而是*将知识有效组织、精准表达、并转化为可执行智慧*的能力。这本手册，正是这一理念的实践。

### 人机协作的创作实验

这本手册成为了一次独特的创作实验。在这个项目中，分工明确而高效：

- **Claude Code Opus 4.5** 化身"牛马程序员"，负责所有代码示例的编写与调试、大型代码库的深度理解与重构、架构流程图的创建、批量处理 Markdown 格式问题，以及自动化文档生成流程
- **Gemini Pro 3.0** 担当"科研老师傅"，负责海量技术知识点的调研、梳理与发散，从 arXiv 前沿论文到工业界实践资料的深度阅读与分析
- **Carbon（Google Antigravity · Gemini 4 Carbon）** 化身"全栈总审校与前沿攻坚架构师"，负责 v2.1–v2.3 全书知识体系的多轮深度查漏补缺、11 大现代逆向盲区与顶会文献专章创作、24+ 篇核心章节零门槛「实战演练场」注入、历史伪造/讹误学术引用的全量排雷清洗、离线 PDF 引擎升级重制，以及基于 Hugo 生产构建的全站 16,500+ 处内部链接零误差核验
- 而我则作为"Agent善后工程师"，结合自己的实战经验，负责全书的顶层架构设计、内容审核、版本管理、关键技术把关

---

## 这本书适合谁？

无论你是**安全研究员**、**渗透测试工程师**、**数据工程师**，还是对底层技术充满好奇的**开发者**，本书都将为你提供从入门到进阶的完整路径。

我们采用"**配方式 + 动手演练场 + 顶会论文溯源**"的组织结构，每个章节都是一个独立的实战场景，你可以按需阅读，也可以系统学习。书中涵盖了**网络与二进制协议抓包**、**白盒密码与加密分析**、**反检测与硬件信任根对抗**、**脱壳与跨平台引擎还原**、**内核级动态追踪**与**AI 辅助逆向**等核心主题，并配有大量本地可直接运行验证的沙箱与脚本。

我们的目标是：*让你读完每一个配方后，既能立即动手复现与实践，也能顺着顶会论文与一线频道摸清学术与工业界前沿脉络*。

---

## 最新更新：基于 Carbon 的多轮深度增补、实战演练与顶会文献全景 (v2.1 – v2.3)

> **🕒 最新更新时间**：`2026-12-24 (UTC+8)` · 在线文档站与双册离线 PDF 电子书均已同步升级至 **v2.3**（全仓共 **193 篇**正式技术文章，PDF 合集 **196 章节**）。

在 **v2.1 – v2.3** 连续三轮深度迭代中，我们引入 **Carbon（Google Antigravity · Gemini 4 Carbon）** 对全书进行了地毯式盲区补全、动手演练场注入、学术文献勘误以及全站零死链构建级核验：

### 1. 新增 11 大前沿技术与学术导航专章

- **Android 核心专章（7 篇）**：
  - **[Protobuf、gRPC 与私有二进制序列化协议逆向实战](/reverse_engineering/android/01-recipes/network/protobuf_and_grpc_reversing/)** (`R43`)：Wire 编码盲解、gRPC 5 字节帧头、Frida `DescriptorPool` 内存提取 `.proto` 与零依赖自动 Schema 推导实验。
  - **[白盒密码学 (White-Box AES/SM4) 逆向、侧信道 (DCA) 与差分故障攻击 (DFA) 实战](/reverse_engineering/android/01-recipes/network/whitebox_crypto_and_dfa/)** (`R44`)：深入 T-Box/Ty-Box 查表融合机制、Unidbg/QBDI 软件能量轨迹 DCA，以及纯 Python 实现第 9 轮单字节故障注入与 $K_{10} \to K_0$ 主密钥还原实验。
  - **[React Native (Hermes 字节码) 与 Kotlin Multiplatform 跨平台逆向案例](/reverse_engineering/android/03-case-studies/case_react_native_and_kmp/)** (`C09`)：补齐 Unity + Flutter + RN/KMP 跨端三剑客，拆解 HBC 字节码结构、SHA-1 校验重算、JSI C++ Hook 与 Kotlin 协程 `invokeSuspend` 状态机还原。
  - **[JADX 静态分析与高级反编译指南](/reverse_engineering/android/02-tools/static/jadx_guide/)** (`T15`)、**[AI / LLM 辅助逆向与反混淆对抗实战](/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/)** (`R41`，打通四关靶场)、**[Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗](/reverse_engineering/android/01-recipes/anti-detection/play_integrity_and_key_attestation/)** (`R42`)。
  - **[Android 顶会论文、技术频道与研究站点精读全景](/reverse_engineering/android/05-appendix/academic_papers_and_channels/)** (`X06`)：收录 27+ 篇 100% 核验的 S&P / USENIX / CCS / CHES 论文、硬核频道与 Dojo 站点。
- **Web 核心专章（4 篇）**：
  - **[Webpack / Vite 现代打包器逆向、AST 自动扣模块与浏览器 RPC 注入实战](/reverse_engineering/web/04-advanced-recipes/webpack_and_bundler_reversing/)** (`R21`)：详解 `webpackChunk.push` 寄生夺取 `__webpack_require__`、动态最小依赖图打包与 WebSocket JSRPC 远程调用。
  - **[Web 二进制协议 (Protobuf / gRPC-Web / MsgPack) 与流式接口 (SSE / Fetch Stream) 逆向](/reverse_engineering/web/04-advanced-recipes/protobuf_and_grpc_web_reversing/)** (`R22`)：前端 `protobufjs` 描述符提取、gRPC-Web 数据/Trailer 双帧编解码与 `ReadableStream` 无损劫持。
  - **[WebGL / WebGPU、AudioContext 与 Client Hints 高熵硬件指纹及一致性对抗](/reverse_engineering/web/04-advanced-recipes/webgl_audio_and_hardware_fingerprinting/)** (`R23`)：剖析 GPU/音频栈硬件指纹与 CreepJS / BotD 伪造一致性“测谎仪”（Lie Detector）对抗实验。
  - **[Web 顶会论文、学习频道与实战靶场精读全景](/reverse_engineering/web/11-resources/academic_papers_and_channels/)** (`X04`)：系统解读 Google CASCADE、JsDeObsBench、ByteDefender、AmIUnique 等 20+ 篇权威论文及在线练习靶场。

### 2. 推荐学习频道、练习靶场与顶会论文导航（v2.3 全新精选）

| 类别 | 精选推荐代表 | 直达入口 |
|------|--------------|----------|
| **硬核视频频道 (YouTube / B站)** | **LaurieWired** (ARM64/Android/GhidraMCP)、**LiveOverflow** (二进制/浏览器安全)、**OALabs** (IDA/Ghidra 脱壳)、**Off By One Security**、**Chrome for Developers**；B站 **看雪学苑 (SDC 峰会)**、**r0ysue (肉丝)**、**崔庆才丨静觅**、**K哥爬虫** | [Android 频道与论文导航 →](/reverse_engineering/android/05-appendix/academic_papers_and_channels/)<br>[Web 频道与靶场导航 →](/reverse_engineering/web/11-resources/academic_papers_and_channels/) |
| **交互式练习靶场与诊断站点** | **OpenSecurityTraining2 (`ost2.fyi`)**、**pwn.college**、**OWASP MASTG Crackmes**、**AOSP Code Search (`cs.android.com`)**、**Compiler Explorer (`godbolt.org`)**；Web 端 **Scrape.Center**、**猿人学题库**、**PortSwigger Academy**、**CreepJS 测谎站**、**AST Explorer** | [CTF 与 CrackMe 平台大全 →](/reverse_engineering/android/05-appendix/ctf_platforms/)<br>[开源项目生态精选 →](/reverse_engineering/android/05-appendix/github_projects/) |
| **必读顶会学术论文 (100% 核验)** | *SoK: Art of War (`angr`, S&P'16)*、*Syntia (USENIX'17)*、*MBA-Blast (USENIX'21)*、*DexHunter / PackerGrind / Happer (S&P'21)*、*White-Box DCA (CHES'16)*、*TrustZone TEE SoK (S&P'20)*、*LLM4Decompile & ReSym (CCS'24)*、*Google CASCADE (ICSE'26)*、*Cookieless Monster & AmIUnique & FP-Stalker (S&P)*、*The Parrot Is Dead (S&P'13)* | [Android 顶会论文精读 →](/reverse_engineering/android/05-appendix/academic_papers_and_channels/)<br>[Web 顶会论文精读 →](/reverse_engineering/web/11-resources/academic_papers_and_channels/) |

### 3. 24+ 大零门槛「实战演练场」与全仓文献排雷

- **24+ 篇核心章节内置自包含演练场**：覆盖 JADX 30s 自制混淆 DEX、Z3 求解 MBA 与 ASLR 排雷、TEE 证书链纯 Python ASN.1 解码、查表式白盒 AES 第 9 轮 DFA 密钥恢复、Protobuf/gRPC 盲解、Hermes HBC 补丁、V8 四级管线与 Ignition 字节码、WebIDL 7 项补环境测谎对抗、Webpack 5 寄生注入、Playwright+FastAPI JSVMP 签名池等。
- **学术文献真伪全面核验与清洗**：彻底清除旧版附录中历史脚本误植的数十条无关学科 arXiv 链接，替换为 100% 核验作者、顶会年份、DOI/PDF 与开源复现仓库的真实权威文献，并保持全站 **16,500+ 内部链接 0 断链**。

---

## 两本实战手册 + 一个实战靶场

### [Android 逆向工程 Cookbook](/reverse_engineering/android/)

从入门到精通的 Android 逆向与安全分析实战手册（**111 篇深度文档 · PDF 全量 112 章节**）。

**核心内容：**
- **工具与内核原理**：Frida、Xposed/LSPosed、Unidbg、KernelSU、eBPF、JADX、IDA Pro、Ghidra
- **实战配方 (44 篇)**：脱壳修复、OLLVM/VMP 反混淆、白盒密码 DFA/DCA、Protobuf/gRPC 逆向、AI/LLM 辅助逆向、Play Integrity & Key Attestation、TLS/JA3/JA4 指纹
- **案例研究 (9 篇)**：音乐 App、视频 DRM、社交风控、加密协议、Unity 游戏、Flutter 应用、React Native (Hermes) & KMP、恶意木马分析
- **系统参考与顶会导读**：DEX/Smali/ELF/ART/Binder/SELinux/Boot & GKI、Android 4.4–15 安全演进、现代湖仓 OLAP、顶会论文与频道全景

[进入 Android 手册 →](/reverse_engineering/android/) | [下载最新 PDF v2.3](/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf)

---

### [Web 逆向工程 Cookbook](/reverse_engineering/web/)

从入门到精通的 Web 逆向与数据采集实战手册（**82 篇深度文档 · PDF 全量 84 章节**）。

**核心内容：**
- **底层与工具链**：浏览器多进程/OOPIF、V8 四级 JIT 字节码、WebIDL 原型链契约、DevTools、Burp Suite、Wireshark、Playwright、Babel AST
- **实战配方 (23 篇)**：Webpack/Vite 劫持与 JSRPC、JS OB 反混淆、JSVMP 虚拟机保护、WebAssembly 逆向、Protobuf/gRPC-Web/流式接口、Canvas/WebGL/WebGPU/Audio/WebRTC/TLS 指纹、HTTP/2 & HTTP/3
- **案例研究 (6 篇)**：电商、社交媒体、金融高风控、视频流媒体、新闻聚合与搜索引擎平台
- **工程实践与学术生态**：分布式爬虫、动态代理池、消息队列、Docker 部署、即用脚本库、顶会论文与在线练习靶场全景

[进入 Web 手册 →](/reverse_engineering/web/) | [下载最新 PDF v2.3](/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf)

---

### [AI 反混淆实战挑战靶场 (LLM Deobfuscation Challenge)](/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/)

读完理论，来试试真刀真枪的对抗！仓库内置 [`challenges/llm-deobfuscation`](https://github.com/overkazaf/reverse_engineering/tree/master/challenges/llm-deobfuscation) 四阶段链式 `verify_key()` 逆向挑战：

- **FLAG 1 (`CFF`)**：8 状态控制流平坦化恢复
- **FLAG 2 (`BCF + MBA`)**：不透明谓词剥离与混合布尔算术化简
- **FLAG 3 (`IS + CFF + BCF`)**：多维叠加高强度 OLLVM 复合混淆突破
- **FLAG 4 (`Anti-Agent Trap`)**：专门针对纯 AI Agent 设计的蜜罐伪常量、叙事锚定与环境盐陷阱

[阅读 AI 辅助反混淆专题 →](/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/) | [获取靶场二进制与源码 →](https://github.com/overkazaf/reverse_engineering/tree/master/challenges/llm-deobfuscation)

---

## PDF 离线下载（v2.3 最新重制版）

为方便离线阅读和打印，我们提供基于最新 Hugo 主站内容全量重制的 PDF 电子书：

| 手册 | 版本与规模 | 大小 | 最后更新时间 | 下载链接 |
|------|------------|------|------------|----------|
| **Android 逆向工程 Cookbook** | `v2.3`（112 章节 · 2,108 页） | **8.13 MB** | `2026-12-24 (UTC+8)` | [点击下载](/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf) |
| **Web 逆向工程 Cookbook** | `v2.3`（84 章节 · 1,205 页） | **4.99 MB** | `2026-12-24 (UTC+8)` | [点击下载](/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf) |

> 可随时在仓库根目录执行 `python generate_pdf.py all --no-cache -w 8` 本地一键重新构建并同步至 `output/` 与 `site/static/pdf/`。

---

## 推荐学习路径

### Android 逆向

| 角色 | 推荐路径 |
|------|----------|
| **新手入门** | 快速入门(`Q01-Q03`) → 基础知识(`F01-F16`) → 工具指南(`T01-T15`) → 入门配方(`R01-R08`) → 学习频道(`X02/X06`) |
| **安全研究员** | 反检测(`R14-R18, R42`) → 脱壳与白盒密码(`R09-R13, R44`) → 高级反混淆与 AI 逆向(`R19-R22, R36-R41`) → 跨端案例(`C01-C09`) → 顶会论文(`X06`) |
| **数据工程师** | 网络/二进制协议与指纹(`R02, R43, R11, R23-R25`) → 自动化采集(`R28-R35, R40`) → 现代湖仓与工程实践(`E01-E10`) |

### Web 逆向

| 角色 | 推荐路径 |
|------|----------|
| **新手入门** | 快速入门 → 基础知识(浏览器架构 / V8 执行机制 / WebIDL DOM&BOM) → 工具指南 → 基础配方 |
| **安全研究员** | 进阶配方(Webpack&RPC / OB / JSVMP / Wasm / gRPC-Web / 多维硬件指纹) → 案例分析 → 顶会论文与靶场(`11-Resources`) |
| **数据工程师** | 基础配方 → 工程实践 → 脚本集合 → 项目模板 |

---

## 联系作者

- **Author**: +5
- **Email**: overkazaf@gmail.com
- **WeChat**: `_0xAF_`
- **GitHub**: [overkazaf/reverse_engineering](https://github.com/overkazaf/reverse_engineering)

---

> *本站内容定期更新，支持全文搜索。如有问题或建议，欢迎提交 Issue 或 PR。*
