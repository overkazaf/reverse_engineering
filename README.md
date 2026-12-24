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

本项目目前已收录 **185+ 篇** 深度技术文档与实战配方，并提供配套实验工程与逆向挑战赛题：

| 模块 | 路径 | 规模 | 核心内容 |
|------|------|------|----------|
| **Android 逆向工程 Cookbook** | [`site/content/android/`](./site/content/android/) | **107 篇** | Frida / Xposed / Unidbg / eBPF / KernelSU / JADX / IDA / Ghidra、脱壳修复、OLLVM & VMP 反混淆、Play Integrity & Key Attestation、TLS/JA3/JA4 指纹、AI 辅助反混淆、8 大行业实战案例 |
| **Web 逆向工程 Cookbook** | [`site/content/web/`](./site/content/web/) | **78 篇** | 浏览器底层与 V8 字节码、DevTools / Burp / Wireshark / AST、JS OB 反混淆、JSVMP 与 WebAssembly 逆向、Canvas/WebRTC/TLS 指纹对抗、验证码与风控分析、分布式采集工程体系 |
| **AI 逆向挑战靶场 (Challenges)** | [`challenges/`](./challenges/) | 4 关实战 | [`llm-deobfuscation`](./challenges/llm-deobfuscation/)：基于学术前沿的四阶段 `verify_key()` 混淆链（CFF → BCF+MBA → IS+CFF+BCF → Anti-Agent 蜜罐陷阱），检验人机协同逆向边界 |
| **Native & 风控演练场 (Playground)** | [`android_reversing/playground/`](./android_reversing/playground/) | 2 套工程 | JNI 动态注册演练工程与企业级风控 SDK 原型（含 ArtMethod 直接注册、Native 层环境检测与 CMake 构建体系） |

---

## 🤖 人机协作与最新更新（基于 Carbon 深度增补、实战演练与全站核验 · v2.2）

> **🕒 最新更新时间**：`2026-12-24 (UTC+8)` · 在线站点与双册离线 PDF 电子书均已同步重新生成至 **v2.2**。

本项目是**人类安全研究者与多代前沿大模型 Agent 深度协同演进**的工程实践样本，形成了清晰的分工谱系：

| 协作角色 | 模型 / 主体 | 核心职责与贡献 |
|----------|-------------|----------------|
| **顶层架构与把关** | 人类主理人 **`+5`** (`overkazaf`) | 知识体系顶层设计、真实攻防场景提炼、靶场命题与实战质量把关 |
| **文献与知识调研** | **Gemini Pro 3.0** | 学术前沿文献梳理、底层安全机制演进脉络与跨领域参考资料调研 |
| **代码与工程构建** | **Claude Code Opus 4.5** | 全站 Hugo 工程迁移、自动化流水线、PDF 构建引擎与靶场代码开发 |
| **全仓深补、演练场与核验 (v2.1–v2.2)** | **Carbon（Google Antigravity · Gemini 4 Carbon）** | **全仓深度查漏补缺、3 大前沿专章创作、14 篇端到端「实战演练场」注入、PDF 引擎直连重制与全站 15,800+ 链接零断链核验** |

### 1. 新增三大核心章节清单

| 新增章节 | 文件路径 | 核心看点 |
|----------|----------|----------|
| **《JADX 静态分析与高级反编译指南》** | [`site/content/android/02-Tools/Static/jadx_guide.md`](./site/content/android/02-Tools/Static/jadx_guide.md) | 反混淆引擎调优、`jadx-script` Kotlin 自动化解密、30 秒自建混淆 DEX 演练场与 JDWP 联调 |
| **《AI / LLM 辅助逆向工程与反混淆对抗实战》** | [`site/content/android/01-Recipes/Analysis/llm_assisted_deobfuscation.md`](./site/content/android/01-Recipes/Analysis/llm_assisted_deobfuscation.md) | Ghidra/IDA MCP 工具链、四维混淆边界、Anti-Agent 蜜罐反制、Z3 求解模板与 ASLR 动态基址实验，打通 [`challenges/llm-deobfuscation`](./challenges/llm-deobfuscation/) 靶场 |
| **《Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗》** | [`site/content/android/01-Recipes/Anti-Detection/play_integrity_and_key_attestation.md`](./site/content/android/01-Recipes/Anti-Detection/play_integrity_and_key_attestation.md) | TEE / StrongBox 硬件信任根、Frida 一键导出证书链 + 纯 Python ASN.1 DER 逐字段解码器演练场与攻防边界 |

### 2. 补齐的四大核心短板（v2.1 – v2.2）

- **知识盲区短板**：补齐 Android 静态反编译核心工具 **JADX** 长期缺位（修复站内 3 处既有悬空引用）、填补 Android 13–15 硬件级 **TEE Key Attestation** 设备完整性风控空白，并建立 **LLM 辅助反混淆**理论章节与四阶段实战靶场的双向闭环衔接。
- **动手操作性短板（14 篇核心章节注入零门槛「实战演练场 Hands-on Labs」）**：不再只讲抽象原理，读者无需寻找外部脆弱目标即可直接在本地跑通自包含靶场与校验脚本——涵盖 Android 侧 6 篇（`jadx_guide`、`llm_assisted_deobfuscation`、`play_integrity_and_key_attestation`、`jni_development` 对接 `playground/`、`case_study_app_encryption` 混合加密防重放沙箱、`ja4_fingerprinting` 本地实时 TLS 握手探针）与 Web 侧 8 篇（`browser_devtools` 单文件反 `debugger` 靶场、`charles_guide` 可导入 Rewrite XML、`fiddler_guide` 自动去反调试脚本、`puppeteer_playwright` FastAPI+JSVMP 签名 RPC 服务、`hooking_techniques` 防 `toString` 隐身 Hook 与 `watchEnv` 补环境代理、`webassembly_basics` 内嵌已编译 Wasm 实操、`cookie_and_storage` IndexedDB 雷达、`cors_and_same_origin_policy` 30 行透明反代）。
- **存量薄弱章节短板（8 篇提纲式短文扩充为实战长文）**：全面重构扩充 `intro.md`、`setup.md`（Android 14/15 Conscrypt APEX 系统根证书挂载）、`ja3_fingerprinting.md`（`curl_cffi` / Go `uTLS`）、`Engineering/message_queues.md`（签名 RPC 削峰与死信退避）、`wireshark_guide.md`、`v8_tools.md`（Ignition 字节码与堆快照）、`burp_suite_guide.md`（上游 uTLS 代理链与 Montoya 自动重签）、`selenium_guide.md`（CDP `Runtime.enable` 侧信道绕过）。
- **工程路由、索引与离线 PDF 同步短板**：新增 Hugo [`render-link.html`](./site/layouts/_default/_markup/render-link.html) 智能链接解析钩子将渲染后站内 HTML 断链从 **1,427 处清零至 0 处**（覆盖 **589 页**、**15,800+ 条**内部链接）；补齐 Web 8 个空白栏目 `_index.md` 与 Android `Native` 分类；升级 [`generate_pdf.py`](./generate_pdf.py) 直连 `site/content/` 全量重新生成 **Android (108 章节) & Web (80 章节) v2.2 离线 PDF**。

---

## 核心特色与前沿专题

- **配方式（Recipe-Driven）组织**：拒绝枯燥的概念堆砌，每篇配方围绕“场景痛点 → 原理拆解 → 实战代码 → 策略总结”闭环展开。
- **紧跟内核与现代攻防前沿**：
  - **内核级隐蔽追踪**：深入讲解 **eBPF**（uprobe/kprobe 无痕追踪 SSL 明文与系统调用）、**KernelSU** 与 **Boot Image / GKI 2.0** 架构。
  - **现代设备完整性对抗**：系统剖析 Android 4.4–15 安全演进、**Play Integrity API** 与硬件 **Key Attestation (TEE/StrongBox)** 信任链。
  - **高强度编译器混淆还原**：涵盖花指令消除、**OLLVM**（CFF/BCF/SUB/MBA）符号执行与 AST/IR 还原、Native VMP 与 **JSVMP** 插桩追踪。
  - **AI / LLM 辅助逆向与反制**：结合 MCP 自动化工具链（GhidraMCP / IDA MCP / REA）与仓库内置的 [`challenges/llm-deobfuscation`](./challenges/llm-deobfuscation/) 靶场，实测大模型反混淆能力边界与 Anti-Agent 蜜罐对抗。
- **从单点破解到工程化落地**：涵盖群控 vs API 逆向技术选型、动态拨号代理池、Kafka/RabbitMQ/Redis 消息队列削峰、Docker/K8s 部署与监控告警。

---

## 目录结构

项目已完成向 **Hugo (FixIt 主题)** 的统一迁移，`site/content/` 为当前在线文档唯一主干源（`android_reversing/` 与 `web_reversing/` 保留历史 MkDocs 归档、PDF 构建配置及 `playground/` 实验源码）：

```text
reverse_engineering/
├── site/                               # Hugo 在线文档主站 (唯一活跃内容源)
│   ├── hugo.toml                       # Hugo & FixIt 主题配置
│   ├── layouts/                        # 自定义模板与 Markdown 链接解析钩子
│   ├── static/pdf/                     # 发布的离线 PDF 电子书
│   └── content/
│       ├── android/                    # Android 逆向工程 Cookbook (107 篇)
│       │   ├── 00-Quick-Start/         # 10 分钟快速上手、环境搭建
│       │   ├── 01-Recipes/             # 核心实战配方 (Analysis / Anti-Detection / Unpacking / Network / Native / Scripts / Automation)
│       │   ├── 02-Tools/               # 工具与底层原理 (Dynamic: Frida/Xposed/Unidbg/KernelSU/eBPF; Static: JADX/IDA/Ghidra/r2)
│       │   ├── 03-Case-Studies/        # 8 大综合实战案例 (音乐/视频DRM/社交风控/加密协议/Flutter/Unity/反分析/木马)
│       │   ├── 04-Reference/           # 参考体系 (Foundations 基础 / Advanced 系统与混淆高阶 / Engineering 大数据与工程化)
│       │   └── 05-Appendix/            # 开源项目、学习资源、CTF 平台、术语表与配方编号系统
│       └── web/                        # Web 逆向工程 Cookbook (78 篇)
│           ├── 00-Quick-Start/         # 第一个 JS Hook、API 参数解密、简单验证码突破
│           ├── 01-Foundations/         # HTTP/TLS、浏览器架构、JS 执行机制、DOM/BOM、Wasm 基础
│           ├── 02-Tooling/             # DevTools、Burp、Charles、Fiddler、Wireshark、Playwright、Selenium、AST、V8 工具
│           ├── 03-Basic-Recipes/       # 标准化流程、反反调试、Proxy Hook、API 签名、算法识别、WebSocket 逆向
│           ├── 04-Advanced-Recipes/    # OB 反混淆、JSVMP、Wasm 逆向、浏览器/Canvas/WebRTC/TLS 指纹、HTTP2/3、CSP 与前端加固
│           ├── 05-Case-Studies/        # 电商、社交媒体、金融风控、视频流媒体、新闻聚合、搜索引擎案例
│           ├── 06-Engineering/         # 分布式爬虫、代理池、存储选型、消息队列、Docker 部署、监控与反反爬框架
│           ├── 07-Scripts/             # Hook / AST 反混淆 / 自动化 / 加密特征检测即用脚本库
│           ├── 08-Cheat-Sheets/        # 命令、加密魔数常量、快捷键、正则与 HTTP Header 速查表
│           ├── 09-Templates/           # 爬虫、逆向工程目录、Docker 与 CI/CD 项目脚手架模板
│           ├── 10-Troubleshooting/     # 网络、反爬、JS 调试、工具、数据编码与容器故障排查手册
│           └── 11-Resources/           # 精选 GitHub 仓库、学习资料与 FAQ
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
