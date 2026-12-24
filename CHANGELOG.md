# Changelog

本项目的所有重要更改都将记录在此文件中。

格式基于 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.0.0/)，
本项目遵循 [语义化版本](https://semver.org/lang/zh-CN/)。

## [2.3.0] - 2026-12-24

> **更新时间**：`2026-12-24 (UTC+8)` · 基于 **Carbon（Google Antigravity · Gemini 4 Carbon）** 完成第三轮多并发深度查漏补缺、8 大新专章创作、底层基础扩充、顶会论文/频道/靶场全景建设及历史文献讹误彻底清零。

### Added - 新增
- **新增 8 大前沿核心技术与学术导航专章（全仓正式文章扩充至 193 篇 / PDF 合集 196 章节）**：
  - **Android 新增 4 篇**：
    - `R43` `01-Recipes/Network/protobuf_and_grpc_reversing.md`（Protobuf Wire 编码拆解、gRPC 帧解包、Frida `DescriptorPool` 内存提取 `.proto` 与零依赖自动 Schema 推导实验）。
    - `R44` `01-Recipes/Network/whitebox_crypto_and_dfa.md`（Chow 白盒 AES/SM4 查表原理、Unidbg/QBDI 侧信道 DCA，以及纯 Python 查表式 WB-AES 第 9 轮 DFA 差分故障密钥还原演练场）。
    - `C09` `03-Case-Studies/case_react_native_and_kmp.md`（React Native Hermes HBC 字节码结构与反编译、SHA-1 补丁校验、JSI/TurboModules Hook 与 Kotlin 协程/KMP 跨端还原）。
    - `X06` `05-Appendix/academic_papers_and_channels.md`（27+ 篇 100% 核验通过的 IEEE S&P / USENIX Security / ACM CCS / CHES 顶会论文精读、YouTube/B站硬核频道与 `ost2.fyi` / `pwn.college` 等研究站点导航）。
  - **Web 新增 4 篇**：
    - `R21` `04-Advanced-Recipes/webpack_and_bundler_reversing.md`（Webpack 4/5 与 Vite 模块加载劫持、`webpackChunk.push` 寄生夺取 `__webpack_require__`、动态最小依赖图打包与 WebSocket JSRPC 注入）。
    - `R22` `04-Advanced-Recipes/protobuf_and_grpc_web_reversing.md`（前端 `protobufjs` 描述符提取、gRPC-Web Data/Trailer 帧编解码、MsgPack 与 SSE / Fetch `ReadableStream` 流式拦截）。
    - `R23` `04-Advanced-Recipes/webgl_audio_and_hardware_fingerprinting.md`（WebGL/WebGPU 渲染栈、OfflineAudioContext 浮点指纹、Client Hints 与 CreepJS/BotD 伪造一致性测谎对抗实验）。
    - `X04` `11-Resources/academic_papers_and_channels.md`（Google CASCADE、JsDeObsBench、ByteDefender、AmIUnique、The Parrot Is Dead 等 20+ 篇权威论文精读，以及 Scrape.Center、猿人学、CreepJS、AST Explorer 等靶场与频道大全）。

### Changed - 深度扩充与生态更新
- **4 篇底层原理与大数据章节重磅扩充（均配套可运行演练脚本）**：
  - `web/01-Foundations/javascript_execution_mechanism.md`（补充 V8 Ignition->Sparkplug->Maglev->TurboFan 四级管线、闭包堆槽、全构造函数链动态代码拦截与 Node 22 真实字节码透视实验）。
  - `web/01-Foundations/dom_and_bom.md`（补充 WebIDL 原型链契约、`Illegal invocation` 品牌校验、`document.all` 特例、Closed Shadow DOM 破壁与 7 项补环境测谎对抗实验）。
  - `web/01-Foundations/browser_architecture.md`（补充 OOPIF 跨进程隔离、Network Service/BoringSSL 隔离边界、CDP `Runtime.enable` 侧信道与 Isolated World 原理实验）。
  - `android/04-Reference/Engineering/Data-Analysis/data_warehousing_and_processing.md`（补充 ODS-ADS 四层风控/采集数仓、Apache Iceberg/Paimon 湖仓一体与 ClickHouse/DuckDB 实时列式 OLAP 流水线沙箱）。
- **开源项目生态扩充 (`github_projects.md`)**：双端新增 `unidbg`、`KernelSU`、`APatch`、`ZygiskNext`、`eCapture`、`stackplz`、`blutter`、`hermes-dec`、`GhidraMCP`、`ida-pro-mcp`、`SideChannelMarvels`、`curl_cffi`、`uTLS`、`nodriver`、`camoufox`、`fingerprint-suite`、`wakaru` 等 30+ 个 2024–2026 前沿开源项目。

### Fixed - 勘误与文献清洗
- **彻底清零历史讹误 arXiv 引用**：对 `android/05-Appendix/learning_resources.md` 与 `android/01-Recipes/Anti-Detection/mobile_app_sec_and_anti_bot.md` 中早期脚本误植的 60+ 条跨学科错误 arXiv 链接进行全量清除，100% 替换为经核验的真实安全顶会文献。
- 修复 `android/05-Appendix/github_projects.md` 中 `ghidra` 与 `retdec` 合并错行的 Markdown 表格排版缺陷及失效教程链接。

---

## [2.2.0] - 2026-12-24

> **更新时间**：`2026-12-24 09:10 (UTC+8)` · 基于 **Carbon（Google Antigravity · Gemini 4 Carbon）** 完成第二轮实战化深耕与全量离线 PDF 重制。

### Added - 新增
- **14 篇核心章节增补零门槛可复现「实战演练场 (Hands-on Labs)」**：
  - **Android 演练场（6 篇）**：`jadx_guide.md`（本地 30 秒生成混淆 DEX + `jadx-script` AST 解密 + Frida `app_process64` 联调）、`llm_assisted_deobfuscation.md`（Z3 不透明谓词恒真证明、多阶段联立求解与 `setarch -R` ASLR 动态基址排雷）、`play_integrity_and_key_attestation.md`（Frida 主动触发证明 + 纯 Python 高标签号 ASN.1 DER 解码器）、`jni_development.md`（仓库 `playground/jni` 与 `risk-control-sdk` `ArtMethod` 直接注册编译实测）、`case_study_app_encryption.md`（单文件 RSA-OAEP + AES-128-GCM + HMAC-SHA256 防重放网关沙箱）、`ja4_fingerprinting.md`（零依赖本地 TLS `ClientHello` 实时探针对比 `curl` vs `urllib`）。
  - **Web 演练场（8 篇）**：`browser_devtools.md`（58 行单文件反无限 `debugger` + 闭包密钥靶场）、`charles_guide.md`（可导入 Rewrite XML + `protoc --decode_raw` 流水线）、`fiddler_guide.md`（JScript.NET `CustomRules.js` 自动去反调试与 JSON 落盘）、`puppeteer_playwright.md`（Playwright + FastAPI 多页池化 JSVMP 签名 RPC 服务）、`hooking_techniques.md`（`WeakMap` 防 `toString` 隐身 Hook + `watchEnv` ES6 Proxy 补环境吐日志器 + 单文件靶场）、`webassembly_basics.md`（内嵌 173 字节已编译 Wasm 签名模块零配置实操）、`cookie_and_storage.md`（Cookie 条件断点与 `IndexedDB` 指纹雷达）、`cors_and_same_origin_policy.md`（Node.js / Python `aiohttp` 本地透明跨域反代）。

### Changed - 变更与重构建
- **升级统一 PDF 生成引擎 (`generate_pdf.py` & `android_reversing/mkdocs.yml`) 并全量重生成双册 PDF**：
  - 将 PDF 内容源从旧归档目录直连切换至最新 Hugo 主干 `site/content/`（剥离 YAML Frontmatter、兼容 Hugo `ref` 短代码与 GFM 表格插件，适配 Linux Noto Sans CJK 中文排版）。
  - Android PDF 章节从旧版 92 篇扩充至全量 **108 章节**（收录全部 eBPF、KernelSU、GKI、版本安全演进、JADX、Play Integrity、LLM 反混淆与新增实战演练场），Web PDF 收录全量 **80 章节**，封面与页脚写入精确更新时间 `2026-12-24 (UTC+8)` 并自动同步至 `output/` 与 `site/static/pdf/`。

---

## [2.1.0] - 2026-12-23

> **版本亮点**：本版本的全仓深度查漏补缺、前沿核心章节增补、8 篇存量薄弱章节实战化重构，以及 Hugo 全站 **589 页构建产物 / 15,500+ 条内部链接零断链（0 Broken Links）** 工程级核验，均基于 **Carbon（Google Antigravity · Gemini 4 Carbon）** 协同完成。

### Added - 新增
- **Android 静态分析与现代攻防核心章节**：
  - 新增《JADX 静态分析与高级反编译指南》（`site/content/android/02-Tools/Static/jadx_guide.md`），涵盖反混淆引擎、`jadx-script` 自动化、畸形 DEX 排障与 JDWP 联调，修复站内多处既有引用。
  - 新增《AI / LLM 辅助逆向工程与反混淆对抗实战》（`site/content/android/01-Recipes/Analysis/llm_assisted_deobfuscation.md`），系统剖析 MCP 逆向工具链、四维混淆能力边界与 Anti-Agent 蜜罐对抗，并打通 `challenges/llm-deobfuscation` 靶场。
  - 新增《Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗》（`site/content/android/01-Recipes/Anti-Detection/play_integrity_and_key_attestation.md`），填补 TEE/StrongBox X.509 密钥证明与现代设备完整性检测空白。
- **Hugo 内部链接智能解析钩子**：
  - 新增 `site/layouts/_default/_markup/render-link.html`，通过 `.Page.GetPage` 与 `relURL` 自动将站内 `.md` 交叉引用、相对页面路径与静态资源解析为规范化永久链接，消除跨层级与分页 404 问题。
- **子工程导航与全套 Web 栏目索引**：
  - 新增 `android_reversing/README.md`，明确 `playground/` 实验演练工程与 `site/content/android/` 主站关系。
  - 补全 Web 手册全部 8 个空白章节 `_index.md`（`01-Foundations` ~ `07-Scripts`、`11-Resources`）的体系导读与文章导航列表。

### Changed - 变更与深度补强
- **全面更新项目入口文档**：重写根目录 `README.md`、`QUICK_START.md`、`web_reversing/README.md` 与 Hugo 首页 `site/content/_index.md`，同步最新 185+ 篇文章架构、靶场指引与配方编号系统 v2.1（`numbering.md`）。
- **深度扩充 8 篇薄弱存量章节**：
  - Android：扩充 `intro.md`、`setup.md`（补充 Android 14+ APEX 系统证书注入与现代 Root 方案对比）、`ja3_fingerprinting.md`（补充 GREASE 处理、提取代码与 `curl_cffi`/uTLS 伪造实战）、`Engineering/message_queues.md`（补充签名 RPC 与采集调度生产级实现）。
  - Web：扩充 `wireshark_guide.md`（补充 BoringSSL KeyLog 提取、QUIC 解密与 `tshark` 自动化）、`v8_tools.md`（补充 Ignition 字节码指令集解读与 Heap Snapshot 密钥提取）、`burp_suite_guide.md`（补充上游 TLS 指纹代理链与 Montoya API 自动签名）、`selenium_guide.md`（补充 CDP `Runtime.enable` 检测原理、BiDi 拦截与无 WebDriver 替代方案）。

### Fixed - 修复
- 修复 `site/content/android/_index.md` 遗漏 `Native` 分类及 `Foundations` / `Advanced` / `Appendix` 共 9 篇核心文章的导航缺失问题。
- 修复 Android 与 Web 各章节 `_index.md` 及正文中的全部失效链接、指向自身的相对链接、残余 `TODO` 占位符、失效图片引用与伪代码误解析链接。
- 修正 `scripts/cross-post/devto.py` 顶部 CLI 子命令用法说明与 `web/10-Troubleshooting/_index.md` 中的占位仓库链接。

---

## [2.0.0] - 2026-10-15

### Added - 新增
- **LLM 反混淆实战挑战靶场**（`challenges/llm-deobfuscation/`）：基于四阶段链式 `verify_key()` 的 OLLVM（CFF / BCF+MBA / IS+CFF+BCF）与 Anti-Agent 蜜罐逆向挑战赛题及编译产物 `llm_challenge.so`。
- **内核与系统安全重磅专题**：
  - 新增 eBPF 系列 4 篇章节（`ebpf_guide`、`ebpf_internals`、`ebpf_android_reversing`、`ebpf_scripts`）。
  - 新增 KernelSU 系列（`kernelsu_guide`、`kernelsu_internals`）与 `boot_image_and_gki` 启动镜像/GKI 详解。
  - 新增 `android_version_security_evolution`（Android 4.4 至 Android 15 安全机制演进全景）。
  - 新增 `junk_code_and_ollvm_obfuscation` 并大幅扩充 `ollvm_deobfuscation` 与 `so_obfuscation_deobfuscation`。
- **自动化分发与导航增强**：
  - 新增 Hugo + FixIt 全站架构（`site/`）与 GitHub Pages 自动部署流水线（`.github/workflows/hugo.yml`）。
  - 新增 Dev.to 文章自动同步脚本与工作流（`scripts/cross-post/devto.py`、`.github/workflows/cross-post.yml`）。
  - 为全部案例研究与核心配方补充结构化「策略总结（Strategy Summary）」与 Android 18 个栏目 `_index.md` 导读。

### Changed - 变更
- 将 Android 与 Web 双手册统一迁移整合至 `site/content/` Hugo 内容体系，采用场景驱动的 Cookbook 配方式目录结构。

---

## [1.0.0] - 2025-12-20

### Added - 新增
- 初始化 Android 逆向工程与 Web 逆向工程双子项目知识库（MkDocs 版本）。
- 完成基础原理、主流工具指南、常见实战技术、分布式工程实践与首批行业案例分析。
- 提供基于 WeasyPrint 的统一离线 PDF 电子书生成脚本 `generate_pdf.py` 及 JNI / 风控 SDK `playground/` 实验代码。

---

## 版本说明

- **Major (主版本号)**: 架构升级或目录组织重大重构
- **Minor (次版本号)**: 新增专题章节、靶场模块或核心特性
- **Patch (修订号)**: 勘误修复、断链清理与细节优化
