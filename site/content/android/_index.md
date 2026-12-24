---
title: "Android 逆向工程 Cookbook"
date: 2025-07-29
lastmod: 2026-12-24
tags: ["OLLVM", "加密分析", "Hook", "DEX", "IDA Pro", "反混淆", "eBPF", "KernelSU"]
weight: 1
---

# Android 逆向工程 Cookbook

欢迎来到 **Android RE Cookbook** —— 一本实战导向的 Android 逆向工程实用手册（共收录 **111 篇** 系统化配方与专题文档 · **最后更新：2026-12-24 UTC+8**）。

本 Cookbook 采用**场景驱动 + 动手演练场**的组织方式，帮助你快速找到解决特定问题的方法并立即在本地复现验证。

> **🆕 Carbon (v2.1–v2.3) 最新更新（2026-12-24 UTC+8）**：
> - **新增七大核心盲区专章**：
>   - **v2.3 新增**：`R43` [Protobuf、gRPC 与私有二进制序列化协议逆向实战](./01-recipes/network/protobuf_and_grpc_reversing/)、`R44` [白盒密码学 (White-Box AES/SM4) 逆向、侧信道 (DCA) 与差分故障攻击 (DFA) 实战](./01-recipes/network/whitebox_crypto_and_dfa/)、`C09` [React Native (Hermes 字节码) 与 Kotlin Multiplatform 跨平台应用逆向案例](./03-case-studies/case_react_native_and_kmp/)、`X06` [顶会论文、技术频道与研究站点精读全景](./05-appendix/academic_papers_and_channels/)；
>   - **v2.1 新增**：`T15` [JADX 静态分析与高级反编译指南](./02-tools/static/jadx_guide/)、`R41` [AI/LLM 辅助逆向与反混淆对抗实战](./01-recipes/analysis/llm_assisted_deobfuscation/)（配套四关挑战靶场）、`R42` [Play Integrity 与 TEE 硬件密钥证明深度对抗](./01-recipes/anti-detection/play_integrity_and_key_attestation/)。
> - **全套零门槛「实战演练场 (Hands-on Labs)」与文献全面勘误核验**：累计 **10+ 篇 Android 核心章节**内置零外部依赖的可运行演练脚本（含纯 Python 查表式 WB-AES 第 9 轮 DFA 密钥求解器、gRPC+Protobuf 盲解与 `.proto` 推导器、Hermes HBC 文件头解析与 SHA-1 补丁器、湖仓流式 ETL 沙箱等）；彻底清理附录与正文中历史讹误的 arXiv 文献，升级为 **100% 核验通过的 S&P / USENIX / CCS / CHES 顶会论文库、国内外硬核频道与 Dojo 靶场导航**，并全量重新生成 **112 章节新版 PDF (v2.3)**。

---

## 🚀 新手？从这里开始

- 📖 **[关于本书与阅读指南](./00-quick-start/intro/)** - 了解手册定位、前置要求与学习路线
- 🛠️ **[环境配置指南](./00-quick-start/setup/)** - 从零搭建 Android 12–15 逆向、抓包与 Frida/Root 环境
- ⚡ **[10 分钟快速入门](./00-quick-start/)** - 安装 Frida 并亲手完成第一次 Java 层 Hook

---

## 📖 如何使用本 Cookbook

### 🎯 按需查找
- **遇到问题？** 直接查看 [Recipes](#recipes) 章节，找到对应场景的解决方案
- **学习工具？** 查看 [Tools](#tools) 章节，了解各类动静态工具的使用与内核原理
- **参考案例？** 浏览 [Case Studies](#case-studies)，学习完整行业级实战分析流程
- **查阅资料与论文？** 访问 [Reference](#reference) 与 [顶会论文/学习频道全景](./05-appendix/academic_papers_and_channels/)

### 📚 学习路径
1. **新手入门**: Reference / Foundations → Tools → Recipes → [学习资源与频道](./05-appendix/learning_resources/)
2. **实战为主**: Recipes → Tools → Case Studies
3. **进阶研究**: Case Studies → Reference / Advanced → [LLM 反混淆靶场](./01-recipes/analysis/llm_assisted_deobfuscation/) → [顶会论文精读](./05-appendix/academic_papers_and_channels/)

---

## 🎯 Recipes

按场景分类的实战菜谱，共 **7 大领域、44 篇** 可直接复用的解决方案。

### 🌐 [Network - 网络、二进制协议与密码学](./01-recipes/network/)
解决网络抓包、Protobuf/gRPC 私有协议还原、白盒密码 DFA/DCA 破解、TLS 客户端指纹识别与伪造等问题。

- [Network Sniffing](./01-recipes/network/network_sniffing/) - 网络协议分析与全流量抓包
- [Protobuf & gRPC Reversing](./01-recipes/network/protobuf_and_grpc_reversing/) - Protobuf Wire 盲解、gRPC 帧解包与 `.proto` Schema 还原（含零依赖实验）
- [Crypto Analysis](./01-recipes/network/crypto_analysis/) - 密码学算法识别与密钥定位
- [White-Box Crypto & DFA](./01-recipes/network/whitebox_crypto_and_dfa/) - 白盒 AES/SM4 查表原理、DCA 侧信道与第 9 轮 DFA 差分故障密钥提取（含实验）
- [TLS Fingerprinting](./01-recipes/network/tls_fingerprinting_guide/) - TLS 指纹识别与绕过总览
- [JA3 Fingerprinting](./01-recipes/network/ja3_fingerprinting/) - JA3/JA3S 指纹提取与 `curl_cffi`/uTLS 伪造
- [JA4 Fingerprinting](./01-recipes/network/ja4_fingerprinting/) - 新一代 JA4+ 指纹族系深度解析

### 🛡️ [Anti-Detection - 反检测与对抗](./01-recipes/anti-detection/)
绕过各类移动端风控与环境检测机制，包括反调试、反 Hook、设备完整性与硬件证明。

- [Frida Anti Debugging](./01-recipes/anti-detection/frida_anti_debugging/) - Frida 特征检测与全维度反调试绕过
- [Xposed Anti Debugging](./01-recipes/anti-detection/xposed_anti_debugging/) - Xposed / LSPosed 检测机制与隐藏对抗
- [Play Integrity & Key Attestation](./01-recipes/anti-detection/play_integrity_and_key_attestation/) - Play Integrity 与 TEE 硬件密钥证明深度对抗
- [App Hardening Identification](./01-recipes/anti-detection/app_hardening_identification/) - 主流商业加固厂商特征识别
- [Device Fingerprinting & Bypass](./01-recipes/anti-detection/device_fingerprinting_and_bypass/) - 设备指纹采集链路与改机伪造
- [Captcha Bypassing](./01-recipes/anti-detection/captcha_bypassing_techniques/) - 移动端滑块、点选与行为验证码机制分析
- [Mobile App Security & Anti Bot](./01-recipes/anti-detection/mobile_app_sec_and_anti_bot/) - 移动应用安全体系与反机器人风控架构

### 📦 [Unpacking - 脱壳与修复](./01-recipes/unpacking/)
处理 DEX 加壳、函数抽取壳与 Native SO 混淆加固的脱壳和修复。

- [Unpacking](./01-recipes/unpacking/un-packing/) - Android 应用脱壳技术演进与通用原理
- [Frida Unpacking & SO Fixing](./01-recipes/unpacking/frida_unpacking_and_so_fixing/) - Frida 内存脱壳与 SoFixer 重建修复实战
- [SO Obfuscation Deobfuscation](./01-recipes/unpacking/so_obfuscation_deobfuscation/) - SO 二进制混淆分析与反混淆还原
- [SO String Deobfuscation](./01-recipes/unpacking/so_string_deobfuscation/) - SO `.init_array` 与栈字符串自动解密

### 🔬 [Analysis - 分析与反混淆](./01-recipes/analysis/)
标准化分析方法论、内核无痕追踪、编译器/虚拟机级混淆还原与 AI 辅助逆向。

- [RE Workflow](./01-recipes/analysis/re_workflow/) - 标准化 Android 逆向工程分析工作流
- [Static Analysis Deep Dive](./01-recipes/analysis/static_analysis_deep_dive/) - 静态分析深度实战方法论
- [Dynamic Analysis Deep Dive](./01-recipes/analysis/dynamic_analysis_deep_dive/) - 动态调试与运行时行为探索深度实战
- [eBPF Android Reversing](./01-recipes/analysis/ebpf_android_reversing/) - eBPF 内核级隐蔽追踪逆向实战
- [OLLVM Deobfuscation](./01-recipes/analysis/ollvm_deobfuscation/) - OLLVM (CFF/BCF/SUB/MBA) 深度反混淆实战
- [VMP Analysis](./01-recipes/analysis/vmp_analysis/) - Native VMP 虚拟机保护逆向与指令追踪
- [LLM-Assisted Deobfuscation](./01-recipes/analysis/llm_assisted_deobfuscation/) - AI/LLM 辅助逆向反混淆与 Anti-Agent 对抗实战（含靶场）
- [Native String Obfuscation](./01-recipes/analysis/native_string_obfuscation/) - Native 层编译期字符串加密识别与还原
- [JS Obfuscator](./01-recipes/analysis/js_obfuscator/) - Hybrid App 中 OB 混淆 JS 代码还原
- [JS VMP](./01-recipes/analysis/js_vmp/) - JavaScript 虚拟机保护 (JSVMP) 逆向分析

### ⚙️ [Native - JNI 与 SO 开发](./01-recipes/native/)
从正向开发视角理解 JNI 桥接协议与动态库编译加载链路。

- [JNI Development](./01-recipes/native/jni_development/) - JNI 静态/动态注册、签名规则与跨层交互原理
- [SO Compilation](./01-recipes/native/so_compilation/) - Android NDK/CMake 编译交叉构建与加载机制

### 🤖 [Automation - 自动化与规模化](./01-recipes/automation/)
将单点逆向成果转化为可高并发稳定运行的生产级采集与调度集群。

- [Automation & Device Farming](./01-recipes/automation/automation_and_device_farming/) - 真机群控系统架构与任务编排
- [Dial Up Proxy Pools](./01-recipes/automation/dial_up_proxy_pools/) - ADSL/4G/5G 动态住宅代理池构建
- [Proxy Pool Design](./01-recipes/automation/proxy_pool_design/) - 高可用代理池评分调度与 Scrapy 集成
- [Scrapy](./01-recipes/automation/scrapy/) - Scrapy 异步爬虫框架核心架构速查
- [Scrapy Redis Distributed](./01-recipes/automation/scrapy_redis_distributed/) - 基于 Scrapy-Redis 的分布式集群实践
- [Docker Deployment](./01-recipes/automation/docker_deployment/) - Docker 与 Kubernetes 容器化部署实战
- [Virtualization & Containers](./01-recipes/automation/virtualization_and_containers/) - 云手机、Redroid 容器化与虚拟化架构
- [Web Anti Scraping](./01-recipes/automation/web_anti_scraping/) - 跨端通用反爬虫体系与对抗全景

### 📝 [Scripts - 即用脚本](./01-recipes/scripts/)
开箱即用的实战代码片段与仿真辅助模板。

- [Frida Common Scripts](./01-recipes/scripts/frida_common_scripts/) - Frida 高频通杀脚本大全（加解密/网络/定位/绕过）
- [Native Hooking](./01-recipes/scripts/native_hooking/) - Frida Native 层 Inline Hook、PLT/GOT 与 Stalker 模式集
- [eBPF Scripts](./01-recipes/scripts/ebpf_scripts/) - eBPF / bpftrace / eCapture 常用逆向追踪脚本集
- [Objection Snippets](./01-recipes/scripts/objection_snippets/) - Objection 无代码内存漫游与快速审计指令集
- [Automation Scripts](./01-recipes/scripts/automation_scripts/) - ADB / UIAutomator / RPC 自动化控制脚本集
- [C For Emulation](./01-recipes/scripts/c_for_emulation/) - 使用纯 C/Unidbg 移植与离线仿真核心算法

---

## 🔨 Tools

工具使用指南与底层架构实现剖析（共 **15 篇**）。

### ⚡ [Dynamic - 动态分析工具](./02-tools/dynamic/)
- [Frida Guide](./02-tools/dynamic/frida_guide/) - Frida 命令行与 JavaScript API 完整使用指南
- [Frida Internals](./02-tools/dynamic/frida_internals/) - Frida 注入机制、Gum 引擎与内部架构原理
- [Xposed Guide](./02-tools/dynamic/xposed_guide/) - Xposed / Zygisk-LSPosed 模块开发与使用指南
- [Xposed Internals](./02-tools/dynamic/xposed_internals/) - ART 方法替换与 Xposed/LSPosed 底层 Hook 原理
- [Unidbg Guide](./02-tools/dynamic/unidbg_guide/) - Unidbg 模拟执行与 JNI 补环境实战指南
- [Unidbg Internals](./02-tools/dynamic/unidbg_internals/) - Unicorn 引擎封装、虚拟内存与 Syscall 分发原理
- [KernelSU Guide](./02-tools/dynamic/kernelsu_guide/) - 内核级 Root 方案 KernelSU 安装、GKI 刷写与模块管理
- [KernelSU Internals](./02-tools/dynamic/kernelsu_internals/) - KernelSU 内核 kprobe 提权、OverlayFS 与安全模型剖析
- [eBPF Guide](./02-tools/dynamic/ebpf_guide/) - Android eBPF 环境搭建与内核态/用户态追踪指南
- [eBPF Internals](./02-tools/dynamic/ebpf_internals/) - eBPF 验证器、JIT 编译器、Maps 与 Uprobe 实现原理

### 🔍 [Static - 静态分析工具](./02-tools/static/)
- [JADX Guide](./02-tools/static/jadx_guide/) - JADX 反编译引擎、反混淆配置与 `jadx-script` 自动化指南
- [IDA Pro Guide](./02-tools/static/ida_pro_guide/) - IDA Pro 反汇编、F5 伪代码重构与 IDAPython 实战指南
- [Ghidra Guide](./02-tools/static/ghidra_guide/) - Ghidra P-Code 中间语言分析与脚本自动化指南
- [Radare2 Guide](./02-tools/static/radare2_guide/) - Radare2 / rizin 命令行二进制分析工作流指南

### 📋 [Cheatsheets - 速查表](./02-tools/cheatsheets/)
- [ADB Cheatsheet](./02-tools/cheatsheets/adb_cheatsheet/) - ADB 调试、包管理、端口转发与系统属性速查手册

---

## 📚 Case Studies

真实行业场景与跨平台引擎的深度综合案例分析（共 **9 篇**）。

- [Anti Analysis Techniques](./03-case-studies/case_anti_analysis_techniques/) - 高强度反调试、反注入与自校验综合对抗案例
- [Music Apps](./03-case-studies/case_music_apps/) - 音乐流媒体 App 私有协议与音频加密还原案例
- [Social Media & Anti Bot](./03-case-studies/case_social_media_and_anti_bot/) - 头部社交平台设备风控与签名体系分析案例
- [App Encryption](./03-case-studies/case_study_app_encryption/) - 端到端请求体加密与混合密钥保护逆向案例
- [Video Apps & DRM](./03-case-studies/case_video_apps_and_drm/) - 视频流媒体播放链路与 Widevine DRM 保护分析案例
- [Unity Games (Il2Cpp)](./03-case-studies/case_unity_games/) - Unity IL2CPP 元数据恢复与游戏逻辑逆向案例
- [Flutter Apps](./03-case-studies/case_flutter_apps/) - Flutter Dart AOT (`libapp.so`) 符号恢复与抓包 Hook 案例
- [React Native (Hermes) & KMP](./03-case-studies/case_react_native_and_kmp/) - Hermes HBC 字节码反编译、JSI/TurboModules Hook 与 Kotlin 协程/KMP 还原案例
- [Malware Analysis](./03-case-studies/case_malware_analysis/) - Android 银行木马动态脱壳、C2 协议与行为取证案例

---

## 📖 Reference

体系化底层理论参考与大数据工程基建（共 **34 篇**）。

### 📱 [Foundations - 基础知识](./04-reference/foundations/)
Android 系统架构、文件格式、编译运行时与安全机制演进（16 篇）。

- [APK Structure](./04-reference/foundations/apk_structure/) - APK 打包签名（V1/V2/V3/V4）与内部结构详解
- [Android Components](./04-reference/foundations/android_components/) - 四大组件生命周期与逆向入口定位
- [Android Manifest](./04-reference/foundations/android_manifest/) - 二进制 AXML 格式与 `AndroidManifest.xml` 深度解析
- [DEX Format](./04-reference/foundations/dex_format/) - DEX 字节码文件头、索引区与指令编码详解
- [Smali Syntax](./04-reference/foundations/smali_syntax/) - Dalvik 寄存器模型与 Smali 语法完整速查
- [SO ELF Format](./04-reference/foundations/so_elf_format/) - ELF 段表/节表、动态链接（PLT/GOT）与重定位解析
- [ART Runtime](./04-reference/foundations/art_runtime/) - ART 虚拟机类加载、`ArtMethod`、OAT/JIT 编译机制
- [Binder IPC](./04-reference/foundations/binder_ipc/) - Android Binder 驱动跨进程通信模型与拦截点
- [SELinux](./04-reference/foundations/selinux/) - SELinux 强制访问控制策略语法与逆向排障
- [Boot Image & GKI](./04-reference/foundations/boot_image_and_gki/) - Boot 镜像解包重打包与 GKI 通用内核架构
- [Android Version Security Evolution](./04-reference/foundations/android_version_security_evolution/) - Android 4.4 至 Android 15 安全防护演进与逆向适配全景
- [ARM Assembly](./04-reference/foundations/arm_assembly/) - ARM / ARM64 (AArch64) 寄存器、调用约定与核心指令
- [x86 & ARM Assembly Basics](./04-reference/foundations/x86_and_arm_assembly_basics/) - x86_64 与 ARM 跨架构汇编对照基础
- [Binary Analysis Toolkit](./04-reference/foundations/binary_analysis_toolkit/) - Capstone / Keystone / Unicorn / LIEF / Frida 二进制工具链
- [Android Studio Debug Tools](./04-reference/foundations/android_studio_debug_tools/) - Android Studio / LLDB / Layout Inspector 调试套件
- [TOTP](./04-reference/foundations/totp/) - HOTP/TOTP 动态口令 RFC 算法原理与逆向提取

### 🚀 [Advanced - 高级主题](./04-reference/advanced/)
系统定制、内核/框架源码原理与高强度编译器对抗（8 篇）。

- [Junk Code & OLLVM Obfuscation](./04-reference/advanced/junk_code_and_ollvm_obfuscation/) - 花指令构造消解与 OLLVM 编译期混淆底层原理
- [SO Anti Debugging & Obfuscation](./04-reference/advanced/so_anti_debugging_and_obfuscation/) - Native 层 ptrace/时间差反调试与段加密保护机制
- [SO Runtime Emulation](./04-reference/advanced/so_runtime_emulation/) - 基于 Unicorn / QEMU / AndroidNativeEmu 的离线仿真架构
- [Magisk & LSPosed Internals](./04-reference/advanced/magisk_lsposed_internals/) - Magisk Zygisk 注入、Mount Namespace 与 LSPosed 源码剖析
- [Android Sandbox Implementation](./04-reference/advanced/android_sandbox_implementation/) - UID/SELinux/Seccomp 应用沙箱与免 Root 虚拟沙箱实现
- [AOSP & System Customization](./04-reference/advanced/aosp_and_system_customization/) - AOSP 源码拉取编译与内置脱壳/追踪能力定制
- [AOSP Device Modification](./04-reference/advanced/aosp_device_modification/) - AOSP 系统级深度改机与硬件指纹底层抹除
- [Minimal Android Rootfs](./04-reference/advanced/minimal_android_rootfs/) - 构建极简 Android RootFS 容器以运行 Native 目标程序

### 🔩 [Engineering - 工程化与大数据](./04-reference/engineering/)
规模化采集架构、风控 SDK 正向设计与海量数据处理生态（10 篇）。

- [Automation vs API Reverse](./04-reference/engineering/automation_vs_api_reverse/) - UI 群控与协议级 API 逆向的 ROI 与技术选型指南
- [Risk Control SDK Build Guide](./04-reference/engineering/risk_control_sdk_build_guide/) - 从零构建高强度移动端风控 SDK（配套 `playground/` 源码）
- [Frameworks & Middleware](./04-reference/engineering/frameworks_and_middleware/) - Spring Boot / RPC 等工程中间件集成指南
- [Message Queues](./04-reference/engineering/message_queues/) - 消息队列在签名 RPC 削峰与分布式采集调度中的实战
- [Redis](./04-reference/engineering/redis/) - Redis 高频数据结构、分布式锁与去重布隆过滤器速查
- **[Data Analysis - 数据分析子专题](./04-reference/engineering/data-analysis/)**：
  - [Data Warehousing & Processing](./04-reference/engineering/data-analysis/data_warehousing_and_processing/) - ODS-ADS 数仓分层、现代湖仓 (Iceberg/Paimon) 与实时列式 OLAP (ClickHouse/DuckDB)
  - [Message Queues Deep Dive](./04-reference/engineering/data-analysis/message_queues/) - Kafka / RabbitMQ / RocketMQ 集群架构深度剖析
  - [Apache Flink](./04-reference/engineering/data-analysis/flink/) - Flink 实时流计算与状态管理
  - [Apache Spark](./04-reference/engineering/data-analysis/spark/) - Spark RDD/SQL 大规模批处理
  - [Apache Hive](./04-reference/engineering/data-analysis/hive/) - Hive 离线数据仓库建模与查询优化
  - [Apache HBase](./04-reference/engineering/data-analysis/hbase/) - HBase 海量宽表存储与 RowKey 设计

---

## 📎 [Appendix - 附录](./05-appendix/)

社区开源生态、顶会论文、视频频道、靶场与全书索引（6 篇）。

- [Academic Papers & Channels](./05-appendix/academic_papers_and_channels/) - **NEW!** 顶会论文（S&P/USENIX/CCS/CHES）、硬核视频频道与 Dojo 研究站点精读全景
- [Github Projects](./05-appendix/github_projects/) - 逆向工程精选 GitHub 开源工具与仓库大全（含 2024–2026 前沿生态）
- [Learning Resources](./05-appendix/learning_resources/) - 经典书籍、已核验论文、优质博客与课程汇总
- [CTF Platforms](./05-appendix/ctf_platforms/) - Android 与二进制逆向 CTF 演练平台推荐
- [Glossary](./05-appendix/glossary/) - 逆向工程核心术语中英对照词典
- [Numbering System](./05-appendix/numbering/) - 本书 `Q/R/T/C/F/A/E/X` 配方编号索引系统 (v2.3)

---

## 🎯 快速导航

### 我想...

- **抓包分析 HTTPS 或无 Schema 还原 Protobuf / gRPC** → [Network Sniffing](./01-recipes/network/network_sniffing/) / [Protobuf & gRPC Reversing](./01-recipes/network/protobuf_and_grpc_reversing/)
- **破解白盒 AES/SM4 查表密钥** → [White-Box Crypto & DFA](./01-recipes/network/whitebox_crypto_and_dfa/)
- **逆向 React Native Hermes 字节码或 Flutter / Unity** → [React Native & KMP](./03-case-studies/case_react_native_and_kmp/) / [Flutter](./03-case-studies/case_flutter_apps/) / [Unity](./03-case-studies/case_unity_games/)
- **静态反编译 APK 查看 Java 代码** → [JADX Guide](./02-tools/static/jadx_guide/)
- **绕过 Frida 反调试检测** → [Frida Anti Debugging](./01-recipes/anti-detection/frida_anti_debugging/)
- **突破 Play Integrity 与硬件密钥证明** → [Play Integrity & Key Attestation](./01-recipes/anti-detection/play_integrity_and_key_attestation/)
- **脱壳加固应用与修复 SO** → [Frida Unpacking & SO Fixing](./01-recipes/unpacking/frida_unpacking_and_so_fixing/)
- **还原 OLLVM 混淆或挑战 AI 反混淆** → [OLLVM Deobfuscation](./01-recipes/analysis/ollvm_deobfuscation/) / [LLM-Assisted Deobfuscation](./01-recipes/analysis/llm_assisted_deobfuscation/)
- **使用 KernelSU 与 eBPF 无痕抓取明文流量** → [KernelSU Guide](./02-tools/dynamic/kernelsu_guide/) / [eBPF Guide](./02-tools/dynamic/ebpf_guide/)
- **跟进顶会论文、硬核 YouTube/B站频道与练习站点** → [Academic Papers & Channels](./05-appendix/academic_papers_and_channels/)

---

**Happy Hacking! 🚀**
