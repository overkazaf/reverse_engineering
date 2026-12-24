---
title: "CORS 与同源策略"
date: 2024-07-29
lastmod: 2026-12-24
type: posts
tags: ["Web", "HTTP", "代理池", "JavaScript", "基础知识", "DEX"]
weight: 10
---

# CORS 与同源策略

## 概述

同源策略 (Same-Origin Policy, SOP) 是浏览器最核心的安全机制，而 CORS (Cross-Origin Resource Sharing) 是 SOP 的各种 "例外" 之一。理解它们对于调试 API 请求失败、跨域注入攻击以及本地搭建测试环境至关重要。

---

## 同源策略 (SOP)

### 1. 定义

两个 URL 说它们是“同源”的，必须满足三个条件完全相同：

1. **协议 (Protocol)**: 都是 `http` 或都是 `https`。
2. **域名 (Domain)**: 如 `www.example.com`。
3. **端口 (Port)**: 如 `80`, `443`。

如果不同源，浏览器会限制：

- **Cookie, LocalStorage, IndexedDB** 读取。
- **DOM** 访问 (如 iframe)。
- **AJAX** 请求发送 (实际上请求通常能发出，但响应会被浏览器拦截，除非服务器允许 CORS)。

### 2. [Reverse Engineering Context] 为什么我的本地测试失败了？

很多时候，你把别人的 JS 代码 down 下来，在本地开个 `file://` 或 `localhost:8000` 运行，结果发现 API 请求全都报红：
`Access to fetch at ... from origin ... has been blocked by CORS policy`。

**原因**: 目标服务器只允许特定的域名（它的官网）访问，你的 `localhost` 不是它允许的源。

---

## CORS (跨域资源共享)

CORS 是一种机制，它使用额外的 HTTP 头来告诉浏览器：让运行在一个 origin (domain) 上的 Web 应用被准许访问来自不同源服务器上的指定的资源。

### 1. 简单请求 vs 预检请求

- **简单请求**: (GET, POST, HEAD, 且 Content-Type 是 application/x-www-form-urlencoded, multipart/form-data, text/plain 之一)。

- 浏览器直接发请求。
- 看响应头有没有 `Access-Control-Allow-Origin`。

- **预检请求 (Preflight)**: (带自定义 Header, 或 Content-Type 是 application/json 等)。
- 浏览器先发一个 `OPTIONS` 方法的请求。
- 服务器同意了 (`Access-Control-Allow-Methods`, `Access-Control-Allow-Headers`)，浏览器才发真正的请求。

### 2. 关键响应头

- `Access-Control-Allow-Origin`: `*` 或 `https://your-site.com`。
- `Access-Control-Allow-Credentials`: `true` (允许带 Cookie)。

---

## 逆向中的 CORS 绕过技巧

当你需要本地调试目标网站的 API，或者在自己的网站上调用别人的 API 时，必须处理 CORS。

### 1. 浏览器插件 / 启动参数

最简单的方法是关掉浏览器的安全策略（仅限调试用！）。

- **Chrome 启动参数**: `--disable-web-security --user-data-dir="/tmp/xxxx"`。

### 2. 配置反向代理 (Reverse Proxy)

这是最稳健的方法。使用 Nginx 或 Node.js 中间件，把你的请求“伪装”成同源。

**场景**:

- 本地开发环境: `localhost:3000`
- 目标 API: `api.target.com`

**Node.js 代理 (http-proxy-middleware)**:

```javascript
// 你发给 localhost:3000/api/xxx
// 代理转发给 api.target.com/api/xxx
// 并在转发时修改 Origin 头，欺骗服务器
pathRewrite: {'^/api': ''},
changeOrigin: true, // 关键：把请求头中的 Host/Origin 修改为目标域名
```

### 3. JSONP (过时但仍存在)

老旧的跨域方案，利用 `<script>` 标签不受 SOP 限制的特性。

- **特征**: URL 里有个 `callback=xxx`。
- **逆向**: 直接把 URL 里的 callback 改成你自己的函数名，或者直接请求拿到 JS 代码里面就是数据。

---

## 实战演练场：本地联调线上加密接口时突破 CORS 拦截的三种落地方案

在 Web 逆向中，最典型的痛点是：**你把目标网站的混淆签名 JS 扣到了本地 `http://localhost:8080/harness.html` 中联调，签名算出来了，但一调用 `fetch("https://api.target.com/v1/order", { headers: { "X-Sign": sign } })` 就被浏览器红字拦截：**

> `Access to fetch at 'https://api.target.com/v1/order' from origin 'http://localhost:8080' has been blocked by CORS policy: Response to preflight request doesn't pass access control check...`

下面给出按**安全性与稳定性从高到低排列**的三种实战落地方案，任选其一即可立刻打通本地测试闭环。

---

### 方案 1（最稳妥推荐）：30 行本地透明反向代理（自动接管 `OPTIONS` 预检 + 伪造 `Origin`）

相比关闭浏览器安全策略，本地起一个轻量级反向代理不仅**零安全风险**，还能**自动把请求头里的 `Origin` 与 `Referer` 改写为线上官网域名**（否则很多后端 WAF 即使过了浏览器 CORS，也会因为校验 `Origin !== https://www.target.com` 而返回 `403 Forbidden`！）。

下面分别提供 **Node.js 零依赖版**（推荐，Node 18+ 直接运行）与 **Python `aiohttp` 异步版**，任选你熟悉的一个保存运行即可：

#### 版本 A：Node.js 18+ 零依赖版 (`cors_proxy.mjs`)

```javascript
// cors_proxy.mjs —— 无需 npm install，直接运行: node cors_proxy.mjs
import http from "node:http";

const TARGET_ORIGIN = process.env.TARGET || "https://httpbin.org"; // 改为目标接口域名，如 https://api.target.com
const PORT = 9000;

http.createServer(async (req, res) => {
  // 动态回显请求方 Origin 与自定义头，完美兼容 credentials: "include" 及任意 X-Sign 签名头
  const corsHeaders = {
    "Access-Control-Allow-Origin": req.headers.origin || "*",
    "Access-Control-Allow-Credentials": "true",
    "Access-Control-Allow-Methods": "GET, POST, PUT, DELETE, PATCH, OPTIONS",
    "Access-Control-Allow-Headers": req.headers["access-control-request-headers"] || "Content-Type, X-Sign, Authorization",
  };
  if (req.method === "OPTIONS") {
    res.writeHead(204, corsHeaders); // 直接在本地秒回 OPTIONS 预检，不惊动线上风控！
    return res.end();
  }

  const chunks = [];
  for await (const chunk of req) chunks.push(chunk);
  const fwdHeaders = { ...req.headers, origin: TARGET_ORIGIN, referer: `${TARGET_ORIGIN}/` };
  for (const h of ["host", "content-length", "accept-encoding"]) delete fwdHeaders[h];

  const upstream = await fetch(`${TARGET_ORIGIN}${req.url}`, {
    method: req.method,
    headers: fwdHeaders,
    body: ["GET", "HEAD"].includes(req.method) ? undefined : Buffer.concat(chunks),
    redirect: "manual",
  });
  const outHeaders = Object.fromEntries(upstream.headers.entries());
  for (const h of ["content-encoding", "content-length", "transfer-encoding"]) delete outHeaders[h];
  res.writeHead(upstream.status, { ...outHeaders, ...corsHeaders });
  res.end(Buffer.from(await upstream.arrayBuffer()));
}).listen(PORT, "127.0.0.1", () => {
  console.log(`[CORS Proxy] http://127.0.0.1:${PORT} -> ${TARGET_ORIGIN}`);
});
```

#### 版本 B：Python `aiohttp` 版 (`cors_proxy.py`)

```python
# cors_proxy.py —— 安装依赖: pip install aiohttp && python3 cors_proxy.py
import aiohttp
from aiohttp import web

TARGET_ORIGIN = "https://httpbin.org"  # 改为线上目标域名，如 https://api.target.com

def make_cors(req: web.Request) -> dict:
    return {
        "Access-Control-Allow-Origin": req.headers.get("Origin", "*"),
        "Access-Control-Allow-Credentials": "true",
        "Access-Control-Allow-Methods": "GET, POST, PUT, DELETE, OPTIONS",
        "Access-Control-Allow-Headers": req.headers.get("Access-Control-Request-Headers", "*"),
    }

async def handle(req: web.Request) -> web.Response:
    cors = make_cors(req)
    if req.method == "OPTIONS":
        return web.Response(status=204, headers=cors)
    skip_req = {"host", "origin", "referer", "content-length", "accept-encoding"}
    headers = {k: v for k, v in req.headers.items() if k.lower() not in skip_req}
    headers.update({"Origin": TARGET_ORIGIN, "Referer": f"{TARGET_ORIGIN}/"})
    async with req.app["session"].request(
        req.method, f"{TARGET_ORIGIN}{req.rel_url}", headers=headers, data=await req.read(), allow_redirects=False
    ) as resp:
        skip_resp = {"transfer-encoding", "content-encoding", "content-length", "access-control-allow-origin"}
        out_hdrs = {k: v for k, v in resp.headers.items() if k.lower() not in skip_resp}
        return web.Response(status=resp.status, body=await resp.read(), headers={**out_hdrs, **cors})

async def init_app() -> web.Application:
    app = web.Application()
    app["session"] = aiohttp.ClientSession()
    async def cleanup(a): await a["session"].close()
    app.on_cleanup.append(cleanup)
    app.router.add_route("*", "/{path:.*}", handle)
    return app

web.run_app(init_app(), host="127.0.0.1", port=9000)
```

**一键联调验证**：启动代理后，将你本地测试页中的请求域名从 `https://httpbin.org/post` 改为 `http://127.0.0.1:9000/post`：

```javascript
// 在任意本地页面 (如 http://localhost:8080) 的 Console 中测试带自定义签名头的跨域 POST：
fetch("http://127.0.0.1:9000/post?ts=" + Date.now(), {
  method: "POST",
  headers: { "Content-Type": "application/json", "X-Sign": "fnv1a_24044b5c" },
  body: JSON.stringify({ skuId: 10086 }),
})
  .then((r) => r.json())
  .then((data) => console.log("跨域联调成功！上游收到的伪装请求头:", data.headers));
```

---

### 方案 2：Chrome DevTools `Override Headers` 零代码覆盖响应头

如果目标接口属于**简单请求**，或者服务器对 `OPTIONS` 预检本身已返回 `2xx` 状态码（只是缺少 `Access-Control-Allow-Origin` 头），你可以直接在 Chrome DevTools 里**零代码改写响应头**：

1. 打开 Chrome DevTools (`F12`) -> 切到 **Network（网络）** 面板，触发一次报错的跨域请求。
2. 在请求列表中**右键点击**被 CORS 拦截的请求 -> 选择 **Override headers（覆盖标头）**。
3. 如果首次使用本地覆盖，DevTools 顶部会弹出提示条，点击 **Select folder** 选择任意本地空文件夹（如 `~/devtools_overrides`）并在浏览器弹窗中点击 **「允许」**。
4. 在右侧打开的 **Headers -> Response Headers** 区域点击 **Add header**：
   - **不带 Cookie 的普通请求**：添加 `Access-Control-Allow-Origin: *` 以及 `Access-Control-Allow-Headers: *`。
   - **携带 Cookie（`credentials: "include"`）的请求**：浏览器规范禁止同时使用 `*` 与 `Allow-Credentials: true`！此时必须填写精确源：
     - `Access-Control-Allow-Origin: http://localhost:8080`
     - `Access-Control-Allow-Credentials: true`
     - `Access-Control-Allow-Headers: Content-Type, X-Sign, Authorization`
5. 勾选面板左上角（或 **Sources -> Overrides** 下）的 **Enable Local Overrides**，刷新页面重试即可生效（被覆盖的请求旁会出现紫色圆点标记）。

> ⚠️ **局限性提醒**：如果线上服务器对 `OPTIONS` 预检请求直接返回了 `403` / `405 Method Not Allowed`，仅靠 DevTools Override Headers **无法修改 HTTP 状态码**，此时请直接用**方案 1** 的本地反向代理。

---

### 方案 3：独立隔离目录启动调试用 Chrome（`--disable-web-security`）及安全红线

当你调试的是高度复杂的整站克隆或跨多层 `iframe` 沙箱通信（连 DOM 同源限制都要一并解除）时，可以通过命令行参数临时关闭同源策略启动一个**完全独立的调试浏览器实例**：

```bash
# macOS
open -na "Google Chrome" --args \
  --user-data-dir="/tmp/chrome_re_sandbox" \
  --disable-web-security \
  --no-first-run

# Linux
google-chrome \
  --user-data-dir="/tmp/chrome_re_sandbox" \
  --disable-web-security \
  --no-first-run &

# Windows (PowerShell)
& "C:\Program Files\Google\Chrome\Application\chrome.exe" `
  --user-data-dir="$env:TEMP\chrome_re_sandbox" `
  --disable-web-security `
  --no-first-run
```

#### 必须严守的四条安全红线

1. **必须配合全新的 `--user-data-dir` 独立空目录**：一是从 Chrome 48 起不指定独立用户目录该参数直接不生效（防止被已运行的日常 Chrome 进程合并忽略）；二是彻底物理隔离你的个人书签、密码库与登录态 Cookie！
2. **严禁在该窗口登录任何个人账号或浏览无关网页**：关闭 SOP 后，你在该窗口打开的**任何网页**（包括被挂马的第三方广告脚本）都能直接通过 `fetch` 或 `iframe` 跨域读取同窗口其他站点的 DOM、Token 与敏感接口响应！
3. **跨 `iframe` 进程隔离补充说明**：现代 Chrome 默认启用了 Site Isolation（站点隔离），如果除网络请求外还需要跨源读写 `iframe.contentWindow`，才需额外附加 `--disable-site-isolation-trials`（风险极高，仅限本地离线靶场使用）。
4. **用完即焚**：调试结束后立即关闭该 Chrome 实例并清理临时目录（`rm -rf /tmp/chrome_re_sandbox`）。

---

## 总结

SOP 是浏览器的“围墙”，CORS 是墙上的“门”。

- **正向开发**: 配置服务器开门。
- **逆向分析**: 既然墙是浏览器建的，那不管是关掉浏览器的墙（启动参数），还是骗服务器我是自己人（代理修改 Origin），目标都是为了让数据流通。
