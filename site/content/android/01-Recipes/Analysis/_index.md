---
title: "分析技术"
date: 2025-05-20
tags: ["Android", "动态分析", "静态分析", "反混淆", "OLLVM", "VMP", "eBPF", "LLM"]
weight: 10
---

本节系统介绍 Android 逆向工程的核心分析方法论与高阶混淆对抗配方，涵盖标准化工作流、动静态深度结合、内核态 eBPF 隐蔽追踪、OLLVM 与 VMP 还原以及 AI/LLM 辅助反混淆实战。

## 章节导航

### 方法论与运行时追踪
- [逆向工程完整工作流程](re_workflow/) - 从目标信息收集、抓包定位到算法还原的标准化闭环
- [静态分析深入](static_analysis_deep_dive/) - 结合 JADX、IDA Pro 与交叉引用构建程序调用全景图
- [使用动态分析验证和探索 Android App 的运行时行为](dynamic_analysis_deep_dive/) - 深入运行时动态插桩、内存漫游与验证方法论
- [eBPF Android 逆向实战](ebpf_android_reversing/) - 利用内核级 eBPF 无痕追踪系统调用、SSL 明文与 Native 函数

### 混淆与虚拟机保护还原
- [OLLVM 反混淆实战](ollvm_deobfuscation/) - 对抗控制流平坦化 (CFF)、虚假控制流 (BCF) 与指令替换/MBA 的完整工具链
- [VMP 逆向工程实战](vmp_analysis/) - Native 虚拟机保护架构识别、Handler 追踪与语义重构
- [AI / LLM 辅助逆向工程与反混淆对抗实战](llm_assisted_deobfuscation/) - MCP 自动化逆向工作流、四维混淆能力边界与 Anti-Agent 蜜罐对抗（配套仓库靶场）
- [Native 层字符串混淆与逆向](native_string_obfuscation/) - 编译期加密字符串与 `.init_array` 解密例程还原
- [JavaScript Obfuscator (OB 混淆) 分析](js_obfuscator/) - Hybrid / 小程序内嵌 OB 混淆 JS 代码的 AST 还原
- [JavaScript VMP 逆向工程](js_vmp/) - JS 字节码虚拟机保护方案的插桩日志分析与算法还原

> **关联导航**：如需查阅网络协议抓包与请求签名还原，请前往 [网络分析](../network/network_sniffing/)、[密码学分析](../network/crypto_analysis/) 与 [App 加密通信分析案例](../../03-case-studies/case_study_app_encryption/)。
