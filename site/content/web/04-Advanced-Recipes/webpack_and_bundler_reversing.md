---
title: "Webpack / Vite 现代前端打包器逆向、AST 自动扣模块与浏览器 RPC 注入实战"
date: 2026-12-24
lastmod: 2026-12-24
type: posts
tags: ["Web", "Webpack", "Vite", "AST", "JSRPC", "反混淆", "进阶"]
weight: 10
---

# Webpack / Vite 现代前端打包器逆向、AST 自动扣模块与浏览器 RPC 注入实战

> **📌 文档状态与前置阅读（最后更新：2026-12-24 (UTC+8)）**
>
> 现代中大型 Web 站点（电商结算、金融行情、短视频 Web 端、SaaS 控制台）几乎不再裸露全局加密函数，而是经由 **Webpack 4/5、Vite (Rollup)、Turbopack 或 Parcel** 编译为高度分块（Code Splitting）的闭包产物。阅读本章前建议结合以下章节建立工具链基础：
> - **[AST 抽象语法树工具链](../02-Tooling/ast_tools.md)** 与 **[JavaScript 反混淆实战](./javascript_deobfuscation.md)**
> - **[Hook (挂钩/劫持) 技术](../03-Basic-Recipes/hooking_techniques.md)** 与 **[WebSocket 协议逆向](../03-Basic-Recipes/websocket_reversing.md)**

在真实逆向工程中，定位到签名点（如 `o = Object(c.a)(t, e)`）往往只完成了 10% 的工作。真正耗费逆向工程师 90% 精力的，是**如何突破跨十几个异步 Chunk 文件的模块依赖地狱**，并在“AST 自动扣取最小闭包”与“浏览器 WebSocket JSRPC 免补环境调用”之间做出最优架构决策。

---

## 1. 现代前端打包产物识别指纹库

面对压缩混淆后的线上 JS 文件，第一步不是盲目下断点，而是通过首尾结构与全局挂载符号迅速判定打包器类型与版本。不同打包器的模块隔离机制直接决定了后续逆向提取路径：

| 打包器与版本 | 全局 Chunk 挂载特征 / 运行时魔数 | 模块索引键 (`moduleId`) | 加载器与模块闭包签名 | 逆向接管策略 |
|-------------|--------------------------------|------------------------|--------------------|-------------|
| **Webpack 4** | `window.webpackJsonp = window.webpackJsonp \|\| []` | 自增整数 (`0, 1, 2...`) 或 4 位短哈希 (`"a1b2"`) | `function(module, exports, __webpack_require__)`；Chunk 第三项为延迟执行数组 `[[entryId, chunkId]]` | Local Overrides 导出加载器，或推入带 `[[99999]]` 的寄生 Chunk |
| **Webpack 5** | `(self.webpackChunk_N_E = self.webpackChunk_N_E \|\| []).push`（后缀随 `package.json` 的 `name` 变化） | 生产环境默认为确定性 3~5 位数字 ID（如 `512`, `8492`） | `(__unused_webpack_module, __webpack_exports__, __webpack_require__)`；Chunk 第三项直接是 `runtime => ...` 回调 | **零改码寄生 Chunk Push** 直接回调套取 `__webpack_require__` |
| **Vite / Rollup** | 原生 `<script type="module">`，含 `__vitePreload` 与 `assets/index-D8x9a2.js` | 无统一字典，采用原生 ESM 静态导入导出 | `import { s as sign } from "./crypto-vendor-B4k1.js"; export { ... }` | 直接通过浏览器 `await import("https://.../crypto-vendor.js")` 原生动态加载调用！ |
| **Turbopack** | `(globalThis.TURBOPACK = globalThis.TURBOPACK \|\| []).push`（Next.js App Router 常见） | 路径字符串或数值压缩模块描述符 | 模块工厂接收 `(__turbopack_context__)`，解构 `{ r: require, e: exports, i: import }` | 劫持 `globalThis.TURBOPACK.push` 捕获模块注册表或注入上下文提取钩子 |
| **Parcel v1 / v2** | 全局暴露 `parcelRequire`（如 `parcelRequire = (function(modules, cache, entry)`） | 4 字符短字符串 ID（如 `"d6sW"`） | `[function(require, module, exports) { ... }, {"./dep": "k9pQ"}]` 二元组 | 直接在控制台调用全局 `window.parcelRequire("d6sW")` 即可零成本导出任意模块 |

> 💡 **Vite / Rollup 的“降维打击”捷径**：与 Webpack 将所有模块锁死在顶级 IIFE 闭包不同，默认配置下的 Vite 生产产物使用的是浏览器原生 ES Module (`export { x as a }`)。只要在同源页面控制台或 Playwright 页面上下文中执行 `const mod = await import('/assets/sign-vendor-7f3a9c.js')`，就能直接拿到该 Chunk 导出的所有加密方法，连加载器都无需逆向！

### Webpack 5 多 Chunk 运行时加载与寄生劫持流向图

Webpack 5 是当前高防站点占比最高的打包形态。其主包（Runtime）重写了全局数组 `self.webpackChunk_<appName>` 的 `.push` 方法，使其指向闭包内部的 `webpackJsonpCallback`。整个模块注册与寄生夺权的数据流向如下：

```mermaid
flowchart TD
    subgraph Closure["主包 IIFE 私有闭包 (外部无法直接访问)"]
        WM["__webpack_modules__ (全站模块工厂字典 __req.m)"]
        WC["__webpack_module_cache__ (单例导出缓存 __req.c)"]
        WR["function __webpack_require__(moduleId)"]
        CB["webpackJsonpCallback(parentPush, data)"]
        CB -->|"1. 遍历合并 moreModules"| WM
        CB -->|"2. 若存在第3参数 runtime 回调"| WR
        WR -->|"命中缓存直接返回"| WC
        WR -->|"首次加载执行 factory.call()"| WM
    end

    G["全局数组 self.webpackChunk_xxx"]
    LAZY["异步业务 Chunk (chunk_crypto.js)"] -->|"self.webpackChunk_xxx.push([chunkIds, modules])"| G
    HOOK["逆向者寄生载荷 (Parasitic Push)"] -->|"push([['re_hook'], {99999: ...}, req => req(99999)])"| G
    G -->|"已被 bind 重写的 .push()"| CB
    WR -->|"3. 将私有 __webpack_require__ 赋给 window.__req"| OUT["window.__req (接管全站任意模块!)"]
```

---

## 2. 核心技巧一：劫持 `__webpack_require__` 导出全站闭包模块

在压缩后的 Webpack 产物中，`__webpack_require__` 通常被 Terser 混淆为单字母函数（如 `function n(e)` 或 `function r(t)`），但它具备**跨版本绝对不变的三大结构特征**：

```javascript
// 混淆后的 Webpack 核心加载器典型形态（以 Webpack 5 为例）
var t = {}, // __webpack_modules__ (有时直接位于外层参数或合并表)
    o = {}; // __webpack_module_cache__
function r(e) {
  var n = o[e];
  if (void 0 !== n) return n.exports;         // 特征 1：查缓存表 o[e]
  var i = (o[e] = { id: e, loaded: !1, exports: {} }); // 特征 2：构造 { exports: {} }
  return t[e].call(i.exports, i, i.exports, r), (i.loaded = !0), i.exports; // 特征 3：.call(i.exports, i, i.exports, r)
}
r.m = t; // 暴露模块工厂全表 (__webpack_modules__)
r.c = o; // 暴露已实例化缓存 (__webpack_module_cache__)
r.d = (e, n) => { /* Object.defineProperty 挂载 Harmony ESM getter */ };
r.e = (e) => { /* Promise.all 动态拉取远程异步 Chunk */ };
```

在 DevTools 中只需全局搜索 `.exports;var ` 或 `.call(` 配合 `exports:{}`，3 秒内即可精确定位加载器函数 `r`。拿到它的引用共有两种无损姿势：

### 姿势 A：DevTools Local Overrides 静态插桩导出

适合需要**在页面初始化第一行代码执行前**就监控早期模块调用的场景：
1. 在 Chrome DevTools -> **Sources** -> **Overrides** 开启本地文件夹映射；
2. 找到主包（如 `runtime.8f12a.js` 或 `app.bundle.js`）中的加载器函数 `function r(e){...}`；
3. 在 `function r(e){` 函数体首行或函数定义紧下方插入一行：
   ```javascript
   window.__req = r;
   ```
4. `Ctrl + S` 保存并刷新页面，此时 `window.__req` 已挂载全局，且 `window.__req.m` 包含了全站所有已加载 Chunk 的模块源码工厂。

### 姿势 B：无需改源码的 Chunk Push 寄生注入法（实战首选）

很多加固站点启用了 **SRI (`<script integrity="sha384-...">`) 子资源完整性校验** 或前端代码自校验（对主包文本做 Hash），一旦用 Local Overrides 修改线上 JS 文件，页面立即报错阻断。

此时利用 Webpack Chunk 加载协议本身的**设计特性**——无需改动任何线上文件，直接在控制台、油猴脚本 (`@run-at document-end`) 或 Playwright `page.evaluate()` 中向全局 Chunk 数组 `.push()` 一个伪造的寄生块，加载器就会主动把闭包私有的 `__webpack_require__` 双手奉上：

```javascript
/**
 * 通杀 Webpack 4 & Webpack 5 的零改码寄生提取脚本
 * 自动扫描 window 上被改名的 webpackChunk* / webpackJsonp* 数组并窃取加载器
 */
(function hijackWebpackRequire() {
  const chunkGlobalKey = Object.keys(window).find((k) => {
    const val = window[k];
    return (
      Array.isArray(val) &&
      typeof val.push === "function" &&
      val.push !== Array.prototype.push &&
      (/webpackChunk|webpackJsonp/i.test(k) || (val[0] && Array.isArray(val[0][0])))
    );
  });
  if (!chunkGlobalKey) throw new Error("未检测到活跃的 Webpack Chunk 全局挂载点");

  let stolenReq = null;
  const fakeModId = "__re_parasite__";

  // 同时兼容 Webpack 5 (第3项为 runtime 函数) 与 Webpack 4 (第3项为 [[entryId]] 二维数组)
  window[chunkGlobalKey].push([
    ["__re_chunk__"],
    {
      [fakeModId]: function (_module, _exports, __webpack_require__) {
        stolenReq = __webpack_require__;
      },
    },
    function (req) {
      // Webpack 5 分支：第三个参数作为 runtime(req) 被立即回调
      stolenReq = req;
    },
  ]);

  if (!stolenReq) {
    // Webpack 4 兜底分支：第三个参数按 [[fakeModId]] 触发 checkDeferredModules
    window[chunkGlobalKey].push([
      ["__re_chunk_v4__"],
      {
        [fakeModId]: function (_m, _e, req) {
          stolenReq = req;
        },
      },
      [[fakeModId]],
    ]);
  }

  if (stolenReq && stolenReq.m) {
    delete stolenReq.m[fakeModId];
    if (stolenReq.c) delete stolenReq.c[fakeModId];
    window.__req = stolenReq;
    console.log(`[+] 成功劫持 ${chunkGlobalKey}！当前已注册模块总数:`, Object.keys(stolenReq.m).length);
  }
})();
```

拿到 `window.__req` 后，再配合一行**导出符号检索器**，即可在数千个混淆数字 ID 中秒级定位目标加密模块（例如寻找导出了 `sign`、`encrypt` 或 `hmac` 方法的 `moduleId`）：

```javascript
// 在全站模块缓存与工厂表中按导出属性名或函数源码特征精准定位目标 moduleId
function findModulesByKeyword(req, keyword) {
  const hits = [];
  for (const [id, factory] of Object.entries(req.m)) {
    if (factory.toString().includes(keyword)) hits.push({ id, match: "source" });
    const cached = req.c && req.c[id] && req.c[id].exports;
    if (cached && typeof cached === "object" && keyword in cached) {
      hits.push({ id, match: "exports_key", keys: Object.keys(cached) });
    }
  }
  return hits;
}
// 用法示例：findModulesByKeyword(window.__req, "signPayload")
```

---

## 3. 核心技巧二：多 Chunk 依赖地狱与 AST 自动化递归扣代码

### 为什么手工“缺啥补啥”在大型项目中必崩？

初级逆向常见的做法是：定位到入口模块 `512` 后，将函数文本复制到本地 `sign.js`，运行报错 `req(309) is not defined` 就去浏览器找 `309` 复制过来……当遇到以下三种现代工程形态时，手工复制会迅速陷入死胡同：
1. **深度跨文件传递依赖**：目标签名模块引用了自研二进制序列化库、国密 SM2/SM3/SM4、BigInt 椭圆曲线库及 Polyfill，传递依赖高达 **80~150 个模块**，分散在 `vendors.js`、`commons.js` 与 4 个异步懒加载 Chunk 中。
2. **Tree-Shaking 失效引发的“环境污染连坐”**：某个工具模块 `utils (id: 309)` 同时导出了 `canonicalizeParams`（纯算法）和 `mountWatermarkDom`（重度调用 `document.createElement`、`MutationObserver`、`ResizeObserver`）。如果静态把 `309` 引用到的所有子模块全盘扣下，原本只需纯数学计算的签名脚本会瞬间引入几十个浏览器 DOM API 报错，把简单的“扣算法”退化成噩梦般的“补全套浏览器环境”。
3. **循环依赖与 ESM Live Binding (`__webpack_require__.d`)**：模块 A 与模块 B 互相引用时，手写扁平函数拼接会破坏 Webpack `__webpack_module_cache__` 先注册空 `exports` 对象再执行 `factory.call()` 的生命周期，导致运行期报 `Cannot read properties of undefined`。

### 路线一：使用 `webcrack` + Babel AST 静态拆包还原

对于单文件或少量 Chunk 的 Webpack / Browserify 打包产物，开源利器 **[`webcrack`](https://github.com/j4k0xb/webcrack)** 能够基于 Babel AST 自动识别加载器结构、解开 `obfuscator.io` 字符串加密与控制流平坦化，并将每个 Webpack 模块拆分还原为独立可读的目录树：

```bash
# 安装并一键拆解 Webpack bundle 为独立模块文件树
npx webcrack ./dist/app.8f12a.bundle.js -o ./unpacked_src
```

若需要将多个异步 Chunk 合并后按静态 AST 提取指定入口 `entryId` 的依赖闭包，可使用 `@babel/parser` + `@babel/traverse` 扫描模块工厂函数体内对第三个参数（`reqParamName`）的所有 `CallExpression`：

```javascript
// Babel AST 静态递归提取指定入口模块传递依赖的核心逻辑片段
const parser = require("@babel/parser");
const traverse = require("@babel/traverse").default;

function collectStaticDeps(entryId, allModuleAstMap, visited = new Set()) {
  const key = String(entryId);
  if (visited.has(key) || !allModuleAstMap.has(key)) return visited;
  visited.add(key);

  const fnNode = allModuleAstMap.get(key); // FunctionExpression(module, exports, req)
  const reqIdentifier = fnNode.params[2] && fnNode.params[2].name;
  if (!reqIdentifier) return visited;

  traverse(fnNode, {
    noScope: true,
    CallExpression(path) {
      const { callee, arguments: args } = path.node;
      if (callee.type === "Identifier" && callee.name === reqIdentifier && args.length === 1) {
        if (args[0].type === "NumericLiteral" || args[0].type === "StringLiteral") {
          collectStaticDeps(String(args[0].value), allModuleAstMap, visited);
        }
      }
    },
  });
  return visited;
}
```

### 路线二：运行期动态依赖图采集与自包含单文件生成（推荐）

相比静态 AST 会把 `if (false)` 或未调用分支里的重度 DOM 模块一并抓进来，**运行期动态依赖追踪（Dynamic Dependency Slicing）** 直接在浏览器真实上下文里 Hook `window.__req.m` 中的每个模块工厂，清空对应缓存后触发一次真实签名调用：
- **只记录签名执行路径上真正被求值（Evaluated）过的最小 `moduleId` 集合**；
- 利用 `Function.prototype.toString()` 直接从浏览器内存序列化出这些活跃模块工厂源码；
- 自动包裹一个仅 15 行的微型加载器，一键导出零冗余的 `minimal_signer_bundle.js`！（第 5 节演练场将给出完整可运行代码并验证。）

---

## 4. 核心技巧三：浏览器 WebSocket JSRPC 远程调用架构（免补环境终极方案）

当目标站点不仅有 Webpack 多模块嵌套，还叠加了 **JSVMP + WASM + Canvas/WebGL 实时环境强绑定校验** 时，强行扣代码补环境的维护成本会呈指数级恶化——对方前端每周发版一次，辛苦补了三天的 40 个 BOM 接口瞬间失效。

此时工程界最成熟的生产架构是 **WebSocket JSRPC（以 Sekiro / JsRpc 架构思想为代表）**：让真实受控浏览器（驻留目标页面）作为**算力 Worker**，主动通过 WebSocket 连接到本地/内网 RPC 网关；业务爬虫只需发一个普通 HTTP 请求给网关，网关通过长连接转发给浏览器内的 `window.__req(512).signPayload(...)` 计算并返回签名。

### 三大签名采集架构生产级 ROI 全景对比

| 评估维度 | AST 扣代码 + Node/V8 纯算 | Playwright / Puppeteer 页面池直接抓取 | 浏览器驻留 + WebSocket JSRPC 架构 |
|---------|--------------------------|--------------------------------------|----------------------------------|
| **单节点吞吐量 (QPS)** | **极高**（`2,000 ~ 15,000+ QPS`） | 低（`5 ~ 30 QPS`，受限于 DOM 渲染与网络 IO） | **高**（单浏览器 Tab 纯内存函数调用可达 `300 ~ 1,200 QPS`） |
| **单次签名延迟** | `< 1 ms` | `500 ~ 3,000 ms`（完整页面/接口周期） | **`3 ~ 15 ms`**（局域网 WebSocket 往返 + 内存计算） |
| **浏览器环境/指纹真实度** | 低（需手工补齐 DOM/BOM/WASM 环境） | 高（需配合 Stealth / 定制内核防自动化特征） | **极高**（真实浏览器原生上下文，天然拥有完整宿主状态） |
| **前端高频发版维护成本** | **高**（一旦算法或环境检测改版需重新扣码） | **极低**（刷新页面即自动加载最新版线上代码） | **极低**（配合寄生注入按导出特征自动绑定新版模块） |
| **最佳适用场景** | 纯对称/非对称哈希、无重度环境耦合的高并发接口 | 低频强交互流程、重度页面渲染态采集 | **JSVMP / 强环境绑定签名（如 `X-Bogus`、`a_bogus`、`h5st` 类中高频调用）** |

### 带 `request_id` 多路复用与断线自愈的轻量级 JSRPC 客户端实现

生产级 JSRPC 绝不能采用“一问一答阻塞锁”，否则单个慢调用会卡死整条连接。必须在 JSON 报文中引入唯一 `request_id` 实现全双工并发多路复用（Multiplexing）与自动重连：

```javascript
/**
 * 注入目标浏览器页面的轻量级多路复用 JSRPC Agent
 * 结合寄生窃取的 window.__req，将闭包内部加密函数直接暴露为远程 RPC 服务
 */
class BrowserJsRpcAgent {
  constructor(wsEndpoint, actionHandlers) {
    this.wsEndpoint = wsEndpoint;
    this.actions = actionHandlers;
    this.ws = null;
    this.retryMs = 1500;
  }

  start() {
    this.ws = new WebSocket(this.wsEndpoint);
    this.ws.onopen = () => {
      console.log("[JSRPC] 已连接至网关，注册可用方法:", Object.keys(this.actions));
      this.ws.send(JSON.stringify({ type: "register", actions: Object.keys(this.actions) }));
    };

    this.ws.onmessage = async (event) => {
      let reqPkt;
      try {
        reqPkt = JSON.parse(event.data);
      } catch {
        return;
      }
      const { request_id, action, args = [] } = reqPkt;
      if (!request_id) return;

      const handler = this.actions[action];
      if (typeof handler !== "function") {
        this.ws.send(JSON.stringify({ request_id, ok: false, error: `Action '${action}' not found` }));
        return;
      }
      try {
        // 支持同步加密函数与返回 Promise 的异步 WASM/WebCrypto 签名函数
        const result = await Promise.race([
          Promise.resolve(handler(...args)),
          new Promise((_, rej) => setTimeout(() => rej(new Error("RPC Exec Timeout (3000ms)")), 3000)),
        ]);
        this.ws.send(JSON.stringify({ request_id, ok: true, data: result }));
      } catch (err) {
        this.ws.send(JSON.stringify({ request_id, ok: false, error: String(err?.message || err) }));
      }
    };

    this.ws.onclose = () => {
      console.warn(`[JSRPC] 连接断开，${this.retryMs}ms 后自动重连...`);
      setTimeout(() => this.start(), this.retryMs);
    };
  }
}

// 实战挂载示例：寄生拿到 window.__req 后一键对外暴露签名 RPC
// const signerMod = window.__req(512);
// new BrowserJsRpcAgent("ws://127.0.0.1:9443/ws?group=order_sign&clientId=tab_01", {
//   signCheckout: (path, params, ts) => signerMod.signPayload(path, params, ts),
// }).start();
```

而在服务端（Python `fastapi` + `websockets` 或 Node.js `ws`），网关只需维护一个 `pending_futures: dict[str, asyncio.Future]` 字典：收到 HTTP 调用时生成 `request_id = uuid4().hex`，创建 `Future` 并将 `{request_id, action, args}` 推入空闲浏览器连接；当 WebSocket 收到对应 `request_id` 响应帧时执行 `future.set_result(pkt["data"])`，即可在 5 毫秒内向爬虫返回真实浏览器算出的加密签名。

---

## 5. 实战演练场 (Hands-on Lab)：Webpack 5 寄生夺权与最小依赖自动打包实验室

下面我们通过一个**零第三方依赖、可直接用 `node` 本地运行**的完整演练脚本 `webpack5_hijack_and_pack_lab.js`，串联本章三大核心技术：
1. 完整复刻真实 Webpack 5 的主包私有闭包与两个异步懒加载 Chunk（内含自定义双轮混合 MAC 签名算法、动态盐派生模块，以及故意混入的一旦在 Node 中加载就会因访问 `window.document` / `window.screen` 崩溃的 UI 与风控冗余模块）；
2. **不触碰原始闭包一行代码**，通过 `webpackChunk_shop_app.push(...)` 寄生注入夺取内部 `__webpack_require__`；
3. 动态 Hook 模块工厂追踪 `signPayload()` 真实运行期的最小活跃依赖子图（从 8 个模块精准裁剪至 5 个纯算法模块），自动吐出单文件自包含 Bundle，并扔进零全局变量的 `node:vm` 洁净室沙箱验证签名 100% 一致！

### 完整实验脚本 (`webpack5_hijack_and_pack_lab.js`)

```javascript
#!/usr/bin/env node
/**
 * webpack5_hijack_and_pack_lab.js
 * 零依赖模拟 Webpack 5 多 Chunk 闭包 + Chunk Push 寄生夺取 __webpack_require__ 与最小依赖单文件打包
 */
"use strict";
const vm = require("node:vm");
const assert = require("node:assert");

function bootSimulatedWebsite() {
  // 1. 主包 IIFE：__webpack_modules__ 与 __webpack_require__ 完全隐藏在私有闭包内
  (function () {
    var __webpack_modules__ = {
      101: function (module, exports) {
        exports.toUtf8Bytes = function (str) {
          const out = [];
          for (let i = 0; i < str.length; i++) {
            const c = str.charCodeAt(i);
            if (c < 0x80) out.push(c);
            else if (c < 0x800) out.push(0xc0 | (c >> 6), 0x80 | (c & 0x3f));
            else out.push(0xe0 | (c >> 12), 0x80 | ((c >> 6) & 0x3f), 0x80 | (c & 0x3f));
          }
          return out;
        };
        exports.toHex32 = (n) => (n >>> 0).toString(16).padStart(8, "0");
      },
      309: function (module, exports) {
        exports.canonicalize = (obj) =>
          Object.keys(obj).sort().map((k) => `${k}=${obj[k]}`).join("&");
      },
      // 模拟一旦被盲目扣入 Node 就会因访问 DOM/BOM 直接崩溃的 UI 与风控诱饵模块
      801: function (module) {
        module.exports = () => window.document.querySelector("#app").innerHTML;
      },
      802: function (module, exports, req) {
        exports.renderTheme = () => req(801)() + window.navigator.userAgent;
      },
    };
    var __webpack_module_cache__ = {};
    function __webpack_require__(moduleId) {
      if (__webpack_module_cache__[moduleId] !== undefined) {
        return __webpack_module_cache__[moduleId].exports;
      }
      var module = (__webpack_module_cache__[moduleId] = { id: moduleId, exports: {} });
      __webpack_modules__[moduleId].call(module.exports, module, module.exports, __webpack_require__);
      return module.exports;
    }
    __webpack_require__.m = __webpack_modules__;
    __webpack_require__.c = __webpack_module_cache__;

    var webpackJsonpCallback = function (parentPush, data) {
      var [chunkIds, moreModules, runtime] = data;
      for (var id in moreModules) {
        if (Object.prototype.hasOwnProperty.call(moreModules, id)) {
          __webpack_require__.m[id] = moreModules[id];
        }
      }
      if (parentPush) parentPush(data);
      if (runtime) return runtime(__webpack_require__);
    };
    var chunkGlobal = (globalThis.webpackChunk_shop_app = globalThis.webpackChunk_shop_app || []);
    chunkGlobal.forEach(webpackJsonpCallback.bind(null, 0));
    chunkGlobal.push = webpackJsonpCallback.bind(null, chunkGlobal.push.bind(chunkGlobal));
  })();

  // 2. 异步懒加载 Chunk A（核心签名闭包）与 Chunk B（DOM 埋点冗余模块）
  globalThis.webpackChunk_shop_app.push([
    ["chunk_crypto_core"],
    {
      204: function (module, exports, req) {
        const { toUtf8Bytes, toHex32 } = req(101);
        exports.customMac = function (seed, str) {
          const bytes = toUtf8Bytes(str);
          let h1 = (0x811c9dc5 ^ seed) >>> 0, h2 = (0x9e3779b9 ^ (seed >>> 3)) >>> 0;
          for (let i = 0; i < bytes.length; i++) {
            h1 = Math.imul(h1 ^ bytes[i], 0x01000193) >>> 0;
            h2 = Math.imul(h2 ^ ((bytes[i] + i) & 0xff), 0x85ebca6b) >>> 0;
            h1 = (((h1 << 13) | (h1 >>> 19)) ^ h2) >>> 0;
          }
          return toHex32(h1) + toHex32(h2 ^ bytes.length);
        };
      },
      777: function (module) {
        const SALTS = [0x243f6a88, 0x85a308d3, 0x13198a2e, 0x03707344];
        module.exports = (ts) => (SALTS[ts & 3] ^ Math.imul(ts >>> 4, 0x45d9f3b)) >>> 0;
      },
      512: function (module, exports, req) {
        const { canonicalize } = req(309), { customMac } = req(204), deriveSeed = req(777);
        exports.signPayload = (path, params, ts) =>
          `v2.${ts}.${customMac(deriveSeed(ts), `${path}|${canonicalize(params)}|${ts}`)}`;
      },
    },
  ]);
  globalThis.webpackChunk_shop_app.push([
    ["chunk_telemetry"],
    { 901: (module) => { module.exports = () => window.screen.width * window.devicePixelRatio; } },
  ]);
}

function runLab() {
  bootSimulatedWebsite();
  console.log("[1] 闭包隔离验证 -> typeof __webpack_require__:", typeof globalThis.__webpack_require__);

  // 3. 无需修改原文件：Chunk Push 寄生注入套取内部 __webpack_require__
  let __req = null;
  globalThis.webpackChunk_shop_app.push([
    ["re_hook"],
    { 99999: (_m, _e, req) => { __req = req; } },
    (req) => req(99999),
  ]);
  delete __req.m[99999];
  delete __req.c[99999];
  const allIds = Object.keys(__req.m);
  console.log(`[2] 寄生注入成功！接管全站 ${allIds.length} 个模块:`, allIds.join(", "));

  // 4. Hook 模块工厂，动态追踪 signPayload() 实际触发的最小依赖子图
  const entryId = "512", visited = [], edges = [], stack = [], rawFactories = {};
  for (const id of allIds) {
    rawFactories[id] = __req.m[id];
    delete __req.c[id];
    __req.m[id] = function (m, e, r) {
      if (stack.length) edges.push(`${stack[stack.length - 1]} -> ${id}`);
      if (!visited.includes(id)) visited.push(id);
      stack.push(id);
      try { return rawFactories[id].call(this, m, e, r); } finally { stack.pop(); }
    };
  }
  const args = ["/api/v2/order/checkout", { sku: "PRO-2026", qty: 2, uid: "u_8848" }, 1766563200];
  const liveSig = __req(entryId).signPayload(...args);
  for (const id of allIds) __req.m[id] = rawFactories[id];

  console.log(`[3] 依赖裁剪完成！活跃模块 ${visited.length}/${allIds.length} 个 (剔除 DOM 模块 801, 802, 901)`);
  console.log("    依赖拓扑边:", edges.join(" | "));
  console.log("    原站闭包签名:", liveSig);

  // 5. 自动拼装单文件自包含沙箱 Bundle 并在零全局变量纯净 vm 沙箱中验证
  const modTable = visited.map((id) => `    ${JSON.stringify(id)}: ${rawFactories[id].toString()}`).join(",\n");
  const minimalBundle = `(function() {\n  const M = {\n${modTable}\n  }, C = {};\n  function R(id) {\n    const k = String(id);\n    if (C[k]) return C[k].exports;\n    const m = (C[k] = { exports: {} });\n    M[k].call(m.exports, m, m.exports, R);\n    return m.exports;\n  }\n  return R(${JSON.stringify(entryId)});\n})()`;

  const sandboxExport = vm.runInContext(minimalBundle, vm.createContext(Object.create(null)));
  const sandboxSig = sandboxExport.signPayload(...args);
  console.log(`[4] 纯净沙箱签名: ${sandboxSig} (单文件产物: ${minimalBundle.length} Bytes)`);
  assert.strictEqual(sandboxSig, liveSig);
  console.log("[5] 等价性校验 PASS：零补环境独立复算结果 100% 一致！");
}

runLab();
```

### 本地实测输出校验

在终端直接执行 `node webpack5_hijack_and_pack_lab.js`，验证输出如下：

```text
$ node webpack5_hijack_and_pack_lab.js
[1] 闭包隔离验证 -> typeof __webpack_require__: undefined
[2] 寄生注入成功！接管全站 8 个模块: 101, 204, 309, 512, 777, 801, 802, 901
[3] 依赖裁剪完成！活跃模块 5/8 个 (剔除 DOM 模块 801, 802, 901)
    依赖拓扑边: 512 -> 309 | 512 -> 204 | 204 -> 101 | 512 -> 777
    原站闭包签名: v2.1766563200.f6cfb6326582fffb
[4] 纯净沙箱签名: v2.1766563200.f6cfb6326582fffb (单文件产物: 2056 Bytes)
[5] 等价性校验 PASS：零补环境独立复算结果 100% 一致！
```

---

## 6. 实战避坑清单与工程决策树

1. **某些模块在页面刚打开时尚未出现在 `__req.m` 中？**
   这是因为目标模块位于尚未触发的**路由懒加载 Chunk** 中。可先在页面操作触发一次目标业务动作（如点击“提交订单”或展开评论区），或调用 `await Promise.all(knownChunkIds.map(id => window.__req.e(id)))` 强制预拉取所有异步分块后再运行依赖追踪器。
2. **导出的模块工厂内部引用了模块外部的顶级自由变量（Webpack Module Concatenation / Scope Hoisting）？**
   开启 `optimization.concatenateModules` 后，Webpack 会将多个紧密耦合的 ESM 模块内联进同一个 `function(module, exports, req)` 作用域内，因此 `factory.toString()` 依然天然自包含！唯一需要注意的是若加载器本身挂载了工具属性（如 `req.d`、`req.n`、`req.o`、`req.r`），只需将这 4 个各占 1~3 行的标准辅助方法一并拷入微加载器 `R` 即可完全兼容。
3. **何时果断放弃扣代码转向 JSRPC？**
   遵循**“两小时熔断法则”**：如果通过动态依赖裁剪导出的最小 Bundle 超过 `500 KB`，或者内部混有单文件超 `150 KB` 的 `while-switch` 字节码解释器（JSVMP）且深度读取 `document.cookie`、`canvas`、`performance.now()` 时序校验，立即切换为第 4 节的 **Chunk Push 寄生注入 + WebSocket JSRPC**，在 15 分钟内即可建立稳定、免补环境的生产级签名服务。
