---
title: "基础配方 - Basic Recipes"
date: 2025-07-20
tags: ["Web", "Hook", "调试", "API逆向", "加密识别", "WebSocket"]
weight: 30
---

本章收录了 Web 逆向工程最核心的 7 个基础实战配方，涵盖从标准化定位工作流、反 `debugger` 调试突破、JavaScript 原型与 `Proxy` 劫持，到 API 签名还原、标准密码学特征识别与 WebSocket 实时协议逆向的完整技能栈。

## 章节导航

### 定位、调试与劫持
- [Web 逆向工程标准化流程](re_workflow/) - 从请求抓包、入口检索、堆栈回溯到补环境/算法扣取的闭环方法论
- [高级调试技术](debugging_techniques/) - 条件断点、XHR/事件断点、无限 `debugger` 绕过与异步调用栈追踪
- [JavaScript Hook 技术](hooking_techniques/) - `Object.defineProperty`、ES6 `Proxy`、函数原型劫持与防 `toString` 检测

### 接口、参数与协议还原
- [API 逆向工程](api_reverse_engineering/) - 请求签名 (`sign`)、时间戳防重放、Token 刷新链路与参数序列化还原
- [加密算法识别](crypto_identification/) - 快速识别 MD5/SHA/HMAC/AES/RSA/SM2/SM4 标准算法与魔改特征
- [动态参数分析](dynamic_parameter_analysis/) - 多步会话关联参数、隐藏表单 Token 与加密 Cookie 生成链路追踪
- [WebSocket 逆向](websocket_reversing/) - WebSocket 握手鉴权、心跳保活与 Protobuf/自定义二进制帧解析
