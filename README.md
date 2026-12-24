<div align="center">

![Stars](https://img.shields.io/github/stars/overkazaf/reverse_engineering?style=flat-square&color=58a6ff)
![Language](https://img.shields.io/github/languages/top/overkazaf/reverse_engineering?style=flat-square&color=58a6ff)
![Last Commit](https://img.shields.io/github/last-commit/overkazaf/reverse_engineering?style=flat-square&color=58a6ff)
![Repo Size](https://img.shields.io/github/repo-size/overkazaf/reverse_engineering?style=flat-square&color=58a6ff)
[![Online Docs](https://img.shields.io/badge/Docs-Hugo%20Cookbook-success?style=flat-square)](https://overkazaf.github.io/reverse_engineering/)
[![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)](./LICENSE)

</div>

# 逆向工程烹饪食谱 (Reverse Engineering Cookbook)

欢迎来到 **逆向工程烹饪食谱**！这是一个采用**场景驱动（配方式）**组织的系统化逆向工程实战知识库，全面覆盖 **Android 逆向工程** 与 **Web 逆向工程** 两大核心领域，配套在线全文检索站点、离线 PDF 电子书以及可动手的混淆对抗靶场。

- **在线阅读主站**：[https://overkazaf.github.io/reverse_engineering/](https://overkazaf.github.io/reverse_engineering/)
- **离线电子书下载**：
  - [Android 逆向工程 Cookbook (PDF)](./site/static/pdf/android_reverse_engineering_cookbook.pdf)
  - [Web 逆向工程 Cookbook (PDF)](./site/static/pdf/web_reverse_engineering_cookbook.pdf)
- **快速启动说明**：[QUICK_START.md](./QUICK_START.md) | **版本变更记录**：[CHANGELOG.md](./CHANGELOG.md)

---

## 项目概览

本项目目前已收录 **193 篇** 深度技术文档与实战配方（PDF 合集 **196 章节**），并提供配套实验工程与逆向挑战赛题：

| 模块 | 路径 | 规模 | 核心内容 |
|------|------|------|----------|
| **Android 逆向工程 Cookbook** | [`site/content/android/`](./site/content/android/) | **111 篇** | Frida / Xposed / Unidbg / eBPF / KernelSU / JADX / IDA / Ghidra、脱壳修复、OLLVM & VMP 反混淆、白盒密码 DFA/DCA、Protobuf/gRPC 逆向、Play Integrity & Key Attestation、TLS/JA3/JA4 指纹、AI 辅助反混淆、9 大行业与跨平台（Unity/Flutter/RN Hermes/KMP）案例、顶会论文精读 |
| **Web 逆向工程 Cookbook** | [`site/content/web/`](./site/content/web/) | **82 篇** | 浏览器多进程/OOPIF、V8 四级 JIT 字节码、WebIDL 原型链契约、DevTools / Burp / Wireshark / AST、Webpack/Vite 劫持与 JSRPC、JS OB 反混淆、JSVMP 与 WebAssembly 逆向、Protobuf/gRPC-Web/流式接口、Canvas/WebGL/WebGPU/Audio/WebRTC/TLS 指纹对抗、分布式采集工程与顶会论文/靶场全景 |
| **AI 逆向挑战靶场 (Challenges)** | [`challenges/`](./challenges/) | 4 关实战 | [`llm-deobfuscation`](./challenges/llm-deobfuscation/)：基于学术前沿的四阶段 `verify_key()` 混淆链（CFF → BCF+MBA → IS+CFF+BCF → Anti-Agent 蜜罐陷阱），检验人机协同逆向边界 |
| **Native & 风控演练场 (Playground)** | [`android_reversing/playground/`](./android_reversing/playground/) | 2 套工程 | JNI 动态注册演练工程与企业级风控 SDK 原型（含 ArtMethod 直接注册、Native 层环境检测与 CMake 构建体系） |

---

## 🤖 人机协作与最新更新（基于 Carbon 多轮深度增补、演练场与顶会文献核验 · v2.3）

> **🕒 最新更新时间**：`2026-12-24 (UTC+8)` · 在线站点与双册离线 PDF 电子书均已同步重新生成至 **v2.3**。

本项目是**人类安全研究者与多代前沿大模型 Agent 深度协同演进**的工程实践样本，形成了清晰的分工谱系：

| 协作角色 | 模型 / 主体 | 核心职责与贡献 |
|----------|-------------|----------------|
| **顶层架构与把关** | 人类主理人 **`+5`** (`overkazaf`) | 知识体系顶层设计、真实攻防场景提炼、靶场命题与实战质量把关 |
| **文献与知识调研** | **Gemini Pro 3.0** | 学术前沿文献梳理、底层安全机制演进脉络与跨领域参考资料调研 |
| **代码与工程构建** | **Claude Code Opus 4.5** | 全站 Hugo 工程迁移、自动化流水线、PDF 构建引擎与靶场代码开发 |
| **全仓深补、演练场与文献核验 (v2.1–v2.3)** | **Carbon（Google Antigravity · Gemini 4 Carbon）** | **多轮深度查漏补缺、11 大前沿专章与顶会导读创作、24+ 篇零门槛「实战演练场」注入、历史讹误文献彻底清零、PDF 引擎直连重制与全站 16,500+ 链接零断链核验** |

### 1. 新增 11 大前沿核心与学术导航专章（v2.1 – v2.3）

| 领域 | 新增章节 | 文件路径 | 核心看点 |
|------|----------|----------|----------|
| **Android** | **《Protobuf、gRPC 与私有二进制协议逆向实战》** (`R43`) | [`site/content/android/01-Recipes/Network/protobuf_and_grpc_reversing.md`](./site/content/android/01-Recipes/Network/protobuf_and_grpc_reversing.md) | Wire 编码拆解、gRPC 帧解包、Frida `DescriptorPool` 内存提取 `.proto` 与零依赖自动 Schema 推导实验 |
| **Android** | **《白盒密码学 (White-Box AES/SM4) 逆向与 DFA 实战》** (`R44`) | [`site/content/android/01-Recipes/Network/whitebox_crypto_and_dfa.md`](./site/content/android/01-Recipes/Network/whitebox_crypto_and_dfa.md) | Chow T-Box/Ty-Box 查表融合、Unidbg 侧信道 DCA，及纯 Python 第 9 轮单字节故障注入还原 128-bit 主密钥实验 |
| **Android** | **《React Native (Hermes) 与 KMP 跨平台逆向案例》** (`C09`) | [`site/content/android/03-Case-Studies/case_react_native_and_kmp.md`](./site/content/android/03-Case-Studies/case_react_native_and_kmp.md) | HBC 字节码结构与 SHA-1 补丁重算、`hermes-dec` 反编译、JSI C++ Hook 与 Kotlin 协程 `invokeSuspend` 状态机还原 |
| **Android** | **《JADX 静态分析与高级反编译指南》** (`T15`) | [`site/content/android/02-Tools/Static/jadx_guide.md`](./site/content/android/02-Tools/Static/jadx_guide.md) | 反混淆引擎、`jadx-script` Kotlin 自动化解密、30 秒自建混淆 DEX 演练场与 JDWP 联调 |
| **Android** | **《AI / LLM 辅助逆向与反混淆对抗实战》** (`R41`) | [`site/content/android/01-Recipes/Analysis/llm_assisted_deobfuscation.md`](./site/content/android/01-Recipes/Analysis/llm_assisted_deobfuscation.md) | MCP 工具链、四维混淆边界、Anti-Agent 蜜罐反制、Z3 求解与 ASLR 基址排雷，打通 [`challenges/llm-deobfuscation`](./challenges/llm-deobfuscation/) |
| **Android** | **《Play Integrity 与硬件密钥证明深度对抗》** (`R42`) | [`site/content/android/01-Recipes/Anti-Detection/play_integrity_and_key_attestation.md`](./site/content/android/01-Recipes/Anti-Detection/play_integrity_and_key_attestation.md) | TEE / StrongBox 信任链、Frida 一键导出证书链 + 纯 Python ASN.1 DER 逐字段解码器演练场 |
| **Android** | **《顶会论文、技术频道与研究站点精读全景》** (`X06`) | [`site/content/android/05-Appendix/academic_papers_and_channels.md`](./site/content/android/05-Appendix/academic_papers_and_channels.md) | 27+ 篇 100% 核验的 S&P / USENIX / CCS / CHES 论文精读、YouTube/B站频道与 `ost2.fyi` / `pwn.college` 导航 |
| **Web** | **《Webpack / Vite 现代打包器逆向与 RPC 注入实战》** (`R21`) | [`site/content/web/04-Advanced-Recipes/webpack_and_bundler_reversing.md`](./site/content/web/04-Advanced-Recipes/webpack_and_bundler_reversing.md) | `webpackChunk.push` 寄生夺取 `__webpack_require__`、动态最小依赖图自动打包与 WebSocket JSRPC 远程调用 |
| **Web** | **《Web 二进制协议 (Protobuf/gRPC-Web) 与流式接口逆向》** (`R22`) | [`site/content/web/04-Advanced-Recipes/protobuf_and_grpc_web_reversing.md`](./site/content/web/04-Advanced-Recipes/protobuf_and_grpc_web_reversing.md) | `protobufjs` 运行时描述符提取、gRPC-Web 双帧编解码、MsgPack 与 SSE / Fetch `ReadableStream` 无损劫持 |
| **Web** | **《WebGL / WebGPU、AudioContext 与硬件指纹对抗》** (`R23`) | [`site/content/web/04-Advanced-Recipes/webgl_audio_and_hardware_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/webgl_audio_and_hardware_fingerprinting.md) | GPU/音频栈高熵硬件指纹、Client Hints 与 CreepJS / BotD 伪造一致性测谎（Lie Detector）自检实验室 |
| **Web** | **《Web 顶会论文、学习频道与实战靶场精读全景》** (`X04`) | [`site/content/web/11-Resources/academic_papers_and_channels.md`](./site/content/web/11-Resources/academic_papers_and_channels.md) | Google CASCADE、JsDeObsBench、ByteDefender、AmIUnique 等 20+ 篇权威论文及 Scrape.Center / 猿人学 / CreepJS 导航 |

### 2. 精选学习频道、实战站点与顶会论文速览

- **硬核视频与播客频道**：**LaurieWired**（ARM64 / Android / GhidraMCP）、**LiveOverflow**（二进制与浏览器安全）、**OALabs**（IDA/Ghidra 脱壳自动化）、**Off By One Security**、**Chrome for Developers**；B站 **看雪学苑（SDC 峰会）**、**r0ysue（肉丝）**、**崔庆才丨静觅**、**K哥爬虫**；播客 **DAY[0]**、**Unnamed RE Podcast**。
- **交互式练习靶场与诊断工作台**：**OpenSecurityTraining2 (`ost2.fyi`)**、**pwn.college**、**OWASP MASTG Crackmes**、**AOSP Code Search (`cs.android.com`)**、**Compiler Explorer (`godbolt.org`)**、**Scrape.Center**、**猿人学攻防题库**、**PortSwigger Web Security Academy**、**CreepJS 伪造测谎站**、**AST Explorer**。
- **100% 核验的经典与前沿顶会论文**：涵盖 *SoK: Art of War (`angr`, IEEE S&P'16)*、*Syntia (USENIX'17)*、*VMHunt (CCS'18)*、*MBA-Blast (USENIX'21)*、*DexHunter / PackerGrind / Happer (IEEE S&P'21)*、*White-Box DCA (CHES'16 Best Paper)*、*TrustZone TEE SoK (IEEE S&P'20)*、*Exploring Widevine (WOOT'22)*、*LLM4Decompile (EMNLP'24)*、*ReSym (CCS'24)*、*Google CASCADE (ICSE'26)*、*JsDeObsBench (2025)*、*ByteDefender (CCS'25)*、*Cookieless Monster & AmIUnique & FP-Stalker (IEEE S&P)*、*The Parrot Is Dead (IEEE S&P'13 Best Practical Paper)* 等。完整精读笔记请参阅 Android [`X06`](./site/content/android/05-Appendix/academic_papers_and_channels.md) 与 Web [`X04`](./site/content/web/11-Resources/academic_papers_and_channels.md)。

### 3. 补齐的五大核心短板（v2.1 – v2.3）

- **全栈核心知识盲区补齐**：补齐 **JADX** 静态反编译、**TEE Key Attestation** 硬件证明、**白盒密码 DFA/DCA**、**双端 Protobuf / gRPC(-Web)**、**React Native Hermes & KMP**、**Webpack 5 劫持与 JSRPC**、**WebGL/WebGPU/Audio 硬件指纹与测谎对抗** 以及 **AI 辅助反混淆**全套闭环。
- **动手操作性短板（24+ 篇核心章节内置零门槛「实战演练场 Hands-on Labs」）**：所有新增专章与核心工具/基础章节均附带经 Python 3 / Node.js 22 实测验证的自包含演练脚本或单文件 HTML 靶场，复制即跑。
- **存量薄弱章节深度重构（12 篇提纲短文升级为硬核长文）**：在 v2.1 扩充 8 篇的基础上，v2.3 进一步深度重构 `javascript_execution_mechanism.md`（V8 四级 JIT 与真实字节码）、`dom_and_bom.md`（WebIDL 原型链契约与 7 项补环境测谎）、`browser_architecture.md`（OOPIF / Network Service 隔离 / CDP 侧信道）与 `data_warehousing_and_processing.md`（现代湖仓 Iceberg/ClickHouse/DuckDB 流式 ETL）。
- **学术文献真伪排雷与开源生态翻新**：彻底清零旧版附录与风控章节中早期脚本误植的 60+ 条无关学科 arXiv 引用，100% 替换为真实核验的顶会论文，并增补 30+ 个 2024–2026 活跃开源利器（`unidbg`、`KernelSU`、`eCapture`、`blutter`、`hermes-dec`、`GhidraMCP`、`curl_cffi`、`nodriver`、`camoufox` 等）。
- **全站零死链构建与双册 PDF 直连同步**：通过 Hugo [`render-link.html`](./site/layouts/_default/_markup/render-link.html) 保持全站 **16,500+ 条内部链接 0 断链**，并直连 `site/content/` 全量重新生成 **Android (112 章节) & Web (84 章节) v2.3 离线 PDF**。

---

## 核心特色与前沿专题

- **配方式（Recipe-Driven）组织**：拒绝枯燥的概念堆砌，每篇配方围绕“场景痛点 → 原理拆解 → 实战演练场 → 策略总结与论文溯源”闭环展开。
- **紧跟内核与现代攻防前沿**：
  - **内核级隐蔽追踪**：深入讲解 **eBPF**（uprobe/kprobe 无痕追踪 SSL 明文与系统调用）、**KernelSU** 与 **Boot Image / GKI 2.0** 架构。
  - **现代设备完整性与白盒对抗**：系统剖析 Android 4.4–15 安全演进、**Play Integrity / Key Attestation (TEE/StrongBox)** 与 **白盒 AES/SM4 DFA 差分故障攻击**。
  - **高强度编译器混淆与跨端引擎还原**：涵盖花指令消除、**OLLVM**（CFF/BCF/SUB/MBA）、Native VMP / **JSVMP**，以及 **Unity IL2CPP / Flutter Dart AOT / React Native Hermes / Webpack 5** 全栈还原。
  - **AI / LLM 辅助逆向与反制**：结合 MCP 自动化工具链（GhidraMCP / IDA MCP）与仓库内置 [`challenges/llm-deobfuscation`](./challenges/llm-deobfuscation/) 靶场，实测大模型反混淆边界与 Anti-Agent 蜜罐对抗。
- **从单点破解到规模化工程**：涵盖群控 vs API 逆向技术选型、动态住宅代理池、Kafka/RabbitMQ/Redis 削峰、现代湖仓一体（Iceberg/ClickHouse/DuckDB）与容器化监控。

---

## 目录结构

项目已完成向 **Hugo (FixIt 主题)** 的统一迁移，`site/content/` 为当前在线文档唯一主干源（`android_reversing/` 与 `web_reversing/` 保留历史 MkDocs 归档、PDF 导航配置及 `playground/` 实验源码）：

```text
reverse_engineering/
├── site/                               # Hugo 在线文档主站 (唯一活跃内容源)
│   ├── hugo.toml                       # Hugo & FixIt 主题配置
│   ├── layouts/                        # 自定义模板与 Markdown 链接解析钩子
│   ├── static/pdf/                     # 发布的离线 PDF 电子书 (v2.3)
│   └── content/
│       ├── android/                    # Android 逆向工程 Cookbook (111 篇)
│       │   ├── 00-Quick-Start/         # 10 分钟快速上手、环境搭建
│       │   ├── 01-Recipes/             # 核心实战配方 (44 篇: Analysis / Anti-Detection / Unpacking / Network / Native / Scripts / Automation)
│       │   ├── 02-Tools/               # 工具与底层原理 (15 篇: Frida/Xposed/Unidbg/KernelSU/eBPF + JADX/IDA/Ghidra/r2)
│       │   ├── 03-Case-Studies/        # 9 大综合实战案例 (音乐/视频DRM/社交风控/加密协议/Flutter/Unity/RN Hermes&KMP/反分析/木马)
│       │   ├── 04-Reference/           # 参考体系 (34 篇: Foundations 基础 / Advanced 系统与混淆高阶 / Engineering 现代湖仓与工程化)
│       │   └── 05-Appendix/            # 顶会论文与频道全景、开源项目、学习资源、CTF 平台、术语表与配方编号系统 (v2.3)
│       └── web/                        # Web 逆向工程 Cookbook (82 篇)
│           ├── 00-Quick-Start/         # 第一个 JS Hook、API 参数解密、简单验证码识别
│           ├── 01-Foundations/         # HTTP/TLS、浏览器架构/OOPIF/CDP、V8 四级管线、WebIDL DOM/BOM、Wasm 基础
│           ├── 02-Tooling/             # DevTools、Burp、Charles、Fiddler、Wireshark、Playwright、Selenium、AST、V8 工具
│           ├── 03-Basic-Recipes/       # 标准化流程、反反调试、隐身 Proxy Hook、API 签名、算法识别、WebSocket 逆向
│           ├── 04-Advanced-Recipes/    # Webpack/Vite&JSRPC、OB 反混淆、JSVMP、Wasm、Protobuf/gRPC-Web、Canvas/WebGL/WebGPU/Audio/WebRTC/TLS 指纹
│           ├── 05-Case-Studies/        # 电商、社交媒体、金融风控、视频流媒体、新闻聚合、搜索引擎案例
│           ├── 06-Engineering/         # 分布式爬虫、代理池、存储选型、消息队列、Docker 部署、监控与反反爬框架
│           ├── 07-Scripts/             # Hook / AST 反混淆 / 自动化 / 加密特征检测即用脚本库
│           ├── 08-Cheat-Sheets/        # 命令、加密魔数常量、快捷键、正则与 HTTP Header 速查表
│           ├── 09-Templates/           # 爬虫、逆向工程目录、Docker 与 CI/CD 项目脚手架模板
│           ├── 10-Troubleshooting/     # 网络、反爬、JS 调试、工具、数据编码与容器故障排查手册
│           └── 11-Resources/           # 顶会论文与实战靶场全景、精选 GitHub 仓库、学习资料与 FAQ
├── challenges/                         # 逆向实战挑战赛题与靶场
│   └── llm-deobfuscation/              # 四阶段 OLLVM + Anti-Agent 逆向挑战 (含 C 源码与编译好的 .so)
├── android_reversing/                  # Android 实验演练场 (playground/) 与早期 MkDocs 归档
├── web_reversing/                      # Web 早期 MkDocs 归档与辅助脚本
├── scripts/cross-post/                 # Dev.to 技术文章自动同步脚本
├── generate_pdf.py                     # 统一离线 PDF 生成器 (WeasyPrint + 多进程缓存)
├── QUICK_START.md                      # 本地运行、构建与实验快速开始指南
└── CHANGELOG.md                        # 版本演进记录
```

---

## 快速开始

### 1. 本地预览 Hugo 文档主站（推荐）

需要安装 **Hugo Extended**（推荐 `v0.147.7+`）：

```bash
# 拉取主题子模块（首次克隆后执行）
git submodule update --init --recursive

# 启动本地热重载预览服务
cd site
hugo server -D
# 浏览器访问 http://localhost:1313/reverse_engineering/
```

### 2. 体验 LLM 反混淆实战靶场

```bash
cd challenges/llm-deobfuscation
# 反汇编或拖入 IDA / Ghidra 分析 verify_key() 四阶段校验链
objdump -d llm_challenge.so > challenge.asm

# 编译运行验证器测试你还原出的 20 字节密钥
gcc -o test_challenge test_challenge.c -L. -lllm_challenge -Wl,-rpath,.
./test_challenge
```

### 3. 生成离线 PDF 电子书

```bash
pip install mistune weasyprint pillow pyyaml
python generate_pdf.py all -w 8
# 输出至 output/android_reverse_engineering_cookbook.pdf 与 output/web_reverse_engineering_cookbook.pdf
```

详细环境搭建与常见问题排查请参阅 **[QUICK_START.md](./QUICK_START.md)**。

---

## 推荐学习路径

### Android 逆向进阶路线
1. **入门筑基**：`00-Quick-Start`（10 分钟第一次 Hook） → `04-Reference/Foundations`（APK / DEX / Smali / ELF / ART / ARM64 / 版本安全演进）
2. **工具精通**：`02-Tools/Static`（JADX + IDA Pro / Ghidra） → `02-Tools/Dynamic`（Frida → Unidbg → Xposed/LSPosed → KernelSU & eBPF）
3. **攻防实战**：`01-Recipes/Network`（抓包 + 算法还原 + JA3/JA4） → `01-Recipes/Anti-Detection`（反调试 + 设备指纹 + Play Integrity / Key Attestation） → `01-Recipes/Unpacking & Analysis`（脱壳修复 + OLLVM / VMP / LLM 辅助反混淆）
4. **综合落地**：`03-Case-Studies`（8 大真实应用架构剖析） + `challenges/llm-deobfuscation` 靶场实操

### Web 逆向进阶路线
1. **底层认知**：`00-Quick-Start` → `01-Foundations`（HTTP/TLS 握手、事件循环、V8 执行管线、DOM/BOM、Wasm）
2. **工具与基础配方**：`02-Tooling`（DevTools + Burp/Wireshark + Babel AST + V8 `d8`） → `03-Basic-Recipes`（反 `debugger`、Proxy 劫持、动态参数与 WebSocket 追踪）
3. **深水区对抗**：`04-Advanced-Recipes`（OB 控制流还原、JSVMP 插桩日志法、Wasm 静态+动态联调、Canvas/WebRTC/TLS 指纹伪造、HTTP/2 & HTTP/3）
4. **规模化工程**：`05-Case-Studies` → `06-Engineering`（分布式调度、动态代理池、容器化监控） + `07-Scripts` / `09-Templates` 即插即用

---

## 贡献指南

欢迎通过 Issue 或 Pull Request 参与共建：
- **内容修订与补充**：直接编辑 `site/content/` 下对应的 Markdown 文档（全站启用 Hugo 自动路由与链接解析）。
- **新增实战配方或靶场**：在 `site/content/android/`、`site/content/web/` 或 `challenges/` 下提交你的原创分析、脚本或 CrackMe 赛题。
- **问题反馈**：发现断链、代码勘误或过时方案，欢迎随时提交 Issue。

---

## 许可证与免责声明

本项目采用 **[MIT License](./LICENSE)** 开源，所有文档、脚本与靶场代码**仅限合法授权的安全研究、学术交流与防御技术学习使用**。

使用者必须严格遵守所在地法律法规与目标服务条款，严禁将本项目中的任何技术用于未授权测试、数据窃取或破坏计算机信息系统等违法用途。项目作者与贡献者不对任何滥用行为承担责任。

---

**Happy Reversing!**
