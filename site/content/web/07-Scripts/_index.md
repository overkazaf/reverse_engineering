---
title: "脚本集合 - Scripts"
date: 2025-07-20
tags: ["Web", "Hook脚本", "AST脚本", "Playwright", "加密识别"]
weight: 70
---

本章整理了 Web 逆向分析中最常用的四类开箱即用脚本库，所有代码片段均经过实战打磨，可直接粘贴至浏览器控制台、Tampermonkey 油猴脚本、Babel AST 工程或自动化采集中使用。

## 章节导航

- [JavaScript Hook 脚本库](javascript_hook_scripts/) - `Cookie`、`Header`、`Fetch`/`XHR`、`JSON.stringify`、`eval`、`WebSocket` 与 Canvas 指纹全套拦截定位脚本
- [AST 反混淆脚本库](deobfuscation_scripts/) - 基于 `@babel/parser` 与 `@babel/traverse` 的常量折叠、字符串解密、花指令内联与控制流还原脚本
- [浏览器自动化脚本库](automation_scripts/) - Puppeteer / Playwright 隐身注入、请求拦截改写、并发上下文池与滑块拟人轨迹脚本
- [加密算法自动检测脚本](crypto_detection_scripts/) - 基于 S-Box 魔数、初始化向量特征与 WebCrypto API Hook 的算法一键识别脚本
