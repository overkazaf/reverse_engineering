# 快速开始指南 (Quick Start Guide)

## 项目概览

本项目采用 **Hugo + FixIt 主题** 构建统一在线逆向知识库，并配套离线 PDF 生成器与实战靶场：

| 模块 | 目录位置 | 规模 | 说明 |
|------|----------|------|------|
| **在线文档主站 (Hugo)** | `site/` | 193 篇正文 | 包含 Android 与 Web 全部最新章节，支持全文检索、Mermaid 图表与 KaTeX 公式 |
| **Android 逆向工程 Cookbook** | `site/content/android/` | 111 篇 | 6 大章节：快速入门、实战配方(44)、工具指南(15)、案例研究(9)、参考资料(34)、附录与顶会论文(6) |
| **Web 逆向工程 Cookbook** | `site/content/web/` | 82 篇 | 12 大章节：快速入门、基础原理、工具、基础/进阶配方(23)、案例、工程化、脚本、速查表、模板、排障、顶会论文与靶场资源 |
| **AI 反混淆挑战靶场** | `challenges/llm-deobfuscation/` | 4 阶段挑战 | 含混淆 `.so` 二进制、C 源码与本地校验器，实测 OLLVM + Anti-Agent 攻防 |
| **Android 实验演练工程** | `android_reversing/playground/` | 2 套工程 | `jni/` 基础演练与 `risk-control-sdk/` 风控 SDK 编译实战 |

> **在线直接阅读**：无需本地安装任何环境，可直接访问 **[https://overkazaf.github.io/reverse_engineering/](https://overkazaf.github.io/reverse_engineering/)**。
>
> **v2.3 站点与离线 PDF 状态（Carbon 核验 · 最后更新 `2026-12-24 UTC+8`）**：当前 Hugo 主站与双册离线 PDF 已基于 **Carbon（Google Antigravity · Gemini 4 Carbon）** 完成第三轮多并发深度增补、文献核验与全量重制——共收录 **193 篇**正式技术文章（Android 111 篇 / PDF 112 章节 + Web 82 篇 / PDF 84 章节，其中 24+ 篇核心章节内置零门槛可运行「实战演练场」，并配备双端顶会论文、学习频道与练习靶场全景导读），全站 **16,500+ 条**内部链接 **0 断链**。

---

## 1. 本地启动 Hugo 文档主站（推荐）

所有最新章节（如 eBPF、KernelSU、Boot Image/GKI、OLLVM 深度反混淆、Android 版本安全演进、Play Integrity & Key Attestation、JADX 指南、AI 辅助反混淆等）均维护在 `site/content/` 下。

### 安装 Hugo Extended

必须安装 **Hugo Extended** 版本（支持 SCSS 编译，CI 使用版本为 `v0.147.7`）：

```bash
# macOS (Homebrew)
brew install hugo

# Ubuntu / Debian (下载官方 Extended deb 包)
HUGO_VERSION=0.147.7
wget https://github.com/gohugoio/hugo/releases/download/v${HUGO_VERSION}/hugo_extended_${HUGO_VERSION}_linux-amd64.deb
sudo dpkg -i hugo_extended_${HUGO_VERSION}_linux-amd64.deb

# Windows (Scoop / Winget)
winget install Hugo.Hugo.Extended
```

### 初始化主题并启动预览

```bash
# 1. 初始化 FixIt 主题 Git 子模块
git submodule update --init --recursive

# 2. 进入站点目录启动开发服务器
cd site
hugo server -D

# 3. 浏览器访问
# http://localhost:1313/reverse_engineering/
```

### 构建生产环境静态站点

```bash
cd site
hugo --gc --minify
# 构建产物输出在 site/public/ 目录
```

---

## 2. 运行实战靶场与演练工程

### LLM 反混淆挑战靶场 (`challenges/llm-deobfuscation`)

```bash
cd challenges/llm-deobfuscation

# 查看规则说明
cat README.md

# 导出反汇编（或使用 IDA Pro / Ghidra 打开 llm_challenge.so）
objdump -d llm_challenge.so > challenge.asm

# 编译并运行测试程序验证你的 20 字节输入
gcc -o test_challenge test_challenge.c -L. -lllm_challenge -Wl,-rpath,.
./test_challenge
```

### 风控 SDK 原型演练 (`android_reversing/playground/risk-control-sdk`)

```bash
cd android_reversing/playground/risk-control-sdk
mkdir -p build && cd build
cmake .. && make
ctest --output-on-failure
```

---

## 3. 生成离线 PDF 电子书

根目录提供统一的 `generate_pdf.py` 脚本，输出 PDF 至 `output/` 目录（线上静态站点同步存放于 `site/static/pdf/`）：

```bash
# 安装 Python 依赖
pip install mistune weasyprint pillow pyyaml

# 生成 Android / Web / 全部 PDF
python generate_pdf.py android
python generate_pdf.py web
python generate_pdf.py all -w 8

# 禁用缓存强制全量重新渲染
python generate_pdf.py all --no-cache
```

### WeasyPrint 系统依赖安装（如遇报错）

```bash
# macOS
brew install cairo pango gdk-pixbuf libffi

# Ubuntu / Debian
sudo apt-get update && sudo apt-get install -y \
    build-essential python3-dev python3-cffi libcairo2 \
    libpango-1.0-0 libpangocairo-1.0-0 libgdk-pixbuf-2.0-0 \
    libffi-dev shared-mime-info
```

---

## 4. 历史 MkDocs 目录说明（归档兼容）

仓库中的 `android_reversing/docs/` 与 `web_reversing/docs/` 为早期迁移至 Hugo 前的 MkDocs 版本归档。若仍需在旧目录调试 MkDocs，可执行：

```bash
cd android_reversing   # 或 cd web_reversing
python3 -m venv venv && source venv/bin/activate
pip install -r requirements.txt
mkdocs serve -a 127.0.0.1:8000
```

> **提示**：日常阅读与文档贡献请统一以 `site/content/` 下的 Hugo 文档为准。

---

## 5. 内容结构速览

### Android 逆向工程 (`site/content/android/`)

| 章节目录 | 核心内容 |
|----------|----------|
| `00-Quick-Start/` | 阅读导引、5 分钟环境配置（含 Android 14+ 系统证书挂载）、10 分钟第一次 Frida Hook |
| `01-Recipes/` | **7 大实战配方库（44 篇）**：`Network`（抓包/Protobuf & gRPC/密码学/白盒密码 DFA & DCA/TLS/JA3/JA4）、`Anti-Detection`（Frida & Xposed 反调试/加固识别/设备指纹/Play Integrity & Key Attestation/验证码机制）、`Unpacking`（脱壳/SO 修复/字符串与 SO 反混淆）、`Analysis`（工作流/动静态分析/eBPF 实战/OLLVM/VMP/OB & JSVMP/AI 辅助反混淆）、`Native`（JNI/SO 编译）、`Scripts`（Frida/eBPF/Objection/C 仿真脚本）、`Automation`（群控/动态代理池/Scrapy 分布式/容器化） |
| `02-Tools/` | **动态工具**（Frida、Unidbg、Xposed/LSPosed、KernelSU、eBPF 指南与内部原理）、**静态工具**（JADX、IDA Pro、Ghidra、Radare2）、**速查表**（ADB） |
| `03-Case-Studies/` | 反分析综合对抗、音乐 App、社交风控、App 加密协议、视频 DRM、Unity Il2Cpp、Flutter、React Native (Hermes) & KMP、银行木马分析 |
| `04-Reference/` | **Foundations**（APK/组件/Manifest/DEX/Smali/ELF/ART/Binder/SELinux/Boot & GKI/ARM64/Android 4.4–15 安全演进/二进制工具链/TOTP）、**Advanced**（沙箱/AOSP 定制与改机/Rootfs/Magisk & LSPosed 原理/花指令与 OLLVM/SO 反调试与仿真）、**Engineering**（群控 vs API 选型/风控 SDK/Redis/消息队列/现代湖仓 Iceberg & ClickHouse & DuckDB/Hive/HBase/Spark/Flink） |
| `05-Appendix/` | 顶会论文与学习频道全景（v2.3 新增）、GitHub 开源项目精选、学习资源、CTF 平台、术语表、配方编号系统（v2.3） |

### Web 逆向工程 (`site/content/web/`)

| 章节目录 | 核心内容 |
|----------|----------|
| `00-Quick-Start/` | 学习路线、第一个 JS Hook、解密 API 参数、简单验证码识别 |
| `01-Foundations/` | HTTP/HTTPS、TLS 握手、浏览器多进程架构（OOPIF/CDP）、JS 核心语法、V8 四级执行管线与字节码、WebIDL DOM/BOM 契约、Cookie/Storage、CORS、Ajax、Wasm 基础 |
| `02-Tooling/` | Chrome DevTools、Burp Suite、Charles、Fiddler、Wireshark、Puppeteer & Playwright、Selenium、AST 工具、Node.js 调试、V8 引擎工具 (`d8`/Bytecode/Heap) |
| `03-Basic-Recipes/` | 标准化逆向工作流、高级断点与反反调试、隐身 JS Hook & Proxy 劫持、API 签名逆向、加密算法识别、动态参数追踪、WebSocket 二进制协议逆向 |
| `04-Advanced-Recipes/` | Webpack/Vite 模块劫持与 JSRPC、JS OB 反混淆、JSVMP 虚拟机保护还原、WebAssembly 逆向、Protobuf/gRPC-Web/流式接口逆向、反爬虫深度剖析、Canvas/WebGL/WebGPU/Audio/WebRTC/TLS 多维指纹与测谎对抗、前端加固、CSP 绕过、HTTP/2 & HTTP/3、PWA & Service Worker |
| `05-Case-Studies/` | 电商平台、社交媒体、金融高风控站点、视频流媒体 DRM、新闻聚合、搜索引擎采集实战 |
| `06-Engineering/` | 分布式爬虫架构、高可用代理池、多模数据存储、消息队列解耦、Docker 部署、Prometheus/Grafana 监控告警、通用反反爬框架 |
| `07-Scripts/` ~ `11-Resources/` | 即用 Hook/AST/自动化/算法识别脚本库、5 大速查表、5 套工程模板、6 类故障排查指南、顶会论文与实战靶场全景（v2.3 新增）、开源仓库与 FAQ |

---

## 联系方式与许可证

- **Author**: +5 (`overkazaf`)
- **Email**: overkazaf@gmail.com
- **GitHub**: [https://github.com/overkazaf/reverse_engineering](https://github.com/overkazaf/reverse_engineering)
- **License**: [MIT License](./LICENSE)（仅供合法授权学习与安全研究使用）
