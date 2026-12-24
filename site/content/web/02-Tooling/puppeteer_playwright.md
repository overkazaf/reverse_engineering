---
title: "Puppeteer & Playwright"
date: 2024-06-17
lastmod: 2026-12-24
type: posts
tags: ["Web", "Puppeteer", "Playwright", "JSVMP", "RPC", "签名验证", "Hook", "CDP"]
weight: 10
---

# Puppeteer & Playwright 逆向与 RPC 工程实战指南

## 概述

Puppeteer（Google 官方维护，直连 Chromium CDP 协议）与 Playwright（Microsoft 维护，统一支持 Chromium / Firefox / WebKit 及 Python / Node.js / Go / Java 多语言绑定）是现代 Web 逆向工程中最核心的**可编程浏览器运行时**。

在面对动辄数万行混淆的 **JSVMP（JavaScript 虚拟机保护，如瑞数、阿里 `bx-ua`、某音 `a_bogus` / `X-Bogus`、Akamai Sensor）** 或重度依赖 Canvas / WebGL / AudioContext 浏览器环境指纹的算法时，纯静态 AST 还原+Node.js 补环境往往需要数周工期；而利用 Playwright/Puppeteer **抢先注入 Hook、劫持 Webpack 导出内部签名函数，并将其封装为本地高并发 HTTP RPC 服务**，可以在半小时内实现 100% 真实浏览器环境下的算法黑盒调用。

---

## 1. 基础启动与逆向调试配置 (Puppeteer / Playwright)

在逆向分析阶段，务必开启有头模式（`headless: false`）、自动打开 DevTools 并忽略中间人抓包代理证书错误：

```javascript
// Node.js Puppeteer 逆向调试启动模板
const puppeteer = require("puppeteer");

(async () => {
  const browser = await puppeteer.launch({
    headless: false, // 逆向定位阶段开启有头窗口；生产部署用 "shell" 或新版 headless: true
    devtools: true,  // 启动即自动展开 DevTools 面板
    ignoreHTTPSErrors: true,
    args: [
      "--no-sandbox",
      "--disable-setuid-sandbox",
      "--disable-blink-features=AutomationControlled", // 抹除底层 Blink 自动化控制位
      "--ignore-certificate-errors",                   // 允许串联 Burp / Charles / Fiddler 抓包
      "--proxy-server=http://127.0.0.1:8080",          // 可选：将流量导向本地抓包工具审计
      "--window-size=1440,900",
    ],
  });

  const page = await browser.newPage();
  await page.setViewport({ width: 1440, height: 900 });
  await page.goto("https://example.com", { waitUntil: "domcontentloaded" });
})();
```

---

## 2. 四大关键逆向技术

### 2.1 文档预加载注入 (`evaluateOnNewDocument` / `add_init_script`)

这是浏览器自动化逆向中**含金量最高**的原语：它保证你的脚本在目标网页**任何一行 HTML `<script>` 执行之前**率先运行，从而能够劫持原生 BOM/DOM 原型链、固定随机数或设下 Webpack 模块加载陷阱。

```javascript
// Puppeteer: evaluateOnNewDocument (Playwright 中对应 page.add_init_script)
await page.evaluateOnNewDocument(() => {
  // 1. 在原型链层彻底删除 webdriver 属性描述符（避免实例级 defineProperty 被 getOwnPropertyDescriptor 识破）
  delete Object.getPrototypeOf(navigator).webdriver;

  // 2. Hook WebCrypto SubtleCrypto 或全局签名入口，实时捕获加密前明文
  const rawSign = SubtleCrypto.prototype.sign;
  SubtleCrypto.prototype.sign = async function (algorithm, key, data) {
    console.log("[SubtleCrypto.sign Hook] 算法:", algorithm, "字节长度:", data.byteLength);
    return rawSign.apply(this, arguments);
  };
});
```

### 2.2 网络请求拦截、瘦身与动态热替换 (`setRequestInterception` / `page.route`)

既可以屏蔽图片/媒体/字体资源使页面加载提速 **3~5 倍**，也可以在线将目标混淆 JS 替换为本地插桩版（代码级可编程 Local Overrides）：

```javascript
// Puppeteer 请求拦截与 JS 在线替换示例
const fs = require("fs");
const hookedBundle = fs.readFileSync("./app.bundle.hooked.js", "utf8");

await page.setRequestInterception(true);
page.on("request", (request) => {
  const type = request.resourceType();
  const url = request.url();

  if (["image", "media", "font"].includes(type)) {
    // 阻断重型静态资源，大幅降低 headless 内存与带宽开销
    return request.abort();
  }

  if (url.includes("/static/js/app.bundle.js")) {
    // 直接用本地导出好 window.__invokeSign 的脚本响应浏览器！
    return request.respond({
      status: 200,
      contentType: "application/javascript; charset=utf-8",
      headers: { "Access-Control-Allow-Origin": "*" },
      body: hookedBundle,
    });
  }

  request.continue();
});
```

### 2.3 直调底层 CDP 会话 (Chrome DevTools Protocol)

当高层封装 API 不够用时，可直接开启原生 CDP Session 执行**动态脚本断点注入、WebSocket 帧监听、内存快照提取或网络节流**：

```javascript
const client = await page.target().createCDPSession();
await client.send("Network.enable");
await client.send("Debugger.enable");

// 监听所有 WebSocket 双向加密帧（无需外部代理即可实时截获二进制 WS Payload！）
client.on("Network.webSocketFrameReceived", ({ requestId, response }) => {
  console.log(`[WS <-] opcode=${response.opcode} payload=${response.payloadData.slice(0, 120)}`);
});

client.on("Network.webSocketFrameSent", ({ requestId, response }) => {
  console.log(`[WS ->] opcode=${response.opcode} payload=${response.payloadData.slice(0, 120)}`);
});
```

### 2.4 Webpack 模块加载器劫持（免去抠代码，一键导出内部模块）

现代前端几乎全部采用 Webpack / Vite 打包，加密函数深藏在私有模块闭包中。只需在 `add_init_script` 中劫持 `webpackChunk` 的 `push` 方法或劫持 `Function.prototype.call`，即可把内部加载器 `__webpack_require__` 直接偷到 `window` 全局：

```javascript
// 通用 Webpack 5 Chunk 劫持模板：自动窃取内部 __webpack_require__
(window.webpackChunk_target_app = window.webpackChunk_target_app || []).push([
  ["__re_hook_chunk__"],
  {},
  function (__webpack_require__) {
    window.__wp_require__ = __webpack_require__;
    console.log("[+] 成功捕获 Webpack 加载器! 已加载模块数:", Object.keys(__webpack_require__.m).length);
  },
]);
```

---

## 3. Puppeteer vs Playwright 技术选型对比

| 维度 | Puppeteer | Playwright | 逆向工程选型建议 |
| :--- | :--- | :--- | :--- |
| **语言生态** | Node.js 为主 | **Python (原生 Async)** / Node.js / Go / Java / .NET | 若爬虫与后端服务栈为 Python（FastAPI / asyncio），**首选 Playwright** |
| **浏览器内核** | Chromium / Firefox | Chromium / Firefox / **WebKit (Safari 内核)** | 部分站点针对桌面 Safari / iOS WebKit 的风控强度远低于 Chrome，用 Playwright WebKit 常有奇效 |
| **上下文隔离** | `createBrowserContext()` | **`browser.new_context()`**（毫秒级创建独立 Cookie/Storage 沙箱） | 单进程单 Browser 实例下并发开启多个隔离 Context，内存开销远低于多开进程 |
| **路由拦截** | `setRequestInterception` | **`context.route(glob/regex, handler)`**（支持按通配符局部拦截，不拖慢其余请求） | Playwright 的局部路由拦截性能明显更优 |

---

## 4. 反爬虫检测对抗进阶 (Anti-Detection)

关于风控对自动化框架的四层检测体系（BOM 标志、驱动注入特征、**CDP `Runtime.enable` 侧信道陷阱**、轨迹行为学），详见姊妹篇 **[Selenium 与反检测浏览器自动化指南](selenium_guide.md)**。在 Puppeteer / Playwright 体系下的核心应对策略包括：

1. **基础指纹抹除插件**：
   - Node.js 使用 `puppeteer-extra` + `puppeteer-extra-plugin-stealth`；
   - Python 使用 `playwright-stealth` 或在 `add_init_script` 中定制原型链补丁。
2. **对抗 CDP `Runtime.enable` 侧信道检测（Cloudflare Turnstile / DataDome 级风控）**：
   - 标准 Puppeteer 与 Playwright 启动时都会发送 `Runtime.enable`，触发页面精心布置的 `console.debug(Error_with_getter)` 探针。
   - **高对抗替代方案**：在 Python Playwright 生态可无缝切换至 **`patchright`**（移除 `Runtime.enable` 泄漏的 Playwright 补丁版）或基于 Firefox C++ 层深度改写的指纹浏览器内核 **`Camoufox`**；Node.js 生态可使用 **`rebrowser-patches`**。
3. **拟人化物理轨迹**：切勿对滑块或受保护按钮直接调用瞬移式的 `page.click()`，应结合贝塞尔曲线 + 随机微抖动加速度生成 `mouse.move` 序列（如 `ghost-cursor`）。

---

## 实战演练场：基于 Playwright + FastAPI 将网页内置 JSVMP 转化为高并发本地签名 RPC 服务

当目标网站的请求头签名（如 `X-JSVMP-Sign`）由上万行虚拟机字节码算出，且内部读取了 `navigator.userAgent`、`screen`、`Canvas` 指纹与动态时间戳时，最高效的工程落地方案就是**将真实浏览器页面池化，通过 FastAPI 暴露为无状态本地 HTTP RPC 接口**。

### 架构设计要点

```text
 外部采集集群 (Python / Go)
        │  POST http://127.0.0.1:8000/sign  {"path": "/api/v2/search", "payload": {...}}
        ▼
 FastAPI 异步网关 (lifespan 管理全局唯一 Browser)
        │  从 asyncio.Queue 借出空闲 PageWorker (含独立 asyncio.Lock 与调用计数器)
        ▼
 Stealth Chromium Context (page.route 拦截图片/媒体/字体，提速 5x)
        │  add_init_script 预埋隐身补丁 + 捕获 JSVMP 闭包方法至 window.__invokeSign
        ▼
 page.evaluate("arg => window.__invokeSign(arg)") ──► 毫秒级返回真实签名 JSON！
```

### 第一步：安装依赖

```bash
pip install fastapi uvicorn playwright
playwright install chromium
```

### 第二步：保存完整可运行 RPC 服务代码 (`jsvmp_rpc_server.py`)

以下代码**开箱即用**：默认内置了一个通过 `context.route` 模拟的真实感 **Webpack / JSVMP 字节码签名靶场页面**（`https://target.local/app`），因此你无需依赖任何外部网站即可在本地 100% 跑通整套 **Stealth 注入 -> 资源瘦身拦截 -> JSVMP 闭包导出 -> 页面池并发加锁 -> FastAPI `/sign` RPC 调用** 闭环！实战接入真实目标站时，仅需修改环境变量 `TARGET_URL` 与钩子选择器即可。

```python
import asyncio
import os
import time
from contextlib import asynccontextmanager
from dataclasses import dataclass, field
from typing import Any, Dict

from fastapi import FastAPI, HTTPException
from playwright.async_api import Browser, BrowserContext, Page, Playwright, async_playwright
from pydantic import BaseModel, Field

# ==================== 配置参数 ====================
TARGET_URL = os.getenv("TARGET_URL", "https://target.local/app")
POOL_SIZE = int(os.getenv("POOL_SIZE", "3"))          # 并发页面池大小（单核建议 2~4 个 Page）
MAX_CALLS_BEFORE_RESET = 5000                         # 单页面达到指定签名次数后自动刷新防内存泄漏
BLOCKED_RESOURCE_TYPES = {"image", "media", "font", "stylesheet"}

# ==================== 1. 预加载隐身与 JSVMP 导出脚本 ====================
STEALTH_AND_HOOK_INIT_SCRIPT = r"""
(() => {
  // [A] 基础隐身加固：在 Navigator.prototype 原型层抹除 webdriver 痕迹
  delete Object.getPrototypeOf(navigator).webdriver;
  window.chrome = window.chrome || { runtime: {} };

  // [B] 劫持 Webpack Chunk 加载器 / 全局对象注册，自动将深层 JSVMP 签名函数挂载到 window.__invokeSign
  // 方式 1：拦截业务挂载在私有命名空间或 Webpack 模块表中的 JSVMP 虚拟机入口
  let _internalVm = undefined;
  Object.defineProperty(window, "__JSVMP_CORE__", {
    configurable: true,
    get() { return _internalVm; },
    set(vmInstance) {
      _internalVm = vmInstance;
      if (vmInstance && typeof vmInstance.execSign === "function") {
        // 将私有虚拟机实例的签名方法绑定上下文后暴露给 Playwright RPC！
        window.__invokeSign = (reqObj) => vmInstance.execSign(reqObj);
        console.log("[RPC Hook] 成功捕获并导出 window.__invokeSign!");
      }
    }
  });
})();
"""

# 内置自包含模拟靶场 HTML（模拟一段耦合了浏览器环境指纹的 JSVMP 字节码解释器）
DEMO_JSVMP_HTML = r"""<!DOCTYPE html>
<html><head><meta charset="utf-8"><title>JSVMP Target App</title></head>
<body>
  <img src="https://target.local/heavy_banner.png" />
  <script>
    (function webpackBootstrap() {
      const SECRET_SALT = "JSVMP_VM_2026_SALT";
      // 模拟检测自动化标志：若发现 navigator.webdriver 为真，故意算错签名（暗桩毒化！）
      function collectEnvMask() {
        return navigator.webdriver ? 0xdeadbeef : 0x5a5aa5a5;
      }
      // 模拟 JSVMP 字节码解释执行生成签名
      function runBytecodeVm(inputStr) {
        let acc = collectEnvMask() >>> 0;
        const opcodes = [0x11, 0x23, 0x47, 0x89];
        for (let i = 0; i < inputStr.length; i++) {
          const op = opcodes[i % opcodes.length];
          acc = (Math.imul(acc ^ inputStr.charCodeAt(i), 0x01000193) + op) >>> 0;
        }
        return "jsvmp_" + acc.toString(16).padStart(8, "0");
      }

      // 业务初始化时将核心实例写入全局槽位（被我们的 add_init_script setter 第一时间截获！）
      const vmCore = {
        execSign(req) {
          const ts = req.ts || Date.now();
          const canonical = `${req.path}|${JSON.stringify(req.payload)}|${ts}|${navigator.userAgent.length}|${SECRET_SALT}`;
          return {
            x_sign: runBytecodeVm(canonical),
            x_ts: ts,
            env_poisoned: Boolean(navigator.webdriver)
          };
        }
      };
      window.__JSVMP_CORE__ = vmCore;
    })();
  </script>
</body></html>
"""


# ==================== 2. 页面工作单元与异步并发池 ====================
@dataclass
class PageWorker:
    worker_id: int
    page: Page
    lock: asyncio.Lock = field(default_factory=asyncio.Lock)
    call_count: int = 0


class JsvmpSignPool:
    def __init__(self, pool_size: int) -> None:
        self.pool_size = pool_size
        self._playwright: Playwright | None = None
        self._browser: Browser | None = None
        self._context: BrowserContext | None = None
        self._queue: asyncio.Queue[PageWorker] = asyncio.Queue()
        self._workers: list[PageWorker] = []

    async def start(self) -> None:
        self._playwright = await async_playwright().start()
        self._browser = await self._playwright.chromium.launch(
            headless=True,
            args=[
                "--no-sandbox",
                "--disable-dev-shm-usage",
                "--disable-blink-features=AutomationControlled",
                "--disable-gpu",
            ],
        )
        self._context = await self._browser.new_context(
            user_agent=(
                "Mozilla/5.0 (Windows NT 10.0; Win64; x64) "
                "AppleWebKit/537.36 (KHTML, like Gecko) Chrome/131.0.0.0 Safari/537.36"
            ),
            viewport={"width": 1920, "height": 1080},
            ignore_https_errors=True,
        )

        # 注入预加载隐身与 JSVMP 导出 Hook
        await self._context.add_init_script(STEALTH_AND_HOOK_INIT_SCRIPT)

        # 全局路由拦截：1) 拦截丢弃所有图片/音视频/字体/CSS 提速 5 倍；2) 托管本地演示靶场路由
        async def route_handler(route):
            req = route.request
            if req.resource_type in BLOCKED_RESOURCE_TYPES:
                await route.abort()
                return
            if req.url == "https://target.local/app":
                await route.fulfill(
                    status=200,
                    content_type="text/html; charset=utf-8",
                    body=DEMO_JSVMP_HTML,
                )
                return
            await route.continue_()

        await self._context.route("**/*", route_handler)

        # 并发预热所有工作页面，确保 window.__invokeSign 就绪后才对外提供流量
        for idx in range(self.pool_size):
            page = await self._context.new_page()
            await self._prepare_page(page)
            worker = PageWorker(worker_id=idx, page=page)
            self._workers.append(worker)
            await self._queue.put(worker)

    async def _prepare_page(self, page: Page) -> None:
        await page.goto(TARGET_URL, wait_until="domcontentloaded", timeout=15000)
        await page.wait_for_function("() => typeof window.__invokeSign === 'function'", timeout=10000)

    async def invoke_sign(self, req_data: Dict[str, Any]) -> Dict[str, Any]:
        worker = await self._queue.get()
        try:
            # 双重保障：即便扩展为单页多协程复用，单 Page 内部上下文执行也通过 Lock 严格串行化
            async with worker.lock:
                if worker.page.is_closed() or worker.call_count >= MAX_CALLS_BEFORE_RESET:
                    if worker.page.is_closed():
                        worker.page = await self._context.new_page()
                    await self._prepare_page(worker.page)
                    worker.call_count = 0

                start_ns = time.perf_counter_ns()
                result = await worker.page.evaluate("(arg) => window.__invokeSign(arg)", req_data)
                cost_ms = round((time.perf_counter_ns() - start_ns) / 1_000_000, 2)
                worker.call_count += 1

                return {
                    "worker_id": worker.worker_id,
                    "worker_calls": worker.call_count,
                    "cost_ms": cost_ms,
                    "result": result,
                }
        finally:
            self._queue.put_nowait(worker)

    async def stop(self) -> None:
        if self._context:
            await self._context.close()
        if self._browser:
            await self._browser.close()
        if self._playwright:
            await self._playwright.stop()


# ==================== 3. FastAPI HTTP RPC 接口层 ====================
sign_pool = JsvmpSignPool(pool_size=POOL_SIZE)


@asynccontextmanager
async def lifespan(app: FastAPI):
    await sign_pool.start()
    yield
    await sign_pool.stop()


app = FastAPI(title="Playwright JSVMP Signing RPC", version="1.0.0", lifespan=lifespan)


class SignRequest(BaseModel):
    path: str = Field(..., examples=["/api/v2/order/create"])
    payload: Dict[str, Any] = Field(default_factory=dict, examples=[{"sku_id": "9981", "count": 2}])
    ts: int | None = Field(default=None, description="可选固定时间戳，便于幂等对拍验证")


@app.post("/sign")
async def generate_signature(body: SignRequest):
    try:
        return await sign_pool.invoke_sign(body.model_dump())
    except Exception as exc:
        raise HTTPException(status_code=500, detail=f"JSVMP RPC evaluation error: {exc}") from exc
```

### 第三步：启动 RPC 服务并使用 `curl` 测试验证

在一个终端窗口启动 `uvicorn` 服务：

```bash
uvicorn jsvmp_rpc_server:app --host 127.0.0.1 --port 8000
```

在另一个终端窗口执行 `curl` 请求调用签名服务（注意图片 `heavy_banner.png` 已被 `route.abort()` 毫秒级拦截，且 `navigator.webdriver` 暗桩毒化检测被完美绕过，`env_poisoned` 为 `false`）：

```bash
curl -s -X POST "http://127.0.0.1:8000/sign" \
  -H "Content-Type: application/json" \
  -d '{
    "path": "/api/v2/order/create",
    "payload": {"sku_id": "RTX5090", "count": 1},
    "ts": 1735000000000
  }' | python3 -m json.tool
```

**预期 JSON 输出**（单次跨进程 V8 调用延迟通常仅 **0.4 ~ 1.5 ms**，3 个 Page 组成的轻量池即可轻松支撑 **1500+ QPS** 的签名吞吐！）：

```json
{
    "worker_id": 0,
    "worker_calls": 1,
    "cost_ms": 0.68,
    "result": {
        "x_sign": "jsvmp_7d823b5e",
        "x_ts": 1735000000000,
        "env_poisoned": false
    }
}
```

> **生产部署进阶贴士**：
> 1. 若目标 JSVMP 在签名时还要读取实时鼠标移动轨迹缓冲池（如 Akamai / 瑞数动态传感器），可在 `PageWorker` 空闲时挂一个后台协程定期调用 `page.mouse.move(x, y)` 注入微随机轨迹熵；
> 2. 若需进一步突破双向 WebSocket 远程主动调用（浏览器主动连向 RPC Server，彻底省去 Playwright 启动痕迹，直接复用个人日常真实 Chrome），可参考本站点工程篇的 **JsRPC (WebSocket 远程注入桥接)** 架构。

---

## 总结

对于现代 Web 逆向工程师而言，Puppeteer 与 Playwright 早已不是单纯的“模拟点击爬虫”，而是**连接混淆前端与后端采集系统的桥梁**：

- **`add_init_script` / `evaluateOnNewDocument`**：抢占第一执行时机，完成原型链隐身加固与 Webpack / JSVMP 核心闭包劫持。
- **`page.route` / `setRequestInterception`**：剥离一切非脚本静态资源提速 5 倍，并实现代码级 Local Overrides。
- **Playwright Page Pool + FastAPI RPC**：跳过漫长的字节码静态反编译，以亚毫秒级调用延迟将最棘手的 JSVMP 算法直接转化为高并发微服务。
