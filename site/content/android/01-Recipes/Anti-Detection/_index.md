---
title: "反检测对抗"
date: 2025-05-30
tags: ["反检测", "Android", "Play Integrity", "Key Attestation", "Root检测"]
weight: 30
---

本节专注于 Android 应用中各类检测与防护机制的分析与绕过。内容涵盖调试器与注入框架隐藏、Play Integrity 与 TEE 硬件密钥证明、设备指纹伪造、验证码突破以及应用加固识别等攻防对抗技术。

## 章节导航

### 调试与注入检测绕过
- [绕过 App 对 Frida 的检测](frida_anti_debugging/) - 分析端口、MAPS、D-Bus、线程名与 Inline Hook 等 Frida 检测手段与绕过方案
- [绕过 App 对 Xposed 的检测](xposed_anti_debugging/) - 分析栈回溯、ClassLoader 与 Zygisk-LSPosed 隐藏对抗机制

### 设备完整性与环境对抗
- [Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗](play_integrity_and_key_attestation/) - SafetyNet 到 Play Integrity 演进、TEE X.509 扩展链解析与 TrickyStore/PIF 攻防剖析
- [设备指纹技术深度解析与绕过策略](device_fingerprinting_and_bypass/) - 软硬件唯一标识符采集链路与系统级改机对抗
- [主流应用加固厂商及其特征识别](app_hardening_identification/) - 识别梆梆、爱加密、360、腾讯乐固、网易易盾等加固方案特征

### 风控与人机验证
- [验证码绕过技术：滑块与点选篇](captcha_bypassing_techniques/) - 轨迹动力学模拟与滑块/点选验证码识别突破
- [移动端安全与风控技术](mobile_app_sec_and_anti_bot/) - 移动端行为风控体系、传感器校验与反机器人对抗策略
