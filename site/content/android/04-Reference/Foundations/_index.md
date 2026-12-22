---
title: "基础知识"
date: 2024-06-23
tags: ["Smali", "基础知识", "Android", "DEX", "ELF", "ART"]
weight: 30
---

本章汇总了 Android 逆向工程所需的底层基础知识，涵盖应用包结构、字节码与 ELF 格式、运行时机制、内核安全演进与汇编指令集。扎实的系统底层认知是应对高强度混淆与版本限制的核心壁垒。

## 章节导航

### Android 应用与字节码基础
- [APK 文件结构详解](apk_structure/) - APK 归档布局、资源编译与 V1/V2/V3/V4 签名校验体系
- [Android 四大组件](android_components/) - Activity、Service、BroadcastReceiver、ContentProvider 生命周期与逆向切入点
- [AndroidManifest.xml 深度解析](android_manifest/) - 二进制 AXML 解析、入口识别、权限与导出组件审计
- [DEX 文件格式](dex_format/) - Dalvik Executable 头部、常量池索引与类方法结构逐字节拆解
- [Smali 语法速查](smali_syntax/) - Dalvik 寄存器模型、类型描述符与核心字节码指令速查

### 运行时、内核与版本安全机制
- [Android Runtime (ART) 运行时机制](art_runtime/) - 类加载双亲委派、`ArtMethod` 内存布局与 AOT/JIT/OAT 编译管线
- [Binder IPC 机制](binder_ipc/) - Android 跨进程通信驱动模型、AIDL 序列化与系统服务拦截点
- [SELinux 安全策略](selinux/) - Android 强制访问控制域转换、AVC 拒绝日志诊断与策略定制
- [Boot Image 与 GKI](boot_image_and_gki/) - Boot/Init_boot 镜像格式解析与 Android GKI 通用内核架构
- [Android 版本安全演进全景](android_version_security_evolution/) - Android 4.4 至 Android 15 历代安全强化（证书限制、灰名单、XOM、16KB 页、MTE）与逆向适配方案

### 汇编与 Native 二进制基石
- [ARM 汇编入门 (Android Native)](arm_assembly/) - ARM32 / ARM64 (AArch64) 寄存器约定、栈帧布局与高频指令解析
- [x86 与 ARM 汇编基础](x86_and_arm_assembly_basics/) - x86_64 与 ARM 跨平台汇编语法与调用约定对照
- [SO (ELF) 文件格式](so_elf_format/) - 共享库 ELF Header、Program/Section 表、PLT/GOT 动态链接与 `.init_array`
- [二进制分析工具链](binary_analysis_toolkit/) - Capstone、Keystone、Unicorn、LIEF 等现代二进制处理基础设施

### 辅助调试与认证基础
- [Android Studio 调试工具集](android_studio_debug_tools/) - Android Studio 内置 Profiler、LLDB 与调试辅助套件
- [TOTP 时间同步动态验证码](totp/) - RFC 6238 动态口令数学原理与双因素认证密钥逆向提取
