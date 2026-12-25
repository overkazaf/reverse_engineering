<div align="center">

# 逆向工程烹饪食谱 (Reverse Engineering Cookbook)

**场景驱动（配方式）的 Android 与 Web 逆向工程、反混淆对抗、白盒密码分析与设备/浏览器指纹实战知识库**

[![在线主站](https://img.shields.io/badge/在线阅读-overkazaf.github.io-10b981?style=flat-square&logo=hugo&logoColor=white)](https://overkazaf.github.io/reverse_engineering/)
[![Android PDF](https://img.shields.io/badge/离线PDF-Android_逆向食谱_(112章)-2563eb?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://overkazaf.github.io/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf)
[![Web PDF](https://img.shields.io/badge/离线PDF-Web_逆向食谱_(84章)-7c3aed?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://overkazaf.github.io/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf)
[![Stars](https://img.shields.io/github/stars/overkazaf/reverse_engineering?style=flat-square&color=f59e0b)](https://github.com/overkazaf/reverse_engineering/stargazers)
[![Last Commit](https://img.shields.io/github/last-commit/overkazaf/reverse_engineering?style=flat-square&color=3b82f6)](https://github.com/overkazaf/reverse_engineering/commits/master)
[![License: MIT](https://img.shields.io/badge/License-MIT-0ea5e9?style=flat-square)](./LICENSE)

[English](./README.md) | **简体中文** · [📖 在线阅读主站](https://overkazaf.github.io/reverse_engineering/) · [⚡ 快速启动](./QUICK_START.md) · [📝 版本演进](./CHANGELOG.md)

</div>

---

## 🎯 项目全景概览

**逆向工程烹饪食谱 (Reverse Engineering Cookbook · v2.3)** 是一个采用**场景驱动（配方式）**构建的系统化逆向工程实战知识库，完整收录 **194 篇** 深度技术文档与实战配方（**Android 逆向 111 篇** + **Web 逆向 83 篇**，PDF 合集 **196 章节**），配套在线全文检索站点、双册离线 PDF 电子书、**24+ 套零外部依赖「实战演练场」**、四阶段 AI 反混淆二进制靶场以及 Native 风控 SDK 实验工程。

| 核心模块 | 在线入口 / 仓库路径 | 规模 | 核心技术覆盖面 |
| :--- | :--- | :---: | :--- |
| **📱 Android 逆向工程 Cookbook** | [在线专区](https://overkazaf.github.io/reverse_engineering/android/) · [`site/content/android/`](./site/content/android/) | **111 篇** | Frida / Xposed / Unidbg / eBPF / KernelSU / JADX (`jadx-script`) / IDA / Ghidra、加固脱壳与 SO 修复、OLLVM & Native VMP 反混淆、白盒密码 DCA/DFA、Protobuf/gRPC 逆向、Play Integrity & TEE/StrongBox 硬件证明、JA3/JA4+、LLM 辅助反混淆、Unity IL2CPP / Flutter / RN Hermes / KMP、顶会论文精读 |
| **🌐 Web 逆向工程 Cookbook** | [在线专区](https://overkazaf.github.io/reverse_engineering/web/) · [`site/content/web/`](./site/content/web/) | **83 篇** | 浏览器多进程/OOPIF/CDP 侧信道、V8 四级 JIT 字节码、WebIDL 原型链测谎对抗、DevTools / Burp / Wireshark / Babel AST / V8 `d8`、Webpack 5/Vite 劫持与 JSRPC、OB 与 JSVMP 还原、WebAssembly 逆向、Protobuf/gRPC-Web 与流式接口、Canvas/WebGL/WebGPU/Audio/WebRTC/TLS 指纹、分布式采集与现代湖仓 ETL |
| **🧩 AI 逆向反混淆靶场** | [`challenges/llm-deobfuscation/`](./challenges/llm-deobfuscation/) | **4 关挑战** | 含 C 源码与预编译 `.so` 的四阶段 `verify_key()` 混淆链（`CFF` → `BCF+MBA` → `IS+CFF+BCF` → `Anti-Agent 蜜罐陷阱`），实测人机协同逆向边界 |
| **🛠️ Native & 风控 SDK 演练场** | [`android_reversing/playground/`](./android_reversing/playground/) | **2 套工程** | JNI 动态注册 / `ArtMethod` 直接绑定演练工程与企业级移动端风控 SDK 蓝军原型（CMake 构建体系） |
| **📕 双册离线 PDF 电子书 (v2.3)** | [Android PDF](https://overkazaf.github.io/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf) · [Web PDF](https://overkazaf.github.io/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf) | **196 章节** | 基于 `generate_pdf.py` (WeasyPrint) 直连 `site/content/` 编译的高清排版离线电子书 |

---

## 🧠 方法论哲学：为什么采用「配方式 (Recipe-Driven)」架构？

碎片化的工具教程与缺乏上下文的样本记录极易过时。本书每一篇核心配方均严格遵循**四步工程闭环**：

1. **真实攻防痛点切入** — 直面一线对抗卡点：内联 `SVC` 系统调用绕过 Hook、两万行平坦化控制流、查表融合白盒 AES 密钥盒、或 CreepJS 高熵硬件指纹一致性测谎（Lie Detector）。
2. **第一性原理机制拆解** — 深入底层运行时契约（ART `ArtMethod` 内存布局、ELF `.init_array` 重定位、V8 Ignition 字节码、WebIDL 原型描述符、TEE Key Attestation ASN.1 扩展字段、Protobuf Wire 变长编码）。
3. **零门槛「实战演练场 (Hands-on Labs)」** — 24+ 篇核心章节内置经 Python 3 / Node.js 22 / 单文件 HTML 实测的自包含实验脚本（如纯 Python 第 9 轮 DFA 差分故障攻击求解 128-bit 密钥、零依赖 `.proto` 自动推导器、Hermes HBC 字节码补丁器），复制即跑。
4. **安全边界与顶会论文溯源** — 提炼防御边界与策略矩阵，并锚定 **100% 人工核验的 IEEE S&P / USENIX Security / ACM CCS / IACR CHES 权威论文**。

---

## 🗺️ 双主线进阶学习路线图

```mermaid
flowchart LR
    subgraph ANDROID["Android 逆向进阶路线 (111 篇)"]
        direction LR
        A1["1. 底层筑基 (APK, DEX, ART, ELF, ARM64, GKI 2.0)"] --> A2["2. 工具链精通 (JADX, IDA, Ghidra, Frida, Unidbg, eBPF, KernelSU)"]
        A2 --> A3["3. 核心攻防配方 (脱壳修复, OLLVM/VMP, 白盒DFA, Protobuf, TEE证明)"]
        A3 --> A4["4. 架构案例与靶场 (大厂签名风控, DRM, Flutter, IL2CPP, Hermes, LLM靶场)"]
    end

    subgraph WEB["Web 逆向进阶路线 (83 篇)"]
        direction LR
        W1["1. 浏览器与引擎底层 (HTTP2/3, TLS, OOPIF/CDP, V8 JIT, WebIDL, Wasm)"] --> W2["2. 协议与AST工具链 (DevTools, Burp, Wireshark, Babel AST, V8 d8, Playwright)"]
        W2 --> W3["3. 深水区反混淆与指纹 (Webpack/JSRPC, OB/JSVMP, Wasm, gRPC-Web, WebGL/JA4)"]
        W3 --> W4["4. 规模化采集工程 (6大行业案例, 分布式调度, 现代湖仓流式ETL)"]
    end
```

---

## 🔥 前沿核心专章速览（v2.1 – v2.3 重点增补）

| 编号 | 领域 | 专章在线阅读链接 | 核心实验与看点 |
| :---: | :---: | :--- | :--- |
| **`R44`** | Android | [**《白盒密码学 (White-Box AES/SM4) 逆向、侧信道 (DCA) 与差分故障攻击 (DFA) 实战》**](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/whitebox_crypto_and_dfa/) | Chow T-Box/Ty-Box 查表融合剖析、Unidbg 侧信道轨迹采集，内置纯 Python 第 9 轮单字节故障注入还原 128-bit 主密钥实验 |
| **`R43`** | Android | [**《Protobuf、gRPC 与私有二进制序列化协议逆向实战》**](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/protobuf_and_grpc_reversing/) | Wire 编码拆解、HTTP/2 gRPC 帧解包、Frida `DescriptorPool` 内存提取 `.proto` 与零依赖自动 Schema 推导实验 |
| **`R42`** | Android | [**《Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗》**](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/play_integrity_and_key_attestation/) | TEE / StrongBox 硬件信任链拆解、Frida 一键导出证书链 + 纯 Python ASN.1 DER 逐字段解码演练场 |
| **`R41`** | Android | [**《AI / LLM 辅助逆向工程与反混淆对抗实战》**](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/) | GhidraMCP / IDA MCP 自动化工具链、四维混淆评测框架、Z3 符号求解与 Anti-Agent 蜜罐反制，打通 [`challenges/llm-deobfuscation`](./challenges/llm-deobfuscation/) |
| **`C09`** | Android | [**《React Native (Hermes 字节码) 与 KMP 跨平台应用逆向案例》**](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_react_native_and_kmp/) | HBC 字节码头解析与 SHA-1 校验重算补丁器、`hermes-dec` 反编译、C++ JSI Hook 与 Kotlin 协程 `invokeSuspend` 状态机还原 |
| **`T15`** | Android | [**《JADX 静态分析与高级反编译指南》**](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/jadx_guide/) | 反混淆引擎管线、`jadx-script` Kotlin 脚本自动化解密、30 秒自建混淆 DEX 演练场与 JDWP 动态联调 |
| **`X06`** | Android | [**《顶会论文、技术频道与研究站点精读全景》**](https://overkazaf.github.io/reverse_engineering/android/05-appendix/academic_papers_and_channels/) | 27+ 篇 100% 核验通过的 S&P / USENIX / CCS / CHES 顶会论文导读、硬核技术频道与 `ost2.fyi` / `pwn.college` 导航 |
| **`R21`** | Web | [**《Webpack / Vite 现代打包器逆向、AST 自动扣模块与 JSRPC 实战》**](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webpack_and_bundler_reversing/) | `webpackChunk.push` 寄生夺取 `__webpack_require__`、AST 最小依赖图自动打包与 WebSocket JSRPC 远程调用桥 |
| **`R22`** | Web | [**《Web 二进制协议 (Protobuf/gRPC-Web/MsgPack) 与流式接口逆向》**](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/protobuf_and_grpc_web_reversing/) | `protobufjs` 运行时描述符提取、gRPC-Web 双帧编解码与 SSE / Fetch `ReadableStream` 无损分流劫持 |
| **`R23`** | Web | [**《WebGL / WebGPU、AudioContext 与高熵硬件指纹及一致性对抗》**](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webgl_audio_and_hardware_fingerprinting/) | GPU/音频栈高熵硬件特征、Client Hints 与对标 CreepJS / BotD 的原型链一致性测谎（Lie Detector）自检靶场 |
| **`X04`** | Web | [**《Web 顶会论文、学习频道与实战靶场精读全景》**](https://overkazaf.github.io/reverse_engineering/web/11-resources/academic_papers_and_channels/) | Google CASCADE (ICSE'26)、JsDeObsBench、ByteDefender (CCS'25)、AmIUnique 等 20+ 篇权威论文与 Scrape.Center / 猿人学 / CreepJS 导航 |

---

## 📚 全书完整章节目录索引（全站 194 篇直达）

以下索引完整覆盖仓库内全部 **194 篇** 实战章节，每篇均提供 **[overkazaf.github.io/reverse_engineering](https://overkazaf.github.io/reverse_engineering/) 在线阅读直达链接** 与 Markdown 源码链接。

### 📱 第一卷：Android 逆向工程 Cookbook（共 111 篇）

- **在线专区首页**：[https://overkazaf.github.io/reverse_engineering/android/](https://overkazaf.github.io/reverse_engineering/android/)
- **离线电子书下载**：[Android 逆向工程 Cookbook v2.3 (PDF)](https://overkazaf.github.io/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf)

<details open>
<summary><b>00 · 快速入门</b></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **关于本书** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/00-quick-start/intro/) | [`intro.md`](./site/content/android/00-Quick-Start/intro.md) |
| **环境配置** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/00-quick-start/setup/) | [`setup.md`](./site/content/android/00-Quick-Start/setup.md) |

</details>

<details open>
<summary><b>01 · 核心攻防实战配方（44 篇）</b></summary>

#### [分析与反混淆技术](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **使用动态分析验证和探索 Android App 的运行时行为** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/dynamic_analysis_deep_dive/) | [`dynamic_analysis_deep_dive.md`](./site/content/android/01-Recipes/Analysis/dynamic_analysis_deep_dive.md) |
| **eBPF Android 逆向实战** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/ebpf_android_reversing/) | [`ebpf_android_reversing.md`](./site/content/android/01-Recipes/Analysis/ebpf_android_reversing.md) |
| **JavaScript Obfuscator (OB 混淆) 分析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/js_obfuscator/) | [`js_obfuscator.md`](./site/content/android/01-Recipes/Analysis/js_obfuscator.md) |
| **JavaScript VMP 逆向工程** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/js_vmp/) | [`js_vmp.md`](./site/content/android/01-Recipes/Analysis/js_vmp.md) |
| **AI / LLM 辅助逆向工程与反混淆对抗实战** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/) | [`llm_assisted_deobfuscation.md`](./site/content/android/01-Recipes/Analysis/llm_assisted_deobfuscation.md) |
| **Native 层字符串混淆与逆向** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/native_string_obfuscation/) | [`native_string_obfuscation.md`](./site/content/android/01-Recipes/Analysis/native_string_obfuscation.md) |
| **OLLVM 反混淆** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/ollvm_deobfuscation/) | [`ollvm_deobfuscation.md`](./site/content/android/01-Recipes/Analysis/ollvm_deobfuscation.md) |
| **Android 应用逆向工程完整工作流程** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/re_workflow/) | [`re_workflow.md`](./site/content/android/01-Recipes/Analysis/re_workflow.md) |
| **使用静态分析定位 Android App 的关键逻辑** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/static_analysis_deep_dive/) | [`static_analysis_deep_dive.md`](./site/content/android/01-Recipes/Analysis/static_analysis_deep_dive.md) |
| **VMP 分析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/vmp_analysis/) | [`vmp_analysis.md`](./site/content/android/01-Recipes/Analysis/vmp_analysis.md) |

#### [反检测与硬件证明对抗](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **主流应用加固厂商及其特征识别** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/app_hardening_identification/) | [`app_hardening_identification.md`](./site/content/android/01-Recipes/Anti-Detection/app_hardening_identification.md) |
| **验证码绕过技术：滑块与点选篇** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/captcha_bypassing_techniques/) | [`captcha_bypassing_techniques.md`](./site/content/android/01-Recipes/Anti-Detection/captcha_bypassing_techniques.md) |
| **设备指纹技术深度解析与绕过策略** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/device_fingerprinting_and_bypass/) | [`device_fingerprinting_and_bypass.md`](./site/content/android/01-Recipes/Anti-Detection/device_fingerprinting_and_bypass.md) |
| **绕过 App 对 Frida 的检测** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/frida_anti_debugging/) | [`frida_anti_debugging.md`](./site/content/android/01-Recipes/Anti-Detection/frida_anti_debugging.md) |
| **移动端安全与风控技术** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/mobile_app_sec_and_anti_bot/) | [`mobile_app_sec_and_anti_bot.md`](./site/content/android/01-Recipes/Anti-Detection/mobile_app_sec_and_anti_bot.md) |
| **Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/play_integrity_and_key_attestation/) | [`play_integrity_and_key_attestation.md`](./site/content/android/01-Recipes/Anti-Detection/play_integrity_and_key_attestation.md) |
| **绕过应用的 Xposed 检测** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/xposed_anti_debugging/) | [`xposed_anti_debugging.md`](./site/content/android/01-Recipes/Anti-Detection/xposed_anti_debugging.md) |

#### [加固脱壳与 SO 修复](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **使用 Frida 脱壳加固 App 并修复 SO 文件** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/frida_unpacking_and_so_fixing/) | [`frida_unpacking_and_so_fixing.md`](./site/content/android/01-Recipes/Unpacking/frida_unpacking_and_so_fixing.md) |
| **SO 文件反混淆：花指令识别与自动化去除** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/so_obfuscation_deobfuscation/) | [`so_obfuscation_deobfuscation.md`](./site/content/android/01-Recipes/Unpacking/so_obfuscation_deobfuscation.md) |
| **SO 文件字符串混淆对抗指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/so_string_deobfuscation/) | [`so_string_deobfuscation.md`](./site/content/android/01-Recipes/Unpacking/so_string_deobfuscation.md) |
| **脱壳分析加固的 Android 应用** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/un-packing/) | [`un-packing.md`](./site/content/android/01-Recipes/Unpacking/un-packing.md) |

#### [网络协议、TLS 指纹与白盒密码](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **分析并提取 Android 应用的加密密钥** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/crypto_analysis/) | [`crypto_analysis.md`](./site/content/android/01-Recipes/Network/crypto_analysis.md) |
| **JA3 TLS 指纹识别与伪造实战详解** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/ja3_fingerprinting/) | [`ja3_fingerprinting.md`](./site/content/android/01-Recipes/Network/ja3_fingerprinting.md) |
| **JA4+ TLS/QUIC 指纹识别技术详解** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/ja4_fingerprinting/) | [`ja4_fingerprinting.md`](./site/content/android/01-Recipes/Network/ja4_fingerprinting.md) |
| **抓包分析 Android 应用的网络流量** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/network_sniffing/) | [`network_sniffing.md`](./site/content/android/01-Recipes/Network/network_sniffing.md) |
| **[R43] Protobuf、gRPC 与私有二进制序列化协议逆向实战** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/protobuf_and_grpc_reversing/) | [`protobuf_and_grpc_reversing.md`](./site/content/android/01-Recipes/Network/protobuf_and_grpc_reversing.md) |
| **使用 TLS 指纹识别检测和绕过应用指纹** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/tls_fingerprinting_guide/) | [`tls_fingerprinting_guide.md`](./site/content/android/01-Recipes/Network/tls_fingerprinting_guide.md) |
| **[R44] 白盒密码学 (White-Box AES/SM4) 逆向、侧信道 (DCA) 与差分故障攻击 (DFA) 实战** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/whitebox_crypto_and_dfa/) | [`whitebox_crypto_and_dfa.md`](./site/content/android/01-Recipes/Network/whitebox_crypto_and_dfa.md) |

#### [JNI 与 Native 动态库开发](https://overkazaf.github.io/reverse_engineering/android/01-recipes/native/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **JNI 开发与调用原理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/native/jni_development/) | [`jni_development.md`](./site/content/android/01-Recipes/Native/jni_development.md) |
| **SO 动态库编译与加载** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/native/so_compilation/) | [`so_compilation.md`](./site/content/android/01-Recipes/Native/so_compilation.md) |

#### [Frida / eBPF / 仿真即用脚本集](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **自动化脚本 (Automation Scripts)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/automation_scripts/) | [`automation_scripts.md`](./site/content/android/01-Recipes/Scripts/automation_scripts.md) |
| **C 代码：用于运行时仿真与设备指纹生成** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/c_for_emulation/) | [`c_for_emulation.md`](./site/content/android/01-Recipes/Scripts/c_for_emulation.md) |
| **eBPF 脚本集** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/ebpf_scripts/) | [`ebpf_scripts.md`](./site/content/android/01-Recipes/Scripts/ebpf_scripts.md) |
| **Frida 常用脚本速查手册** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/frida_common_scripts/) | [`frida_common_scripts.md`](./site/content/android/01-Recipes/Scripts/frida_common_scripts.md) |
| **Native 层 Hook 技巧 (Native Hooking Patterns)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/native_hooking/) | [`native_hooking.md`](./site/content/android/01-Recipes/Scripts/native_hooking.md) |
| **Objection 常用技巧 (Objection Snippets)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/objection_snippets/) | [`objection_snippets.md`](./site/content/android/01-Recipes/Scripts/objection_snippets.md) |

#### [群控、容器化与代理池工程](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **工程化：自动化与群控系统** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/automation_and_device_farming/) | [`automation_and_device_farming.md`](./site/content/android/01-Recipes/Automation/automation_and_device_farming.md) |
| **逆向技术：动态住宅 IP 代理池** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/dial_up_proxy_pools/) | [`dial_up_proxy_pools.md`](./site/content/android/01-Recipes/Automation/dial_up_proxy_pools.md) |
| **容器化部署：Docker 与 Kubernetes 实战** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/docker_deployment/) | [`docker_deployment.md`](./site/content/android/01-Recipes/Automation/docker_deployment.md) |
| **代理池设计与 Scrapy 集成** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/proxy_pool_design/) | [`proxy_pool_design.md`](./site/content/android/01-Recipes/Automation/proxy_pool_design.md) |
| **Scrapy 快速入门备忘录** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/scrapy/) | [`scrapy.md`](./site/content/android/01-Recipes/Automation/scrapy.md) |
| **分布式爬虫实战：Scrapy-Redis 详解** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/scrapy_redis_distributed/) | [`scrapy_redis_distributed.md`](./site/content/android/01-Recipes/Automation/scrapy_redis_distributed.md) |
| **工程化：虚拟化与容器技术** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/virtualization_and_containers/) | [`virtualization_and_containers.md`](./site/content/android/01-Recipes/Automation/virtualization_and_containers.md) |
| **Web 反爬虫技术** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/web_anti_scraping/) | [`web_anti_scraping.md`](./site/content/android/01-Recipes/Automation/web_anti_scraping.md) |

</details>

<details open>
<summary><b>02 · 静态、动态与内核级工具原理指南（15 篇）</b></summary>

#### [静态反编译与反汇编工具](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **Ghidra 入门** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/ghidra_guide/) | [`ghidra_guide.md`](./site/content/android/02-Tools/Static/ghidra_guide.md) |
| **IDA Pro 入门** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/ida_pro_guide/) | [`ida_pro_guide.md`](./site/content/android/02-Tools/Static/ida_pro_guide.md) |
| **JADX 静态分析与高级反编译指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/jadx_guide/) | [`jadx_guide.md`](./site/content/android/02-Tools/Static/jadx_guide.md) |
| **Radare2 入门** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/radare2_guide/) | [`radare2_guide.md`](./site/content/android/02-Tools/Static/radare2_guide.md) |

#### [动态插桩、模拟执行与内核追踪](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **eBPF 使用指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/ebpf_guide/) | [`ebpf_guide.md`](./site/content/android/02-Tools/Dynamic/ebpf_guide.md) |
| **eBPF 内部原理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/ebpf_internals/) | [`ebpf_internals.md`](./site/content/android/02-Tools/Dynamic/ebpf_internals.md) |
| **Frida 常用命令与脚本 API 大全** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/frida_guide/) | [`frida_guide.md`](./site/content/android/02-Tools/Dynamic/frida_guide.md) |
| **Frida 核心模块与实现原理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/frida_internals/) | [`frida_internals.md`](./site/content/android/02-Tools/Dynamic/frida_internals.md) |
| **KernelSU 使用指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/kernelsu_guide/) | [`kernelsu_guide.md`](./site/content/android/02-Tools/Dynamic/kernelsu_guide.md) |
| **KernelSU 内部原理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/kernelsu_internals/) | [`kernelsu_internals.md`](./site/content/android/02-Tools/Dynamic/kernelsu_internals.md) |
| **Unidbg 模拟执行框架指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/unidbg_guide/) | [`unidbg_guide.md`](./site/content/android/02-Tools/Dynamic/unidbg_guide.md) |
| **Unidbg 实现原理剖析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/unidbg_internals/) | [`unidbg_internals.md`](./site/content/android/02-Tools/Dynamic/unidbg_internals.md) |
| **Xposed 框架入门** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/xposed_guide/) | [`xposed_guide.md`](./site/content/android/02-Tools/Dynamic/xposed_guide.md) |
| **Xposed 内部原理深度剖析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/xposed_internals/) | [`xposed_internals.md`](./site/content/android/02-Tools/Dynamic/xposed_internals.md) |

#### [速查手册](https://overkazaf.github.io/reverse_engineering/android/02-tools/cheatsheets/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **常用 ADB 命令大全** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/02-tools/cheatsheets/adb_cheatsheet/) | [`adb_cheatsheet.md`](./site/content/android/02-Tools/Cheatsheets/adb_cheatsheet.md) |

</details>

<details open>
<summary><b>03 · 九大真实架构与跨平台综合实战案例（9 篇）</b></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **反分析技术案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_anti_analysis_techniques/) | [`case_anti_analysis_techniques.md`](./site/content/android/03-Case-Studies/case_anti_analysis_techniques.md) |
| **Flutter 应用逆向案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_flutter_apps/) | [`case_flutter_apps.md`](./site/content/android/03-Case-Studies/case_flutter_apps.md) |
| **安卓银行木马分析案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_malware_analysis/) | [`case_malware_analysis.md`](./site/content/android/03-Case-Studies/case_malware_analysis.md) |
| **音乐 App 案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_music_apps/) | [`case_music_apps.md`](./site/content/android/03-Case-Studies/case_music_apps.md) |
| **React Native (Hermes 字节码) 与 Kotlin Multiplatform 跨平台应用逆向案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_react_native_and_kmp/) | [`case_react_native_and_kmp.md`](./site/content/android/03-Case-Studies/case_react_native_and_kmp.md) |
| **社交媒体 App 与风控案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_social_media_and_anti_bot/) | [`case_social_media_and_anti_bot.md`](./site/content/android/03-Case-Studies/case_social_media_and_anti_bot.md) |
| **主流 App 加密签名机制案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_study_app_encryption/) | [`case_study_app_encryption.md`](./site/content/android/03-Case-Studies/case_study_app_encryption.md) |
| **Unity 游戏逆向 (Il2Cpp) 案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_unity_games/) | [`case_unity_games.md`](./site/content/android/03-Case-Studies/case_unity_games.md) |
| **视频 App 与 DRM 案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_video_apps_and_drm/) | [`case_video_apps_and_drm.md`](./site/content/android/03-Case-Studies/case_video_apps_and_drm.md) |

</details>

<details>
<summary><b>04 · 系统底层、高阶混淆与规模化数据工程参考体系（35 篇）</b></summary>

#### [Android 与 ARM64 底层基础（16 篇）](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **Android 四大组件** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/android_components/) | [`android_components.md`](./site/content/android/04-Reference/Foundations/android_components.md) |
| **AndroidManifest.xml 深度解析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/android_manifest/) | [`android_manifest.md`](./site/content/android/04-Reference/Foundations/android_manifest.md) |
| **Android Studio 调试工具集** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/android_studio_debug_tools/) | [`android_studio_debug_tools.md`](./site/content/android/04-Reference/Foundations/android_studio_debug_tools.md) |
| **Android 版本安全特性演进与逆向影响** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/android_version_security_evolution/) | [`android_version_security_evolution.md`](./site/content/android/04-Reference/Foundations/android_version_security_evolution.md) |
| **APK 文件结构详解** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/apk_structure/) | [`apk_structure.md`](./site/content/android/04-Reference/Foundations/apk_structure.md) |
| **ARM 汇编入门 (Android Native)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/arm_assembly/) | [`arm_assembly.md`](./site/content/android/04-Reference/Foundations/arm_assembly.md) |
| **Android 运行时 (ART) 深度解析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/art_runtime/) | [`art_runtime.md`](./site/content/android/04-Reference/Foundations/art_runtime.md) |
| **二进制分析工具链** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/binary_analysis_toolkit/) | [`binary_analysis_toolkit.md`](./site/content/android/04-Reference/Foundations/binary_analysis_toolkit.md) |
| **Android Binder 跨进程通信机制** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/binder_ipc/) | [`binder_ipc.md`](./site/content/android/04-Reference/Foundations/binder_ipc.md) |
| **Boot Image、Ramdisk 与 GKI 详解** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/boot_image_and_gki/) | [`boot_image_and_gki.md`](./site/content/android/04-Reference/Foundations/boot_image_and_gki.md) |
| **DEX 文件相关** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/dex_format/) | [`dex_format.md`](./site/content/android/04-Reference/Foundations/dex_format.md) |
| **SELinux 安全机制** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/selinux/) | [`selinux.md`](./site/content/android/04-Reference/Foundations/selinux.md) |
| **Smali 语法入门** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/smali_syntax/) | [`smali_syntax.md`](./site/content/android/04-Reference/Foundations/smali_syntax.md) |
| **Android .so 文件详解 (ELF Format)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/so_elf_format/) | [`so_elf_format.md`](./site/content/android/04-Reference/Foundations/so_elf_format.md) |
| **TOTP 技术原理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/totp/) | [`totp.md`](./site/content/android/04-Reference/Foundations/totp.md) |
| **x86 与 ARM 汇编基础指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/x86_and_arm_assembly_basics/) | [`x86_and_arm_assembly_basics.md`](./site/content/android/04-Reference/Foundations/x86_and_arm_assembly_basics.md) |

#### [AOSP 定制、沙箱与混淆内核原理（8 篇）](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **Android 沙箱技术与实现指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/android_sandbox_implementation/) | [`android_sandbox_implementation.md`](./site/content/android/04-Reference/Advanced/android_sandbox_implementation.md) |
| **AOSP 与 Android 系统裁剪** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/aosp_and_system_customization/) | [`aosp_and_system_customization.md`](./site/content/android/04-Reference/Advanced/aosp_and_system_customization.md) |
| **基于 AOSP 的深度改机技术指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/aosp_device_modification/) | [`aosp_device_modification.md`](./site/content/android/04-Reference/Advanced/aosp_device_modification.md) |
| **花指令与 OLLVM 混淆技术深度解析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/junk_code_and_ollvm_obfuscation/) | [`junk_code_and_ollvm_obfuscation.md`](./site/content/android/04-Reference/Advanced/junk_code_and_ollvm_obfuscation.md) |
| **Magisk 与 LSPosed 技术原理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/magisk_lsposed_internals/) | [`magisk_lsposed_internals.md`](./site/content/android/04-Reference/Advanced/magisk_lsposed_internals.md) |
| **构建最小化 Android 系统 (RootFS) 指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/minimal_android_rootfs/) | [`minimal_android_rootfs.md`](./site/content/android/04-Reference/Advanced/minimal_android_rootfs.md) |
| **SO 文件反调试与字符串混淆技术** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/so_anti_debugging_and_obfuscation/) | [`so_anti_debugging_and_obfuscation.md`](./site/content/android/04-Reference/Advanced/so_anti_debugging_and_obfuscation.md) |
| **SO 运行时仿真技术** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/so_runtime_emulation/) | [`so_runtime_emulation.md`](./site/content/android/04-Reference/Advanced/so_runtime_emulation.md) |

#### [风控 SDK 设计与分布式中间件（5 篇）](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **群控技术 vs API 逆向：技术路线选择指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/automation_vs_api_reverse/) | [`automation_vs_api_reverse.md`](./site/content/android/04-Reference/Engineering/automation_vs_api_reverse.md) |
| **框架、工具与中间件** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/frameworks_and_middleware/) | [`frameworks_and_middleware.md`](./site/content/android/04-Reference/Engineering/frameworks_and_middleware.md) |
| **消息队列在逆向与分布式采集中的实战架构** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/message_queues/) | [`message_queues.md`](./site/content/android/04-Reference/Engineering/message_queues.md) |
| **Redis 常用命令备忘录** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/redis/) | [`redis.md`](./site/content/android/04-Reference/Engineering/redis.md) |
| **风控 SDK 架构设计** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/risk_control_sdk_build_guide/) | [`risk_control_sdk_build_guide.md`](./site/content/android/04-Reference/Engineering/risk_control_sdk_build_guide.md) |

#### [现代湖仓与流批计算引擎（6 篇）](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/)

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **数据仓库与计算引擎** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/data_warehousing_and_processing/) | [`data_warehousing_and_processing.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/data_warehousing_and_processing.md) |
| **Apache Flink 实时流处理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/flink/) | [`flink.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/flink.md) |
| **HBase 分布式 NoSQL 数据库** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/hbase/) | [`hbase.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/hbase.md) |
| **Hive 数据仓库** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/hive/) | [`hive.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/hive.md) |
| **消息队列** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/message_queues/) | [`message_queues.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/message_queues.md) |
| **Apache Spark 大数据处理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/spark/) | [`spark.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/spark.md) |

</details>

<details>
<summary><b>05 · 顶会论文精读、开源生态与靶场附录（6 篇）</b></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **顶会论文、技术频道与研究站点精读全景** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/05-appendix/academic_papers_and_channels/) | [`academic_papers_and_channels.md`](./site/content/android/05-Appendix/academic_papers_and_channels.md) |
| **CTF 与练习平台** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/05-appendix/ctf_platforms/) | [`ctf_platforms.md`](./site/content/android/05-Appendix/ctf_platforms.md) |
| **逆向工程 GitHub 开源项目** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/05-appendix/github_projects/) | [`github_projects.md`](./site/content/android/05-Appendix/github_projects.md) |
| **术语表 (Glossary)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/05-appendix/glossary/) | [`glossary.md`](./site/content/android/05-Appendix/glossary.md) |
| **学习资源 (Learning Resources)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/05-appendix/learning_resources/) | [`learning_resources.md`](./site/content/android/05-Appendix/learning_resources.md) |
| **配方编号系统** | [在线阅读](https://overkazaf.github.io/reverse_engineering/android/05-appendix/numbering/) | [`numbering.md`](./site/content/android/05-Appendix/numbering.md) |

</details>


---

### 🌐 第二卷：Web 逆向工程 Cookbook（共 83 篇）

- **在线专区首页**：[https://overkazaf.github.io/reverse_engineering/web/](https://overkazaf.github.io/reverse_engineering/web/)
- **离线电子书下载**：[Web 逆向工程 Cookbook v2.3 (PDF)](https://overkazaf.github.io/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf)

<details open>
<summary><b>00 · 快速开始（3 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/00-quick-start/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **配方：绕过简单验证码** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/00-quick-start/bypass_simple_captcha/) | [`bypass_simple_captcha.md`](./site/content/web/00-Quick-Start/bypass_simple_captcha.md) |
| **配方：解密 API 参数** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/00-quick-start/decrypt_api_params/) | [`decrypt_api_params.md`](./site/content/web/00-Quick-Start/decrypt_api_params.md) |
| **配方：你的第一个 Hook** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/00-quick-start/your_first_hook/) | [`your_first_hook.md`](./site/content/web/00-Quick-Start/your_first_hook.md) |

</details>

<details open>
<summary><b>01 · 浏览器架构、V8 四级 JIT、WebIDL 与 Wasm 基础（10 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/01-foundations/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **浏览器架构与渲染引擎** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/browser_architecture/) | [`browser_architecture.md`](./site/content/web/01-Foundations/browser_architecture.md) |
| **Cookie 与 Storage** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/cookie_and_storage/) | [`cookie_and_storage.md`](./site/content/web/01-Foundations/cookie_and_storage.md) |
| **CORS 与同源策略** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/cors_and_same_origin_policy/) | [`cors_and_same_origin_policy.md`](./site/content/web/01-Foundations/cors_and_same_origin_policy.md) |
| **DOM 与 BOM** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/dom_and_bom/) | [`dom_and_bom.md`](./site/content/web/01-Foundations/dom_and_bom.md) |
| **HTTP/HTTPS 协议** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/http_https_protocol/) | [`http_https_protocol.md`](./site/content/web/01-Foundations/http_https_protocol.md) |
| **JavaScript 基础** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/javascript_basics/) | [`javascript_basics.md`](./site/content/web/01-Foundations/javascript_basics.md) |
| **JavaScript 执行机制** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/javascript_execution_mechanism/) | [`javascript_execution_mechanism.md`](./site/content/web/01-Foundations/javascript_execution_mechanism.md) |
| **TLS/SSL 握手过程** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/tls_ssl_handshake/) | [`tls_ssl_handshake.md`](./site/content/web/01-Foundations/tls_ssl_handshake.md) |
| **Web API 与 Ajax** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/web_api_and_ajax/) | [`web_api_and_ajax.md`](./site/content/web/01-Foundations/web_api_and_ajax.md) |
| **WebAssembly 基础** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/01-foundations/webassembly_basics/) | [`webassembly_basics.md`](./site/content/web/01-Foundations/webassembly_basics.md) |

</details>

<details open>
<summary><b>02 · DevTools、抓包代理、AST、V8 `d8` 与自动化工具链（10 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/02-tooling/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **AST (抽象语法树) 工具** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/ast_tools/) | [`ast_tools.md`](./site/content/web/02-Tooling/ast_tools.md) |
| **浏览器开发者工具 (DevTools)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/browser_devtools/) | [`browser_devtools.md`](./site/content/web/02-Tooling/browser_devtools.md) |
| **Burp Suite 逆向工程深度实战指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/burp_suite_guide/) | [`burp_suite_guide.md`](./site/content/web/02-Tooling/burp_suite_guide.md) |
| **Charles Proxy 指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/charles_guide/) | [`charles_guide.md`](./site/content/web/02-Tooling/charles_guide.md) |
| **Fiddler Classic 指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/fiddler_guide/) | [`fiddler_guide.md`](./site/content/web/02-Tooling/fiddler_guide.md) |
| **Node.js 调试指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/nodejs_debugging/) | [`nodejs_debugging.md`](./site/content/web/02-Tooling/nodejs_debugging.md) |
| **Puppeteer & Playwright** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/puppeteer_playwright/) | [`puppeteer_playwright.md`](./site/content/web/02-Tooling/puppeteer_playwright.md) |
| **Selenium 与反检测浏览器自动化指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/selenium_guide/) | [`selenium_guide.md`](./site/content/web/02-Tooling/selenium_guide.md) |
| **V8 引擎工具与字节码逆向指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/v8_tools/) | [`v8_tools.md`](./site/content/web/02-Tooling/v8_tools.md) |
| **Wireshark 与 tshark 协议逆向指南** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/02-tooling/wireshark_guide/) | [`wireshark_guide.md`](./site/content/web/02-Tooling/wireshark_guide.md) |

</details>

<details open>
<summary><b>03 · 核心逆向流程、反调试与隐身 Hook 基础配方（7 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **API 逆向与重放攻击** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/api_reverse_engineering/) | [`api_reverse_engineering.md`](./site/content/web/03-Basic-Recipes/api_reverse_engineering.md) |
| **加密算法识别与分析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/crypto_identification/) | [`crypto_identification.md`](./site/content/web/03-Basic-Recipes/crypto_identification.md) |
| **调试技巧与断点设置** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/debugging_techniques/) | [`debugging_techniques.md`](./site/content/web/03-Basic-Recipes/debugging_techniques.md) |
| **动态参数分析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/dynamic_parameter_analysis/) | [`dynamic_parameter_analysis.md`](./site/content/web/03-Basic-Recipes/dynamic_parameter_analysis.md) |
| **Hook (挂钩/劫持) 技术** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/hooking_techniques/) | [`hooking_techniques.md`](./site/content/web/03-Basic-Recipes/hooking_techniques.md) |
| **Web 逆向工程工作流** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/re_workflow/) | [`re_workflow.md`](./site/content/web/03-Basic-Recipes/re_workflow.md) |
| **WebSocket 逆向分析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/websocket_reversing/) | [`websocket_reversing.md`](./site/content/web/03-Basic-Recipes/websocket_reversing.md) |

</details>

<details open>
<summary><b>04 · 深水区进阶配方：打包器劫持、JSVMP、Wasm、二进制流与硬件指纹对抗（16 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **反爬虫技术深度分析** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/anti_scraping_deep_dive/) | [`anti_scraping_deep_dive.md`](./site/content/web/04-Advanced-Recipes/anti_scraping_deep_dive.md) |
| **浏览器指纹识别** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/browser_fingerprinting/) | [`browser_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/browser_fingerprinting.md) |
| **Canvas 指纹技术** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/canvas_fingerprinting/) | [`canvas_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/canvas_fingerprinting.md) |
| **验证码 (CAPTCHA) 绕过** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/captcha_bypass/) | [`captcha_bypass.md`](./site/content/web/04-Advanced-Recipes/captcha_bypass.md) |
| **CSP 绕过技术** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/csp_bypass/) | [`csp_bypass.md`](./site/content/web/04-Advanced-Recipes/csp_bypass.md) |
| **前端加固技术详解** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/frontend_hardening/) | [`frontend_hardening.md`](./site/content/web/04-Advanced-Recipes/frontend_hardening.md) |
| **HTTP/2 与 HTTP/3** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/http2_http3/) | [`http2_http3.md`](./site/content/web/04-Advanced-Recipes/http2_http3.md) |
| **JavaScript 反混淆 (Deobfuscation)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/javascript_deobfuscation/) | [`javascript_deobfuscation.md`](./site/content/web/04-Advanced-Recipes/javascript_deobfuscation.md) |
| **JavaScript 虚拟机保护** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/javascript_vm_protection/) | [`javascript_vm_protection.md`](./site/content/web/04-Advanced-Recipes/javascript_vm_protection.md) |
| **Web 二进制协议 (Protobuf / gRPC-Web / MsgPack) 与流式接口 (SSE / Fetch Stream) 逆向** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/protobuf_and_grpc_web_reversing/) | [`protobuf_and_grpc_web_reversing.md`](./site/content/web/04-Advanced-Recipes/protobuf_and_grpc_web_reversing.md) |
| **PWA 与 Service Worker 逆向** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/pwa_service_worker/) | [`pwa_service_worker.md`](./site/content/web/04-Advanced-Recipes/pwa_service_worker.md) |
| **TLS 指纹识别 (JA3/JA4)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/tls_fingerprinting/) | [`tls_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/tls_fingerprinting.md) |
| **WebAssembly 逆向** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webassembly_reversing/) | [`webassembly_reversing.md`](./site/content/web/04-Advanced-Recipes/webassembly_reversing.md) |
| **WebGL / WebGPU、AudioContext 与 Client Hints 高熵硬件指纹及一致性对抗** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webgl_audio_and_hardware_fingerprinting/) | [`webgl_audio_and_hardware_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/webgl_audio_and_hardware_fingerprinting.md) |
| **Webpack / Vite 现代前端打包器逆向、AST 自动扣模块与浏览器 RPC 注入实战** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webpack_and_bundler_reversing/) | [`webpack_and_bundler_reversing.md`](./site/content/web/04-Advanced-Recipes/webpack_and_bundler_reversing.md) |
| **WebRTC 指纹与隐私** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webrtc_fingerprinting/) | [`webrtc_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/webrtc_fingerprinting.md) |

</details>

<details open>
<summary><b>05 · 六大行业场景综合逆向案例（6 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/05-case-studies/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **电商网站逆向案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_ecommerce/) | [`case_ecommerce.md`](./site/content/web/05-Case-Studies/case_ecommerce.md) |
| **金融网站逆向案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_financial/) | [`case_financial.md`](./site/content/web/05-Case-Studies/case_financial.md) |
| **新闻聚合网站** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_news_aggregator/) | [`case_news_aggregator.md`](./site/content/web/05-Case-Studies/case_news_aggregator.md) |
| **搜索引擎对抗** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_search_engine/) | [`case_search_engine.md`](./site/content/web/05-Case-Studies/case_search_engine.md) |
| **社交媒体逆向案例** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_social_media/) | [`case_social_media.md`](./site/content/web/05-Case-Studies/case_social_media.md) |
| **视频网站逆向** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_video_streaming/) | [`case_video_streaming.md`](./site/content/web/05-Case-Studies/case_video_streaming.md) |

</details>

<details>
<summary><b>06 · 分布式采集架构、代理池与容器监控工程（7 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/06-engineering/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **反爬虫对抗框架** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/06-engineering/anti_anti_scraping_framework/) | [`anti_anti_scraping_framework.md`](./site/content/web/06-Engineering/anti_anti_scraping_framework.md) |
| **数据存储方案** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/06-engineering/data_storage_solutions/) | [`data_storage_solutions.md`](./site/content/web/06-Engineering/data_storage_solutions.md) |
| **分布式爬虫架构** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/06-engineering/distributed_scraping/) | [`distributed_scraping.md`](./site/content/web/06-Engineering/distributed_scraping.md) |
| **Docker 容器化部署** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/06-engineering/docker_deployment/) | [`docker_deployment.md`](./site/content/web/06-Engineering/docker_deployment.md) |
| **消息队列应用** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/06-engineering/message_queue_application/) | [`message_queue_application.md`](./site/content/web/06-Engineering/message_queue_application.md) |
| **监控与告警系统** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/06-engineering/monitoring_and_alerting/) | [`monitoring_and_alerting.md`](./site/content/web/06-Engineering/monitoring_and_alerting.md) |
| **代理池管理** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/06-engineering/proxy_pool_management/) | [`proxy_pool_management.md`](./site/content/web/06-Engineering/proxy_pool_management.md) |

</details>

<details>
<summary><b>07 · 即插即用 Hook、AST 反混淆与加密识别脚本库（4 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/07-scripts/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **浏览器自动化脚本** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/07-scripts/automation_scripts/) | [`automation_scripts.md`](./site/content/web/07-Scripts/automation_scripts.md) |
| **加密算法识别与检测脚本** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/07-scripts/crypto_detection_scripts/) | [`crypto_detection_scripts.md`](./site/content/web/07-Scripts/crypto_detection_scripts.md) |
| **反混淆脚本** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/07-scripts/deobfuscation_scripts/) | [`deobfuscation_scripts.md`](./site/content/web/07-Scripts/deobfuscation_scripts.md) |
| **JavaScript Hook 脚本** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/07-scripts/javascript_hook_scripts/) | [`javascript_hook_scripts.md`](./site/content/web/07-Scripts/javascript_hook_scripts.md) |

</details>

<details>
<summary><b>08 · 加密魔数常量、HTTP 头与命令速查表（5 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **常用命令速查表** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/common_commands/) | [`common_commands.md`](./site/content/web/08-Cheat-Sheets/common_commands.md) |
| **加密算法特征速查表** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/crypto_signatures/) | [`crypto_signatures.md`](./site/content/web/08-Cheat-Sheets/crypto_signatures.md) |
| **HTTP 头速查表** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/http_headers/) | [`http_headers.md`](./site/content/web/08-Cheat-Sheets/http_headers.md) |
| **正则表达式速查表** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/regex_patterns/) | [`regex_patterns.md`](./site/content/web/08-Cheat-Sheets/regex_patterns.md) |
| **工具快捷键速查表** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/tool_shortcuts/) | [`tool_shortcuts.md`](./site/content/web/08-Cheat-Sheets/tool_shortcuts.md) |

</details>

<details>
<summary><b>09 · 逆向工程工作区、异步采集与 CI/CD 脚手架模板（5 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/09-templates/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **基础爬虫项目模板** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/09-templates/basic_scraper/) | [`basic_scraper.md`](./site/content/web/09-Templates/basic_scraper.md) |
| **CI/CD 流水线模板** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/09-templates/cicd_pipeline/) | [`cicd_pipeline.md`](./site/content/web/09-Templates/cicd_pipeline.md) |
| **分布式爬虫架构模板** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/09-templates/distributed_crawler/) | [`distributed_crawler.md`](./site/content/web/09-Templates/distributed_crawler.md) |
| **Docker 部署配置模板** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/09-templates/docker_setup/) | [`docker_setup.md`](./site/content/web/09-Templates/docker_setup.md) |
| **逆向分析项目模板** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/09-templates/reverse_project/) | [`reverse_project.md`](./site/content/web/09-Templates/reverse_project.md) |

</details>

<details>
<summary><b>10 · 调试、风控封禁、协议与容器故障排查手册（6 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **反爬虫问题** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/anti_scraping_issues/) | [`anti_scraping_issues.md`](./site/content/web/10-Troubleshooting/anti_scraping_issues.md) |
| **数据处理问题** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/data_issues/) | [`data_issues.md`](./site/content/web/10-Troubleshooting/data_issues.md) |
| **Docker 部署问题** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/docker_issues/) | [`docker_issues.md`](./site/content/web/10-Troubleshooting/docker_issues.md) |
| **JavaScript 调试问题** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/javascript_debugging/) | [`javascript_debugging.md`](./site/content/web/10-Troubleshooting/javascript_debugging.md) |
| **网络和请求问题** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/network_issues/) | [`network_issues.md`](./site/content/web/10-Troubleshooting/network_issues.md) |
| **工具使用问题** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/tool_issues/) | [`tool_issues.md`](./site/content/web/10-Troubleshooting/tool_issues.md) |

</details>

<details>
<summary><b>11 · 顶会论文精读、实战靶场与开源生态附录（4 篇）</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/11-resources/">章节主页</a></summary>

| 章节 / 实战配方 | 在线阅读 | 源码路径 |
| :--- | :---: | :---: |
| **顶会论文、学习频道与实战靶场精读全景** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/11-resources/academic_papers_and_channels/) | [`academic_papers_and_channels.md`](./site/content/web/11-Resources/academic_papers_and_channels.md) |
| **常见问题 (FAQ)** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/11-resources/faq/) | [`faq.md`](./site/content/web/11-Resources/faq.md) |
| **开源项目推荐** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/11-resources/github_projects/) | [`github_projects.md`](./site/content/web/11-Resources/github_projects.md) |
| **学习资源** | [在线阅读](https://overkazaf.github.io/reverse_engineering/web/11-resources/learning_resources/) | [`learning_resources.md`](./site/content/web/11-Resources/learning_resources.md) |

</details>


---

## ⚡ 快速开始：本地预览、AI 反混淆靶场与离线 PDF 构建

### 1. 本地热重载预览 Hugo 文档主站

需安装 **Hugo Extended**（推荐 `v0.147.7+`）：

```bash
git clone --recursive https://github.com/overkazaf/reverse_engineering.git
cd reverse_engineering/site
hugo server -D
# 浏览器访问 http://localhost:1313/reverse_engineering/
```

### 2. 挑战四阶段 AI / LLM 反混淆二进制靶场

```bash
cd challenges/llm-deobfuscation
# 反汇编或拖入 IDA Pro / Ghidra 分析 verify_key() 四阶段校验链
objdump -d llm_challenge.so > challenge.asm

# 编译并运行验证器，测试你还原出的 20 字节密钥
gcc -o test_challenge test_challenge.c -L. -lllm_challenge -Wl,-rpath,.
./test_challenge
```

### 3. 本地重新生成双册离线 PDF 电子书

```bash
pip install mistune weasyprint pillow pyyaml
python3 generate_pdf.py all -w 8
# 输出产物：
#   output/android_reverse_engineering_cookbook.pdf
#   output/web_reverse_engineering_cookbook.pdf
```

完整环境配置与故障排查请参阅 **[QUICK_START.md](./QUICK_START.md)**。

---

## 🗂️ 仓库目录结构

```text
reverse_engineering/
├── site/                               # Hugo 在线文档主站 (FixIt 主题 · 唯一活跃内容源)
│   ├── hugo.toml                       # Hugo 与全文检索配置
│   ├── layouts/                        # 自定义 Markdown 链接解析钩子 (全站 16,500+ 内部引用零断链)
│   ├── static/pdf/                     # 发布的 v2.3 Android 与 Web 双册离线 PDF
│   └── content/
│       ├── android/                    # Android 逆向工程 Cookbook (111 篇正文)
│       └── web/                        # Web 逆向工程 Cookbook (83 篇正文)
├── challenges/
│   └── llm-deobfuscation/              # 四阶段 OLLVM + MBA + Anti-Agent 逆向挑战 (含 C 源码与 .so)
├── android_reversing/                  # Android Native JNI 与风控 SDK 演练场 (playground/) 及历史归档
├── web_reversing/                      # Web 早期归档与辅助脚本
├── scripts/cross-post/                 # Dev.to 技术文章自动同步脚本
├── generate_pdf.py                     # 多进程 WeasyPrint 离线 PDF 编译引擎
├── QUICK_START.md                      # 本地运行、构建与实验快速开始指南
└── CHANGELOG.md                        # 版本演进记录 (至 v2.3)
```

---

## 🤝 人机协同演进谱系

本项目是人类安全研究者与多代前沿大模型 Agent 在严格核验闭环下深度协同的工程样本：

| 协作角色 | 主体 / 模型 | 核心职责与贡献 |
| :--- | :--- | :--- |
| **顶层架构与质量把关** | **`+5` (`overkazaf`)** | 知识体系顶层设计、真实攻防场景提炼、靶场命题与实战审校 |
| **文献与底层机制调研** | **Gemini Pro 3.0** | 安全机制演进脉络梳理与跨领域参考资料调研 |
| **Hugo 全站迁移与工程构建** | **Claude Code Opus 4.5** | Hugo 主站迁移、CI/CD 流水线、PDF 编译引擎与靶场工程开发 |
| **前沿专章、演练场与文献核验 (v2.1–v2.3)** | **Carbon (Google Antigravity)** | 创作 11 大前沿专章、注入 24+ 套零门槛实战演练场、清零历史讹误文献并替换为 100% 核验的顶会论文、完成全站 16,500+ 链接零断链构建 |

---

## 📜 许可证与免责声明

本项目源码与脚本采用 **[MIT License](./LICENSE)** 开源（在线站点文档标注适用 **CC BY-NC-SA 4.0** 协议）。

> **安全合规声明**：本仓库所有技术文档、插桩脚本与挑战靶场**仅限合法授权的安全研究、学术交流与防御工程建设使用**。使用者必须严格遵守所在地法律法规与目标服务条款，严禁用于任何未授权测试、数据窃取或破坏计算机信息系统等违法行为。项目作者与贡献者不对任何滥用行为承担责任。
