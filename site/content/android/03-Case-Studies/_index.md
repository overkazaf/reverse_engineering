---
title: "案例研究"
date: 2025-06-08
lastmod: 2026-12-24
tags: ["Android", "实战", "案例分析", "DRM", "风控"]
weight: 20
---

本章收录了 9 个真实 Android 行业场景的深度逆向分析案例，覆盖流媒体、社交风控、跨平台引擎与恶意样本取证。每个案例均串联了抓包、反检测、脱壳修复、算法定位到策略总结的完整实战闭环。

## 章节导航

### 行业应用与协议风控案例
- [音乐 App 案例](case_music_apps/) - 音乐流媒体私有通信协议、VIP 鉴权与加密音频流还原
- [视频 App 与 DRM 案例](case_video_apps_and_drm/) - 视频流分片加密、播放鉴权链路与 Widevine DRM 安全分级剖析
- [社交媒体 App 与风控案例](case_social_media_and_anti_bot/) - 大型社交平台的设备指纹、请求签名与行为风控体系拆解
- [App 加密通信分析案例](case_study_app_encryption/) - 混合加密信道、动态密钥协商与 Native 白盒加密定位还原

### 跨平台引擎技术栈案例
- [Flutter 应用逆向案例](case_flutter_apps/) - Dart AOT (`libapp.so`) 产物结构、BoringSSL 无代理抓包与 Blutter 符号恢复
- [Unity 游戏逆向案例](case_unity_games/) - Unity IL2CPP `global-metadata.dat` 恢复、Il2CppDumper 与资源解密实战
- [React Native (Hermes 字节码) 与 Kotlin Multiplatform 跨平台应用逆向案例](case_react_native_and_kmp/) - Hermes 字节码 (`index.android.bundle`) 结构拆解、新架构 JSI/TurboModules Hook 与 Kotlin 协程/KMP 状态机还原

### 安全对抗与威胁分析案例
- [反分析技术案例](case_anti_analysis_techniques/) - 多层反调试、完整性自校验、反注入与混淆保护的综合拆解
- [安卓银行木马分析案例](case_malware_analysis/) - 真实银行木马样本的沙箱隔离动态脱壳、无障碍劫持机制与 C2 通信还原
