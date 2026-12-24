---
title: "开源项目推荐"
date: 2025-06-08
lastmod: 2026-12-24
type: posts
tags: ["Web", "开源工具", "浏览器指纹", "TLS指纹", "AST反混淆", "RPC", "WebAssembly", "CDP"]
weight: 10
---

# 开源项目推荐

## 概述

本章精选了现代 Web 逆向工程与反爬虫安全研究领域的核心开源生态，涵盖**新一代无特征反检测驱动与定制内核**、**TLS/JA4 与 HTTP/2 协议栈指纹模拟客户端**、**现代打包器解包与 AST 反混淆编译器**、**浏览器长连接 RPC 注入桥接**以及 **WebAssembly 二进制 IR 分析工具链**。

> **理论与实验室联动**：这些开源工具背后的学术原理（如启发 `uTLS` 的 IEEE S&P *The Parrot Is Dead*、驱动反检测演进的 *FP-Scanner* / *FP-Inconsistent*）及配套在线测谎实验室，详见 👉 **[顶会论文、学习频道与实战靶场精读全景](./academic_papers_and_channels.md)**。

---

## 浏览器自动化与反检测内核 (Stealth & Anti-Detect)

| 项目名称 | Stars | 语言 | 简介 | 主要特点与反检测机制 | 安装命令 |
| --------------------------------------------------------------------------------- | ----- | --------------------- | ---------------------------------------------- | ---------------------------------------------------------------------------------------------- | ----------------------------------------------------- |
| **[Playwright](https://github.com/microsoft/playwright)** | 68k+ | TS / Python / Go | 微软开源的跨浏览器自动化与逆向运行时 | • 统一操控 Chromium、Firefox、WebKit<br>• 原生 HAR 录制、路由拦截与多上下文并发<br>• 搭建本地签名 RPC 首选底座 | `npm install playwright`<br>`pip install playwright` |
| **[Puppeteer](https://github.com/puppeteer/puppeteer)** | 89k+ | JavaScript/TypeScript | Google 官方 Chrome/Chromium CDP 自动化库 | • 官方直连 CDP 协议，版本跟进最快<br>• 支持 `evaluateOnNewDocument` 抢先 Hook<br>• 生态插件成熟 | `npm install puppeteer` |
| **[nodriver](https://github.com/ultrafunkamsterdam/nodriver)** | 6k+ | Python | `undetected-chromedriver` 官方新一代继任者 | • **零 WebDriver / Selenium 二进制特征**<br>• 纯异步原生直连 CDP，规避 `Runtime.enable` 常见序列化侧信道探测 | `pip install nodriver` |
| **[Camoufox](https://github.com/daijro/camoufox)** | 4k+ | C++ / Python | 基于 Firefox 源码 C++ 层定制的反检测研究浏览器 | • **引擎 C++ 底层实现指纹轮换与沙箱隔离**（生态演进至 `camoucat`）<br>• 无需 JS 层 `Proxy`/`defineProperty` 篡改，天然免疫原型链测谎<br>• 兼容 Playwright API | `pip install -U camoufox[geoip]` |
| **[fingerprint-suite](https://github.com/apify/fingerprint-suite)** | 2k+ | TypeScript | Apify 开源的真实统计分布指纹生成与注入套件 | • 基于贝叶斯生成网络（Bayesian Network）采样真实软硬件特征组合<br>• 同步对齐 HTTP 请求头（`header-generator`）与 JS API（`fingerprint-injector`） | `npm install fingerprint-generator fingerprint-injector` |
| **[puppeteer-extra-plugin-stealth](https://github.com/berstend/puppeteer-extra)** | 6.5k+ | JavaScript | 经典 Puppeteer JS 层自动化特征抹除插件集 | • 模块化抹除 `navigator.webdriver`、补齐 `chrome.runtime` 等基础特征<br>• 适合阅读源码学习早期反自动化检测点 | `npm install puppeteer-extra-plugin-stealth` |
| **[Selenium](https://github.com/SeleniumHQ/selenium)** | 31k+ | 多语言 | 传统 W3C WebDriver 标准浏览器自动化框架 | • 多语言企业级测试标准<br>• Selenium 4+ 新增 BiDi / CDP 桥接接口 | `pip install selenium` |

**使用场景**: 动态渲染采集、抢先注入 Hook 脚本、搭建真实浏览器环境下的 JSVMP 签名计算节点、抗自动化检测机制研究。

---

## JavaScript 解包与 AST 反混淆 (Deobfuscators & Unbundlers)

| 项目名称 | Stars | 语言 | 简介 | 主要特点 | 安装/使用命令 |
| ------------------------------------------------------------------------------------------- | ----- | ---------- | ---------------------------------------- | ------------------------------------------------------------------------------------ | ------------------------------------------------ |
| **[Babel](https://github.com/babel/babel)** | 43k+ | TypeScript | JavaScript 编译器基础设施与 AST 核心引擎 | • `@babel/parser`、`@babel/traverse`、`@babel/generator` 三剑客<br>• 自定义控制流平坦化还原与死代码剪枝的绝对主力 | `npm install @babel/core @babel/parser` |
| **[webcrack](https://github.com/j4k0xb/webcrack)** | 3.5k+ | TypeScript | Webpack/Browserify 解包与自动化反混淆利器 | • 自动拆解 Webpack 打包并还原原始模块目录树<br>• 内置 `obfuscator.io` 字符串解密与表达式化简 | `npm install -g webcrack` |
| **[Wakaru](https://github.com/pionxzh/wakaru)** | 3k+ | TypeScript | 面向现代前端工程的 JavaScript 反编译器 | • 拆分 Webpack、Vite、esbuild/Bun、Browserify 生产包为独立模块<br>• 高保真将 Babel/SWC/TS 转译产物还原为现代可读 ES6+ 语法 | `npx @wakaru/cli all bundle.js` |
| **[obfuscator-io-deobfuscator](https://github.com/ben-sb/obfuscator-io-deobfuscator)** | 1.3k+ | TypeScript | 专攻 `obfuscator.io` 及其变种的安全静态反混淆器 | • **纯静态 AST 求值（不运行不可信恶意代码）**<br>• 自动识别配置，还原旋转字符串数组、代理函数（Proxy Functions）与控制流平坦化 | `npm install -g obfuscator-io-deobfuscator` |
| **[JsDeObsBench](https://github.com/Ch3nYe/JsDeObsBench)** | 100+ | Python/JS | JavaScript 反混淆基准数据集与语义等价评测框架 | • 涵盖多维混淆变换组合样本集<br>• 自动化测试反混淆产物的语法合法性、输出等价性与圈复杂度降幅 | `git clone https://github.com/Ch3nYe/JsDeObsBench` |
| **[javascript-obfuscator](https://github.com/javascript-obfuscator/javascript-obfuscator)** | 13k+ | TypeScript | 工业界最普及的开源 JavaScript 混淆器 | • 阅读其源码与配置项是编写对应反混淆 AST 插件的最高效捷径<br>• 支持字符串 RC4 加密、控制流平坦化、Self-Defending | `npm install javascript-obfuscator` |
| **[de4js](https://github.com/lelinhtinh/de4js)** | 2k+ | JavaScript | 经典轻量级在线 JS 编码/Packer 解密工具 | • 快速解开 `eval` Packer、JJEncode、AAEncode、JSFuck 等编码层混淆 | 在线版: https://lelinhtinh.github.io/de4js/ |

**使用场景**: Webpack/Vite 巨型生产包模块拆分、字符串数组与控制流平坦化静态还原、辅助大模型阅读局部核心加密模块。

---

## TLS 与 HTTP/2 协议栈指纹模拟客户端 (TLS Impersonation)

当接口签名完全正确，但标准 Python `requests` / Go `net/http` 被边缘 WAF（Cloudflare / Akamai）在握手层直接返回 `403` 时，需使用以下底层协议栈模拟库：

| 项目名称 | Stars | 语言 | 简介 | 主要特点 | 安装/使用命令 |
| -------------------------------------------------------------------- | ----- | -------------- | ---------------------------------------------------- | ------------------------------------------------------------------------------------------ | ------------------------------------------------ |
| **[curl_cffi](https://github.com/lexiforest/curl_cffi)** | 4k+ | Python / C | 基于 `curl-impersonate` (BoringSSL) 的 Python CFFI 客户端 | • 一行参数 `impersonate="chrome"` 完整复刻最新浏览器 **JA3/JA4 与 HTTP/2 Akamai 帧特征**<br>• 支持自定义 JA3/Extra Fingerprints、`asyncio` 并发与 WebSocket | `pip install curl_cffi` |
| **[uTLS](https://github.com/refraction-networking/utls)** | 4.8k+ | Go | Go 标准库 `crypto/tls` 底层协议模仿分支 | • 开放完整 `ClientHello` 报文结构读写与扩展随机重排（Extension Permutation）<br>• 内置主流 Chrome/Firefox/iOS Safari 握手预设模板 | `go get github.com/refraction-networking/utls` |
| **[tls-client](https://github.com/bogdanfinn/tls-client)** | 2.6k+ | Go / Py / Node | 基于 `uTLS` 与定制 `net/http` 的跨语言 HTTP/2 指纹客户端 | • 精细控制 HTTP/2 `SETTINGS`、`WINDOW_UPDATE`、伪头部顺序与 Header 排序<br>• 编译为 C 动态库，提供开箱即用的 Python（`python-tls-client`）与 Node.js 封装 | `go get github.com/bogdanfinn/tls-client` |
| **[curl-impersonate](https://github.com/lwthiker/curl-impersonate)** | 6.5k+ | C | 直接编译链接浏览器原生 BoringSSL / NSS 库的定制 `curl` | • 从根源消除 OpenSSL 协议栈状态机差异（*The Parrot Is Dead* 工程典范）<br>• 支持命令行直接测试验证接口协议层拦截 | `curl_chrome124 https://tls.peet.ws/api/all` |
| **[httpx](https://github.com/encode/httpx)** | 13.5k+ | Python | 现代化 Python 同步/异步 HTTP/1.1 & HTTP/2 客户端 | • API 兼容 `requests`，原生支持 `asyncio` 连接池与 HTTP/2（无强 TLS 风控场景主力） | `pip install "httpx[http2]"` |

```python
# curl_cffi 极简示例：同时对齐现代 Chrome 的 BoringSSL JA4 握手与 HTTP/2 帧指纹
from curl_cffi import requests

resp = requests.get(
    "https://tls.browserleaks.com/json",
    impersonate="chrome",
    timeout=10,
)
print(resp.json().get("ja4"), resp.json().get("akamai_hash"))
```

---

## 浏览器 RPC 注入桥接与底层调试协议 (RPC & CDP)

面对数万行重度混淆的 JSVMP 或高度耦合 DOM/Canvas 指纹的签名函数，通过 RPC 在真实浏览器上下文中直接导出调用是最高效的工程路径：

| 项目名称 | Stars | 语言 | 简介 | 主要特点 | 安装/接入方式 |
| ------------------------------------------------------------------------------------- | ----- | -------------- | ---------------------------------------------- | ------------------------------------------------------------------------------------------ | ------------------------------------------------ |
| **[Sekiro (sekiro-open)](https://github.com/virjar/sekiro)** | 2k+ | Java / JS / Py | 跨网络拓扑长连接（NIO）分布式 RPC 服务暴露框架 | • 浏览器控制台或油猴脚本注入轻量 `sekiro_web_client.js` 即可将内部加密函数映射为高并发 HTTP API<br>• 免扣代码、免补环境，支持多浏览器/多设备节点集群负载均衡（主仓亦维护于 `yint-tech/sekiro-open`） | 服务端部署 + 页面注入 WebSocket RPC Client |
| **[Chrome DevTools Protocol](https://github.com/ChromeDevTools/devtools-protocol)** | 3.6k+ | JSON / TS | Chromium 官方底层调试协议规范与类型定义仓库 | • 实时同步 Chromium 源码中的 `browser_protocol.json` 与 `js_protocol.json`<br>• 深度掌握 `Page`、`Debugger`、`Fetch`、`Network` 域是开发自研无特征驱动与内存 Hook 工具的字典 | `npm install devtools-protocol` |

---

## 网络抓包与中间人分析

| 项目名称 | Stars | 语言 | 简介 | 主要特点 | 安装命令 |
| ----------------------------------------------------------------- | ----- | ---------- | --------------------------------- | ----------------------------------------------------------------------------- | ------------------------------------ |
| **[mitmproxy](https://github.com/mitmproxy/mitmproxy)** | 37k+ | Python | 可编程交互式 HTTPS/HTTP2/HTTP3 中间人代理 | • 命令行/Web 界面双模式<br>• 支持编写几十行 Python 脚本实时自动解密请求体或动态替换远端混淆 JS | `pip install mitmproxy` |
| **[Whistle](https://github.com/avwo/whistle)** | 14.5k+ | JavaScript | 基于 Node.js 的跨平台抓包调试与代理规则引擎 | • 浏览器可视化配置界面<br>• 极其便捷的域名本地文件替换（Res/Tpl）与 WebSocket 帧调试 | `npm install -g whistle && w2 start` |
| **[har-validator](https://github.com/ahmadnassri/har-validator)** | 140+ | JavaScript | HAR (HTTP Archive) 抓包归档文件校验与解析库 | • 批量解析浏览器导出的 `.har` 会话流水<br>• 自动化提取接口参数依赖链 | `npm install har-validator` |

**使用场景**: HTTPS/HTTP2 流量拦截、线上混淆 JS 自动替换插桩、API 参数依赖链回溯、WebSocket 协议分析。

---

## 加密分析与指纹检测实验室

| 项目名称 | Stars | 语言 | 简介 | 主要特点 | 访问/安装方式 |
| ------------------------------------------------------------------- | ----- | ---------- | ------------------------------ | --------------------------------------------------------------------------------------- | ------------------------------------------------ |
| **[CyberChef](https://github.com/gchq/CyberChef)** | 29k+ | JavaScript | GCHQ 开源的“编码与密码学瑞士军刀” | • 300+ 数据转换算子（AES/RSA/Protobuf/Gunzip/XOR/信息熵分析）<br>• 纯前端本地拖拽流水线 | 在线版: https://gchq.github.io/CyberChef/ |
| **[crypto-js](https://github.com/brix/crypto-js)** | 16k+ | JavaScript | 经典纯 JavaScript 标准对称/哈希加密库 | • 快速验证目标网站是否采用标准 MD5/SHA256/HMAC/AES/TripleDES（对比魔改前的基准输出） | `npm install crypto-js` |
| **[FingerprintJS](https://github.com/fingerprintjs/fingerprintjs)** | 23k+ | TypeScript | 业界最广泛使用的开源浏览器设备指纹采集库 | • 研读其 `src/sources` 源码即可一次掌握 Canvas、Audio、Font、WebGL、Math 等数十种主流熵源采集写法 | `npm install @fingerprintjs/fingerprintjs` |
| **[CreepJS](https://github.com/abrahamjuliot/creepjs)** | 2.8k+ | JavaScript | 业界最强开源浏览器指纹与伪造一致性测谎仪 | • 深度检测原型链劫持（Lies）、无头痕迹与 Window/Worker 跨线程特征不一致<br>• 补环境与反检测内核必过基准测试 | 在线版: https://abrahamjuliot.github.io/creepjs/ |

---

## 工程化爬虫框架

| 项目名称 | Stars | 语言 | 简介 | 主要特点 | 安装命令 |
| ----------------------------------------------- | ----- | ---------- | ---------------------------- | -------------------------------------------------------------------------------------- | --------------------- |
| **[Scrapy](https://github.com/scrapy/scrapy)** | 53k+ | Python | Python 工业级异步分布式爬虫框架 | • 基于 Twisted 高并发异步架构，Downloader Middleware 易于集成自定义签名与 `curl_cffi` 下载器 | `pip install scrapy` |
| **[Crawlee](https://github.com/apify/crawlee)** | 16k+ | TypeScript / Py | Apify 开源的现代浏览器与 HTTP 混合抓取框架 | • 原生深度融合 Playwright / Puppeteer 与 `fingerprint-suite` 指纹自动轮换、会话池及代理健康度管理 | `npm install crawlee` |

---

## WebAssembly 二进制与编译器 IR 工具链

| 项目名称 | Stars | 语言 | 简介 | 核心组件与逆向用途 | 使用示例 |
| ------------------------------------------------------- | ----- | ---- | ------------------------------------ | ------------------------------------------------------------------------------------------------------------------ | -------------------------------------------------------------------------------- |
| **[WABT](https://github.com/WebAssembly/wabt)** | 7k+ | C++ | WebAssembly 官方二进制与文本转换工具集 | • `wasm2wat`（二进制反汇编为可读折叠 S-表达式）<br>• `wat2wasm`（插桩修改后重汇编）<br>• `wasm-objdump`（导出段表与 Data 常量区）<br>• `wasm-decompile`（类 C 伪代码生成） | `wasm2wat --fold-exprs mod.wasm -o mod.wat`<br>`wasm-objdump -x -s mod.wasm` |
| **[Binaryen](https://github.com/WebAssembly/binaryen)** | 8k+ | C++ | WebAssembly 官方编译器后端与 IR 优化框架 | • `wasm-opt`：对混淆 Wasm 执行死代码消除（`--dce`）、常量折叠与控制流化简<br>• `wasm2js`：将 Wasm 模块反编译转译为等价 JavaScript 代码，便于利用 V8 动态插桩追踪内存读写 | `wasm-opt -O3 --dce obf.wasm -o clean.wasm`<br>`wasm2js clean.wasm -o emu.js` |

**使用场景**: 无符号 `.wasm` 签名模块静态脱混淆、线性内存常量定位、转译为 JS 后动态 Hook 分析。

---

## 浏览器插件

| 插件名称 | Stars | 支持浏览器 | 简介 | 主要功能 |
| ---------------------------------------------------------------- | ----- | ----------------------------- | --------------------- | ------------------------------------------------------------------ |
| **[Tampermonkey](https://github.com/Tampermonkey/tampermonkey)** | 4k+ | Chrome、Firefox、Safari、Edge | 用户脚本管理器 | • 注入 `document-start` 抢先 Hook 脚本<br>• 挂载 Sekiro WebSocket RPC 客户端<br>• 自动加载调试辅助工具 |
| **EditThisCookie** | - | Chrome、Firefox | Cookie 审计与编辑工具 | • 查看/编辑/锁定 Cookie 属性（HttpOnly/SameSite）<br>• JSON 格式导入导出 |
| **JSON Viewer** | - | Chrome、Firefox | JSON 格式化浏览器插件 | • 语法高亮与路径复制<br>• 折叠展开深层嵌套接口响应 |

**使用场景**: 页面初始化前抢先注入 Hook、挂载本地 RPC 客户端、Cookie 状态审计。

---

## OCR 基准与人机验证安全机制评估

> **安全评估与合规边界声明**：以下视觉识别与学术评估仓库仅限用于**企业自有业务系统的人机验证抗自动化强度红蓝演练、离线公开数据集 OCR 基准测试以及防御机制安全性评估**，严禁用于针对第三方线上生产服务的人机验证绕过。

| 项目名称 | Stars | 语言 | 简介 | 技术机制与评估用途 | 安装命令 |
| ------------------------------------------------------------------------- | ----- | ------ | ------------------------------------ | ------------------------------------------------------------------------ | --------------------------------- |
| **[ddddocr](https://github.com/sml2h3/ddddocr)** | 11k+ | Python | 离线轻量级通用 OCR 推理基准引擎 | • 基于 ONNX Runtime 本地离线推理<br>• 适合评估传统字符型图形验证码与几何边缘特征在基础视觉模型下的抗识别阈值 | `pip install ddddocr` |
| **[hcaptcha-challenger](https://github.com/QIN2DIM/hcaptcha-challenger)** | 1k+ | Python | 多模态视觉挑战机制安全性评估研究项目 | • 基于 YOLO / 多模态分类模型评估静态图像语义分类挑战的防御边界，辅助理解现代风控为何转向无感行为评分 | `pip install hcaptcha-challenger` |

**评估用途**: 自有风控防线鲁棒性测试、传统图像验证机制安全性退化评估、离线 OCR 模型推理性能基准测试。

---

## 学习资源项目

| 项目名称 | Stars | 语言 | 简介 | 主要内容 |
| ------------------------------------------------------------------------------- | ----- | ------ | ---------------------------- | ------------------------------------------------------------------ |
| **[awesome-web-scraping](https://github.com/lorien/awesome-web-scraping)** | 7k+ | - | Web 数据采集与网络协议生态索引 | • 各语言 HTTP/浏览器客户端<br>• HTML/DOM 解析器<br>• 异步并发与网络协议资料 |
| **[javascript-questions](https://github.com/lydiahallie/javascript-questions)** | 63k+ | 多语言 | JavaScript 核心机制进阶题库 | • 深度考察事件循环、闭包、原型链、`this` 绑定与隐式类型转换（读懂混淆语法糖必备） |
| **[You-Dont-Know-JS](https://github.com/getify/You-Dont-Know-JS)** | 180k+ | 英文 | 深入理解 JavaScript 底层机制丛书 | • 词法作用域与闭包内存驻留<br>• 对象原型委托<br>• 异步微任务与 ES6+ 规范细节 |

**使用场景**: 夯实 JavaScript 语言底层规范、提升阅读高度压缩/转译混淆代码的内功。

---

## 其他实用工具

| 工具名称 | Stars | 语言 | 简介 | 主要功能 | 访问方式 |
| --------------------------------------- | ----- | ---- | ------------------ | ------------------------------------------------------ | ----------------- |
| **[Postman](https://www.postman.com/)** | - | - | API 调试与协议测试工作台 | • 多环境请求构造与重放<br>• Pre-request Script 动态签名验证<br>• 集合导出 | 官网下载 |
| **[jq](https://github.com/jqlang/jq)** | 31k+ | C | 命令行流式 JSON 处理器 | • 高效过滤超大体积 HAR 文件或接口 JSON 响应<br>• 终端管道自动化提取字段 | `brew install jq` / `apt install jq` |

**使用示例**:

```bash
# 使用 jq 从导出的抓包 HAR 文件中批量提取所有携带 sign 请求头的接口 URL
jq -r '.log.entries[].request | select(.headers[]?.name | ascii_downcase == "x-sign") | .url' capture.har
```

---

## 现代化工具组合方案 (2025–2026 推荐栈)

### 方案一：高强度 JSVMP 签名 + 协议层高并发架构（免补环境）

```text
Camoufox / nodriver（通过 CreepJS 零测谎红字校验的真实浏览器底座）
  ↓
Sekiro / Playwright FastAPI（在真实页面上下文注入 RPC，暴露内部 JSVMP 签名函数）
  ↓
curl_cffi / bogdanfinn/tls-client（对齐 Chrome JA4 + HTTP/2 Akamai 帧指纹，高并发发包）
```

### 方案二：Webpack/Vite 混淆大包 + WebAssembly 算法纯静态还原

```text
Wakaru / webcrack（一键拆分现代打包器模块并还原转译语法糖）
  ↓
obfuscator-io-deobfuscator + AST Explorer（Babel v7 静态清除控制流平坦化与字符串加密）
  ↓
Binaryen (wasm-opt) + WABT (wasm2wat) + Godbolt（剥离 Wasm 死代码并对照还原核心加密算子）
  ↓
JsDeObsBench 语义等价校验 + Node.js / Rust 独立算法微服务复现
```

### 方案三：分布式异步采集工程架构

```text
Scrapy / Crawlee（分布式调度与会话状态池管理）
  ↓
fingerprint-suite（贝叶斯一致性的 HTTP Header 与运行时指纹协同生成）
  ↓
mitmproxy / Whistle（开发期中间人透明解密与混淆脚本本地热替换调试）
```

---

## 持续关注

建议定期关注以下渠道追踪新兴开源利器：

| 资源名称 | 链接 | 说明 |
| ------------------- | ------------------------------------------ | ------------------------------ |
| **GitHub Trending** | https://github.com/trending/typescript | 追踪最新前端编译器、AST 与自动化项目 |
| **GitHub Topics** | https://github.com/topics/deobfuscation | JavaScript / Wasm 反混淆专项仓库聚合 |
| **Awesome Lists** | https://github.com/sindresorhus/awesome | 跨语言安全与逆向工具合集 |
| **Reddit** | r/ReverseEngineering · r/webscraping | 全球逆向工程与反检测技术实战讨论 |

---

## 相关章节

- [顶会论文、学习频道与实战靶场精读全景](./academic_papers_and_channels.md)
- [学习资源](./learning_resources.md)
- [浏览器开发者工具](../02-Tooling/browser_devtools.md)
- [Puppeteer 与 Playwright](../02-Tooling/puppeteer_playwright.md)
- [AST 解析工具](../02-Tooling/ast_tools.md)
- [TLS 指纹识别与模拟](../04-Advanced-Recipes/tls_fingerprinting.md)
- [浏览器指纹综述](../04-Advanced-Recipes/browser_fingerprinting.md)
