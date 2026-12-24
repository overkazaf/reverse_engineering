---
title: "网络分析"
date: 2025-03-14
lastmod: 2026-12-24
tags: ["网络分析", "加密", "Android", "抓包", "Protobuf", "gRPC", "白盒密码"]
weight: 30
---

本节聚焦 Android 应用的网络层与协议层深度安全分析，涵盖流量抓包、二进制序列化协议（Protobuf / gRPC / Thrift）Schema 还原、常规与白盒密码（White-Box AES/SM4）密钥分析，以及新一代 TLS/QUIC 指纹识别技术。掌握这些技术是理解现代移动客户端通信架构与评估端侧密码强度的关键。

## 章节导航

### 流量捕获与二进制协议逆向
- [抓包分析 Android 应用的网络流量](network_sniffing) - 网络抓包的环境搭建、证书安装与常见问题排查
- [Protobuf、gRPC 与私有二进制序列化协议逆向实战](protobuf_and_grpc_reversing) - **(`R43`)** Protobuf Wire Format 与 gRPC 5 字节帧拆解、动静态 `.proto` Schema 提取及零依赖盲解推导器实战

### 加密密钥提取与白盒密码分析
- [分析并提取 Android 应用的加密密钥](crypto_analysis) - 定位并提取应用运行时使用的标准对称/非对称加密密钥
- [白盒密码学 (White-Box AES/SM4) 逆向、侧信道 (DCA) 与差分故障攻击 (DFA) 实战](whitebox_crypto_and_dfa) - **(`R44`)** Chow 白盒查表与双射编码原理、DCA 软件侧信道及第 9 轮 DFA 毫秒级主密钥还原实战

### TLS 指纹识别
- [JA3 TLS 指纹识别技术详解](ja3_fingerprinting) - JA3 指纹的原理、生成方式与检测应用
- [JA4+ TLS/QUIC 指纹识别技术详解](ja4_fingerprinting) - 新一代 JA4+ 指纹体系的技术细节与实践
- [使用 TLS 指纹识别检测和绕过应用指纹](tls_fingerprinting_guide) - TLS 指纹的检测机制与绕过策略
