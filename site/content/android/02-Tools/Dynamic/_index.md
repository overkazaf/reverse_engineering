---
title: "动态分析工具"
date: 2024-08-02
tags: ["Android", "动态分析", "Frida", "Xposed", "KernelSU", "eBPF", "Unidbg"]
weight: 30
---

本节介绍 Android 逆向工程中主流的动态分析工具，包括用户态 Hook 框架、离线模拟执行引擎、内核级 Root 与无痕追踪工具。每个核心工具均提供「实战使用指南」与「底层实现原理」双篇联动。

## 章节导航

### Frida
- [Frida 常用命令与脚本 API 大全](frida_guide/) - Frida 命令行工具与 Java/Native JavaScript API 完整使用指南
- [Frida 核心模块与实现原理](frida_internals/) - 深入剖析 Frida 注入流程、frida-gum 插桩引擎与通信架构

### Unidbg
- [Unidbg 使用指南](unidbg_guide/) - 基于 Unicorn 的 Android Native 离线模拟执行与 JNI 补环境教程
- [Unidbg 内部原理](unidbg_internals/) - Unidbg 内存管理、ELF 加载器与虚拟系统调用分发原理

### Xposed / LSPosed
- [Xposed/LSPosed 使用指南](xposed_guide/) - Xposed API 及现代 Zygisk-LSPosed 模块开发与配置
- [Xposed 内部原理](xposed_internals/) - ART `ArtMethod` 入口替换与 Hook 跳板底层实现机制

### KernelSU & Magisk
- [KernelSU 使用指南](kernelsu_guide/) - 基于内核态的现代 Root 方案 KernelSU 刷写、GKI 适配与模块管理
- [KernelSU 内部原理](kernelsu_internals/) - KernelSU 内核 `kprobe` 权限授予、OverlayFS 模块挂载与隐藏模型
- [Magisk 与 LSPosed 内部原理](../../04-reference/advanced/magisk_lsposed_internals/) - Magisk 启动挂载、Zygisk 注入与 DenyList/Shamiko 底层机制

### eBPF
- [eBPF 使用指南](ebpf_guide/) - 利用 eBPF / bpftrace / eCapture 进行 Android 内核级无痕追踪
- [eBPF 内部原理](ebpf_internals/) - eBPF 字节码虚拟机、验证器 (Verifier)、JIT 与 Maps 通信底层原理
