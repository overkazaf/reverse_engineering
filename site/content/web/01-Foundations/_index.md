---
title: "基础知识 - Foundations"
date: 2025-07-20
tags: ["Web", "HTTP", "JavaScript", "浏览器架构", "WebAssembly", "TLS"]
weight: 10
---

本章系统梳理 Web 逆向工程所需的底层理论基石，涵盖网络传输与加密握手协议、现代浏览器多进程渲染与执行架构、JavaScript 语言运行时与事件循环机制，以及 WebAssembly 二进制格式。理解这些底层机制是看穿复杂前端保护与反调试陷阱的前提。

## 章节导航

### 网络与传输层协议
- [HTTP/HTTPS 协议](http_https_protocol/) - 请求/响应报文结构、状态码、连接复用与核心 Header 语义
- [TLS/SSL 握手详解](tls_ssl_handshake/) - TLS 1.2 / 1.3 握手协商流程、密钥交换机制与证书信任链校验
- [CORS 与同源策略](cors_and_same_origin_policy/) - 浏览器同源安全边界、预检请求机制与本地复现跨域排障
- [Web API 与 Ajax](web_api_and_ajax/) - `XMLHttpRequest`、`Fetch API` 与 `WebSocket` 底层发包链路与拦截点

### 浏览器与客户端存储
- [浏览器架构](browser_architecture/) - Chromium 多进程模型、Blink 渲染管线与网络栈协作机制
- [DOM 与 BOM](dom_and_bom/) - 文档对象模型、浏览器宿主环境对象与风控指纹常用检测属性
- [Cookie 与 Storage](cookie_and_storage/) - `Cookie`、`localStorage`、`sessionStorage` 与 `IndexedDB` 状态持久化与追踪

### JavaScript 与 WebAssembly 运行时
- [JavaScript 核心基础](javascript_basics/) - 词法作用域、闭包捕获、原型链继承与高阶函数在混淆代码中的形态
- [JavaScript 执行机制](javascript_execution_mechanism/) - 调用栈、宏任务/微任务事件循环与 V8 Ignition/TurboFan 编译流水线
- [WebAssembly 基础](webassembly_basics/) - Wasm 栈式虚拟机设计、二进制模块结构与 JS/Wasm 内存互操作
