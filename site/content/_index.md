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
- **Carbon（Google Antigravity · Gemini 4 Carbon）** 化身"全栈总审校与前沿攻坚架构师"，负责 v2.1–v2.2 全书知识体系的深度查漏补缺、现代逆向核心盲区专题创作、14 篇核心章节零门槛「实战演练场」注入、离线 PDF 引擎升级重制，以及基于 Hugo 生产构建的全站 589 页 / 15,800+ 处内部链接与导航索引零误差核验
- 而我则作为"Agent善后工程师"，结合自己的实战经验，负责全书的顶层架构设计、内容审核、版本管理、关键技术把关

---

## 这本书适合谁？

无论你是**安全研究员**、**渗透测试工程师**、**数据工程师**，还是对底层技术充满好奇的**开发者**，本书都将为你提供从入门到进阶的完整路径。

我们采用"**配方式 + 动手演练场**"的组织结构，每个章节都是一个独立的实战场景，你可以按需阅读，也可以系统学习。书中涵盖了**网络抓包**、**加密分析**、**反检测对抗**、**脱壳修复**、**内核级动态追踪**与**AI 辅助逆向**等核心主题，并配有大量本地可直接运行验证的沙箱与脚本。

我们的目标是：*让你读完每一个配方后，都能立即动手复现与实践*。

---

## 最新更新：基于 Carbon 的深度增补、实战演练与全站核验 (v2.1 – v2.2)

> **🕒 最新更新时间**：`2026-12-24 (UTC+8)` · 在线文档站与双册离线 PDF 电子书均已同步升级至 **v2.2**。

在 **v2.1 – v2.2** 迭代中，我们引入 **Carbon（Google Antigravity · Gemini 4 Carbon）** 对全书进行了系统性审计、前沿专题攻坚、零门槛实战演练场建设与全站构建级核验：

### 1. 新增三大核心技术专题

- **[JADX 静态分析与高级反编译指南](/reverse_engineering/android/02-tools/static/jadx_guide/)** (`T15`)：系统拆解 Dex-to-Java 反编译管线、ZGC 大内存调优、内置反混淆引擎、`jadx-script` Kotlin 自动解密编译期字符串、异常表花指令排障与 JDWP 无源码联调。
- **[AI / LLM 辅助逆向工程与反混淆对抗实战](/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/)** (`R41`)：详解 MCP 逆向架构（GhidraMCP / IDA-MCP）、四维混淆能力评估（`CFF`/`BCF`/`MBA`/`IS`）、Anti-Agent 蜜罐陷阱（伪常量诱导、叙事锚定、ASLR 环境盐）及「D810/符号执行 + Z3 + LLM」人机协同流水线，打通仓库 [`challenges/llm-deobfuscation`](https://github.com/overkazaf/reverse_engineering/tree/master/challenges/llm-deobfuscation) 四关实战靶场。
- **[Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗](/reverse_engineering/android/01-recipes/anti-detection/play_integrity_and_key_attestation/)** (`R42`)：深度剖析 SafetyNet 至 Play Integrity 三级裁决演进、TEE/StrongBox 硬件信任链、X.509 `1.3.6.1.4.1.11129.2.1.17` 扩展取证与 `keystore2` / PIF 攻防原理。

### 2. 新增 14 大零门槛「实战演练场 (Hands-on Labs)」

为了让读者无需寻找外部脆弱目标即可边读边练，我们在 **14 篇核心章节**中内置了自包含靶场、本地模拟网关与一键验证脚本：
- **Android 实战演练场（6 篇）**：[JADX 30 秒自建混淆 DEX 脱混淆与 Frida 联调](/reverse_engineering/android/02-tools/static/jadx_guide/)、[LLM 靶场 Z3 不透明谓词证明与 ASLR 基址排雷](/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/)、[真机导出并纯 Python 逐字节解码 TEE 密钥证明链](/reverse_engineering/android/01-recipes/anti-detection/play_integrity_and_key_attestation/)、[编译实测 `playground/` JNI 与 `ArtMethod` 直接注册](/reverse_engineering/android/01-recipes/native/jni_development/)、[本地搭建 RSA-OAEP + AES-GCM + HMAC 混合加密防重放沙箱](/reverse_engineering/android/03-case-studies/case_study_app_encryption/)、[零依赖本地 TLS 实时握手探针实测 JA4 差异](/reverse_engineering/android/01-recipes/network/ja4_fingerprinting/)。
- **Web 实战演练场（8 篇）**：[DevTools 58 行单文件反 `debugger` 与闭包密钥靶场](/reverse_engineering/web/02-tooling/browser_devtools/)、[Charles 可导入 Rewrite XML 与 Protobuf 解码](/reverse_engineering/web/02-tooling/charles_guide/)、[FiddlerScript 全自动去反调试与解密落盘](/reverse_engineering/web/02-tooling/fiddler_guide/)、[Playwright + FastAPI 高并发 JSVMP 签名 RPC 服务](/reverse_engineering/web/02-tooling/puppeteer_playwright/)、[防 `toString` 隐身 Hook 与 `watchEnv` 自动补环境代理](/reverse_engineering/web/03-basic-recipes/hooking_techniques/)、[零编译器运行内嵌 173B Wasm 签名模块与内存检视](/reverse_engineering/web/01-foundations/webassembly_basics/)、[动态加密 Cookie 与 IndexedDB 指纹雷达](/reverse_engineering/web/01-foundations/cookie_and_storage/)、[30 行 Node/Python 本地透明跨域反代](/reverse_engineering/web/01-foundations/cors_and_same_origin_policy/)。

### 3. 系统补齐的三大历史短板

- **知识体系盲区补齐**：填补"全站 31 处提及 JADX 却无静态反编译专章"、"缺少 Android 13–15 TEE 硬件密钥证明对抗"、"缺少 AI 逆向理论与靶场闭环"三大知识断层。
- **8 篇早期提纲式薄弱章节实战化重构**：深度扩充 Android 侧 [环境配置 (含 Android 14/15 APEX 系统证书挂载)](/reverse_engineering/android/00-quick-start/setup/)、[关于本书](/reverse_engineering/android/00-quick-start/intro/)、[JA3 指纹提取与 curl_cffi/uTLS 伪造](/reverse_engineering/android/01-recipes/network/ja3_fingerprinting/)、[消息队列签名 RPC 削峰与死信退避](/reverse_engineering/android/04-reference/engineering/message_queues/)，以及 Web 侧 [Wireshark & tshark SSLKEYLOGFILE/QUIC 解密](/reverse_engineering/web/02-tooling/wireshark_guide/)、[V8 Ignition 字节码与堆快照寻宝](/reverse_engineering/web/02-tooling/v8_tools/)、[Burp 上游 uTLS 代理链与 Montoya 自动重签](/reverse_engineering/web/02-tooling/burp_suite_guide/)、[Selenium 四层检测与 CDP Runtime.enable 侧信道绕过](/reverse_engineering/web/02-tooling/selenium_guide/)。
- **全站路由断链清零与双册离线 PDF 全量重制**：新增 Hugo 自定义 `render-link` 解析引擎将 **1,427 处 HTML 断链清零至 0 处**（全站 15,800+ 内部链接实测 **0 断链**），补齐 [Web 手册](/reverse_engineering/web/) 8 大空白栏目 `_index.md` 及 [Android 总索引](/reverse_engineering/android/) `Native` 分类与 [`numbering` v2.2 编号体系](/reverse_engineering/android/05-appendix/numbering/)，并直连最新 Hugo 内容源重新生成双册完整 PDF。

---

## 两本实战手册 + 一个实战靶场

### [Android 逆向工程 Cookbook](/reverse_engineering/android/)

从入门到精通的 Android 逆向与安全分析实战手册（**107 篇深度文档 · PDF 全量 108 章节**）。

**核心内容：**
- **工具与内核原理**：Frida、Xposed/LSPosed、Unidbg、KernelSU、eBPF、JADX、IDA Pro、Ghidra
- **实战配方 (42 篇)**：脱壳修复、OLLVM/VMP 反混淆、AI/LLM 辅助逆向、Play Integrity & Key Attestation、TLS/JA3/JA4 指纹
- **案例研究 (8 篇)**：音乐 App、视频 DRM、社交风控、加密协议、Unity 游戏、Flutter 应用、恶意木马分析
- **系统参考体系**：DEX/Smali/ELF/ART/Binder/SELinux/Boot & GKI、Android 4.4–15 安全演进、AOSP 改机与风控 SDK

[进入 Android 手册 →](/reverse_engineering/android/) | [下载最新 PDF v2.2 (7.4 MB)](/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf)

---

### [Web 逆向工程 Cookbook](/reverse_engineering/web/)

从入门到精通的 Web 逆向与数据采集实战手册（**78 篇深度文档 · PDF 全量 80 章节**）。

**核心内容：**
- **底层与工具链**：浏览器多进程与 V8 字节码、DevTools、Burp Suite、Wireshark、Playwright、Babel AST
- **实战配方**：JS OB 反混淆、JSVMP 虚拟机保护、WebAssembly 逆向、浏览器/Canvas/WebRTC/TLS 指纹、HTTP/2 & HTTP/3
- **案例研究**：电商、社交媒体、金融高风控、视频流媒体、新闻聚合与搜索引擎平台
- **工程实践与脚手架**：分布式爬虫、动态代理池、消息队列、Docker 部署、监控告警、即用脚本库与故障排查手册

[进入 Web 手册 →](/reverse_engineering/web/) | [下载最新 PDF v2.2 (4.2 MB)](/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf)

---

### [AI 反混淆实战挑战靶场 (LLM Deobfuscation Challenge)](/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/)

读完理论，来试试真刀真枪的对抗！仓库内置 [`challenges/llm-deobfuscation`](https://github.com/overkazaf/reverse_engineering/tree/master/challenges/llm-deobfuscation) 四阶段链式 `verify_key()` 逆向挑战：

- **FLAG 1 (`CFF`)**：8 状态控制流平坦化恢复
- **FLAG 2 (`BCF + MBA`)**：不透明谓词剥离与混合布尔算术化简
- **FLAG 3 (`IS + CFF + BCF`)**：多维叠加高强度 OLLVM 复合混淆突破
- **FLAG 4 (`Anti-Agent Trap`)**：专门针对纯 AI Agent 设计的蜜罐伪常量、叙事锚定与环境盐陷阱

[阅读 AI 辅助反混淆专题 →](/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/) | [获取靶场二进制与源码 →](https://github.com/overkazaf/reverse_engineering/tree/master/challenges/llm-deobfuscation)

---

## PDF 离线下载（v2.2 最新重制版）

为方便离线阅读和打印，我们提供基于最新 Hugo 主站内容全量重制的 PDF 电子书：

| 手册 | 版本与章节数 | 大小 | 最后更新时间 | 下载链接 |
|------|------------|------|------------|----------|
| **Android 逆向工程 Cookbook** | `v2.2`（108 章节） | **7.43 MB** | `2026-12-24 (UTC+8)` | [点击下载](/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf) |
| **Web 逆向工程 Cookbook** | `v2.2`（80 章节） | **4.18 MB** | `2026-12-24 (UTC+8)` | [点击下载](/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf) |

> 可随时在仓库根目录执行 `python generate_pdf.py all --no-cache -w 8` 本地一键重新构建并同步至 `output/` 与 `site/static/pdf/`。

---

## 推荐学习路径

### Android 逆向

| 角色 | 推荐路径 |
|------|----------|
| **新手入门** | 快速入门(`Q01-Q03`) → 基础知识(`F01-F16`) → 工具指南(`T01-T15`) → 入门配方(`R01-R08`) |
| **安全研究员** | 反检测(`R14-R18, R42`) → 脱壳修复(`R09-R13`) → 高级反混淆与 AI 逆向(`R19-R22, R36-R41`) → 案例分析(`C01-C08`) |
| **数据工程师** | 网络与指纹(`R02, R11, R23-R25`) → 自动化采集(`R28-R35, R40`) → 工程实践(`E01-E10`) |

### Web 逆向

| 角色 | 推荐路径 |
|------|----------|
| **新手入门** | 快速入门 → 基础知识 → 工具指南 → 基础配方 |
| **安全研究员** | 进阶配方(OB/JSVMP/Wasm/指纹) → 案例分析 → 问题排查 |
| **数据工程师** | 基础配方 → 工程实践 → 脚本集合 → 项目模板 |

---

## 联系作者

- **Author**: +5
- **Email**: overkazaf@gmail.com
- **WeChat**: `_0xAF_`
- **GitHub**: [overkazaf/reverse_engineering](https://github.com/overkazaf/reverse_engineering)

---

> *本站内容定期更新，支持全文搜索。如有问题或建议，欢迎提交 Issue 或 PR。*
