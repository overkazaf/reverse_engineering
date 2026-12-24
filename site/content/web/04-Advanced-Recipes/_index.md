---
title: "进阶配方 - Advanced Recipes"
date: 2025-07-20
lastmod: 2026-12-24
tags: ["Web", "反混淆", "Webpack", "JSVMP", "Protobuf", "WebAssembly", "浏览器指纹", "反爬虫"]
weight: 40
---

本章聚焦现代高强度 Web 安全与反爬对抗深水区，涵盖现代打包器（Webpack / Vite）模块劫持与 JSRPC、AST 反混淆、JavaScript 虚拟机保护 (JSVMP)、WebAssembly 与二进制协议（Protobuf / gRPC-Web / 流式接口）逆向、全栈设备硬件与网络层指纹对抗（Canvas / WebGL / WebGPU / AudioContext / Client Hints / WebRTC / TLS / HTTP2&3），以及商业验证码与前端加固突破策略。

## 章节导航

### 代码保护、打包器与虚拟机逆向
- [Webpack / Vite 现代打包器逆向与 JSRPC 实战](webpack_and_bundler_reversing/) - Chunk Push 寄生劫持 `__webpack_require__`、动态最小依赖图扣包与多路复用 WebSocket JSRPC 免补环境架构
- [JavaScript 反混淆实战](javascript_deobfuscation/) - 字符串数组解密、控制流平坦化恢复与死代码剪枝的 AST 实战
- [JavaScript VM 保护 (JSVMP)](javascript_vm_protection/) - 栈式/寄存器式 JSVMP 解释器识别、插桩日志法与字节码指令还原
- [WebAssembly 逆向实战](webassembly_reversing/) - `wasm2wat`/`wasm-decompile` 静态反编译、内存断点调试与导出函数调用
- [前端加固技术分析](frontend_hardening/) - 商业前端加固、代码完整性自校验、环境探测与防篡改对抗

### 多维指纹与协议层对抗
- [浏览器指纹综述](browser_fingerprinting/) - 浏览器软硬件特征采集维度、熵值计算与一致性伪装策略
- [Canvas 指纹原理与伪装](canvas_fingerprinting/) - 2D/WebGL 渲染差异成因、噪声注入检测与真实指纹池复刻
- [WebGL / WebGPU、AudioContext 与 Client Hints 硬件指纹](webgl_audio_and_hardware_fingerprinting/) - 高熵图形/离线音频浮点指纹、`Sec-CH-UA-*` 双向核验、随机噪声测谎对抗与确定性微扰
- [WebRTC 指纹与 IP 防泄漏](webrtc_fingerprinting/) - STUN/ICE 候选地址探测原理与代理环境下真实 IP 保护
- [TLS 指纹识别与模拟](tls_fingerprinting/) - JA3/JA4/Akamai 指纹校验机制与 `curl_cffi` / `cycletls` / 定制内核绕过
- [HTTP/2 与 HTTP/3 逆向挑战](http2_http3/) - H2 帧顺序指纹 (SETTINGS/WINDOW_UPDATE) 与 QUIC/HTTP3 抓包模拟
- [Web 二进制协议 (Protobuf / gRPC-Web) 与流式接口逆向](protobuf_and_grpc_web_reversing/) - gRPC-Web 5 字节帧拆解、前端 JS 提取 `.proto`、无 Schema 盲解与 Fetch `ReadableStream` 无损拦截

### 风控体系、验证码与浏览器安全策略
- [反爬虫系统深度剖析](anti_scraping_deep_dive/) - 现代 WAF 与业务风控的多层评分模型、行为轨迹与风控降级机制
- [验证码绕过全攻略](captcha_bypass/) - 图形、滑块、点选、旋转与无感行为验证码的协议分析与轨迹生成
- [CSP 内容安全策略绕过](csp_bypass/) - Content-Security-Policy 指令机制与脚本注入调试绕过方案
- [PWA 与 Service Worker 逆向](pwa_service_worker/) - Service Worker 后台请求劫持、离线缓存加密与调试技巧
