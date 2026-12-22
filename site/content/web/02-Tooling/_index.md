---
title: "工具指南 - Tooling"
date: 2025-07-20
tags: ["Web", "DevTools", "Burp Suite", "Wireshark", "Playwright", "AST", "V8"]
weight: 20
---

工欲善其事，必先利其器。本章全面介绍 Web 逆向工程师日常高频使用的四大类核心工具：浏览器内置调试套件、网络中间人与底层抓包分析器、无头浏览器自动化框架，以及 AST 语法树与 V8 字节码分析利器。

## 章节导航

### 浏览器与 JS 运行时调试
- [浏览器开发者工具 (DevTools)](browser_devtools/) - Chrome DevTools 断点体系、调用栈回溯、Overrides 本地替换与内存面板实战
- [Node.js 调试指南](nodejs_debugging/) - 本地补环境联调、`--inspect` 远程调试与 Chrome DevTools 无缝对接
- [V8 引擎工具](v8_tools/) - `d8` 独立 Shell、Ignition 字节码反汇编、Turbolizer 控制流图与堆内存快照分析
- [AST 抽象语法树工具](ast_tools/) - Babel / Esprima 解析遍历与代码变换重构工具链

### 抓包与协议分析
- [Burp Suite 指南](burp_suite_guide/) - HTTPS 拦截、重放测试、上游 TLS 代理链与 Montoya 自动签名插件
- [Charles Proxy 指南](charles_guide/) - Map Local/Remote、Rewrite 规则重写与跨端 HTTPS 代理配置
- [Fiddler Classic 指南](fiddler_guide/) - AutoResponder 本地映射、Composer 构造器与 FiddlerScript 定制拦截
- [Wireshark 指南](wireshark_guide/) - 网卡层流量捕获、`SSLKEYLOGFILE` 解密 HTTPS/QUIC 与 `tshark` 批量提取

### 浏览器自动化与反检测
- [Puppeteer 与 Playwright](puppeteer_playwright/) - 现代无头浏览器控制、CDP 会话注入与网络请求无缝劫持
- [Selenium 指南](selenium_guide/) - Selenium 4 BiDi 拦截、`webdriver` 特征抹除与无 WebDriver 替代方案对比
