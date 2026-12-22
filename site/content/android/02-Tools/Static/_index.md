---
title: "静态分析工具"
date: 2024-11-01
tags: ["Android", "静态分析", "JADX", "Ghidra", "IDA"]
weight: 30
---

本节介绍 Android 逆向工程中核心的静态分析工具，涵盖 DEX/APK Java 反编译器与 Native 二进制反汇编/反编译框架。在不运行目标程序的前提下，精确恢复控制流、交叉引用与伪代码是后续一切动态 Hook 与算法还原的基石。

## 章节导航

- [JADX 静态分析与高级反编译指南](jadx_guide/) - APK/DEX 首选反编译器：反混淆引擎、`jadx-script` 自动化、Frida 片段生成与畸形字节码排障
- [IDA Pro 入门与实战](ida_pro_guide/) - 业界标杆 Native 反汇编器与 Hex-Rays 反编译器操作技巧、类型重建与 IDAPython 脚本
- [Ghidra 入门与实战](ghidra_guide/) - NSA 开源逆向工程框架 Ghidra 的 P-Code 分析、符号恢复与自动化脚本开发
- [Radare2 入门与实战](radare2_guide/) - 极客命令行二进制逆向框架 Radare2 的核心指令与脚本化分析流
