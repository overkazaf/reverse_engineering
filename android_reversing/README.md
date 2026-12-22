# Android 逆向工程烹饪食谱 (Android RE Cookbook)

> **重要说明**：本项目最新在线文档已统一迁移并持续维护于仓库主站目录 **[`../site/content/android/`](../site/content/android/)**（由 Hugo 驱动），在线阅读地址：**[https://overkazaf.github.io/reverse_engineering/android/](https://overkazaf.github.io/reverse_engineering/android/)**。

---

## 本目录定位

`android_reversing/` 目录当前主要承载以下两部分内容：

1. **实验与演练源码 (`playground/`)**：
   - [`playground/jni/`](./playground/jni/)：JNI 静态/动态注册、Java 与 C/C++ 类型转换与跨层调用基础实验工程。
   - [`playground/risk-control-sdk/`](./playground/risk-control-sdk/)：教学型企业级风控 SDK 原型工程，涵盖 `ArtMethod` 直接注册、Native 层环境检测、混淆保护与 CMake 跨平台构建体系（详见主站《风控 SDK 构建指南》）。
2. **早期 MkDocs 归档与工具脚本 (`docs/` 等)**：
   - 保留向 Hugo 迁移前的历史 MkDocs 源文件、PlantUML 架构图源文件（`*.puml`）以及统一 PDF 生成器配置（`mkdocs.yml`）。
   - **最新新增章节**（如 eBPF 内核追踪、KernelSU、Boot Image & GKI、Android 4.4–15 安全演进、花指令与 OLLVM 深度反混淆、JADX 高级指南、Play Integrity & Key Attestation、AI/LLM 辅助反混淆等）均直接维护在 **[`../site/content/android/`](../site/content/android/)** 中。

---

## 最新 Android Cookbook 内容体系 (`../site/content/android/`)

| 模块 | 目录 | 核心主题 |
|------|------|----------|
| **00-Quick-Start** | [`../site/content/android/00-Quick-Start/`](../site/content/android/00-Quick-Start/) | 阅读导引、Android 14+ 证书与 Root 环境配置、10 分钟第一次 Frida Hook |
| **01-Recipes** | [`../site/content/android/01-Recipes/`](../site/content/android/01-Recipes/) | 7 大实战配方分类：`Network`、`Anti-Detection`、`Unpacking`、`Analysis`、`Native`、`Scripts`、`Automation` |
| **02-Tools** | [`../site/content/android/02-Tools/`](../site/content/android/02-Tools/) | 动态工具（Frida / Unidbg / Xposed / KernelSU / eBPF）、静态工具（JADX / IDA Pro / Ghidra / Radare2）、ADB 速查 |
| **03-Case-Studies** | [`../site/content/android/03-Case-Studies/`](../site/content/android/03-Case-Studies/) | 音乐 App、视频 DRM、社交风控、加密通信、Unity Il2Cpp、Flutter、反分析对抗、恶意木马 8 大综合案例 |
| **04-Reference** | [`../site/content/android/04-Reference/`](../site/content/android/04-Reference/) | `Foundations` 底层基础、`Advanced` 系统定制与混淆高阶、`Engineering` 分布式与大数据工程化 |
| **05-Appendix** | [`../site/content/android/05-Appendix/`](../site/content/android/05-Appendix/) | 精选开源项目、学习路线资源、CTF 练习平台、术语表、配方编号系统 (v2.1) |

---

## 快速使用

- **预览最新完整文档站**：在仓库根目录执行 `cd site && hugo server -D`（详见根目录 [`../QUICK_START.md`](../QUICK_START.md)）。
- **编译运行风控 SDK 演练场**：
  ```bash
  cd playground/risk-control-sdk
  ./build.sh
  ```
- **下载离线 PDF 电子书**：[`../site/static/pdf/android_reverse_engineering_cookbook.pdf`](../site/static/pdf/android_reverse_engineering_cookbook.pdf)。
