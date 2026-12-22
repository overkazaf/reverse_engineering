---
title: "Burp Suite 逆向工程深度实战指南"
date: 2024-05-14
lastmod: 2026-12-22
type: posts
tags: ["Web", "Burp Suite", "抓包", "签名验证", "HTTP2", "TLS指纹", "Montoya"]
weight: 10
---

# Burp Suite 逆向工程深度实战指南

## 概述

Burp Suite 不仅是安全渗透测试的行业标杆，更是 Web 与移动端 API 逆向分析中控制力最强的交互式中间人（MITM）工作台。相比普通抓包查看器，Burp Suite 的核心优势在于**可编程流量改写、控制变量法签名验证（Repeater）、HTTP/2 帧精细操纵、WebSocket 实时劫持以及基于 Montoya API 的自动重签名流水线**。

---

## 1. 基础代理与隐形代理 (Invisible Proxying)

### 标准 HTTPS 拦截配置
1. `Proxy -> Proxy settings -> Proxy listeners`：绑定 `127.0.0.1:8080`（如需给同一局域网手机抓包，切换为 `All interfaces` 或局域网 IP）。
2. 访问 `http://burpsuite` 下载 `cacert.der`：
   - **桌面端**：建议使用 Burp 内置的 **Open Browser**（预置信任证书且与个人主浏览器完全隔离，免去污染系统证书库）。
   - **Android 14/15 真机**：转为 `<subject_hash_old>.0` 并绑定挂载至 `/apex/com.android.conscrypt/cacerts`（完整脚本见 **[Android 环境配置指南](../../../android/00-Quick-Start/setup.md)**）。

### Invisible Proxy（专治不走系统代理的桌面客户端 / 二进制程序）
当逆向 Electron 内嵌 C++ 模块、Go/Rust 命令行客户端或强制 `Proxy.NO_PROXY` 的程序时：
1. 修改系统 `/etc/hosts`，将目标域名 `api.target.com` 指向 `127.0.0.1`。
2. 在 Burp 新建监听 `127.0.0.1:443` -> `Request handling` 勾选 **`Support invisible proxying`**（Burp 会直接从 TLS 握手的 SNI 扩展与 `Host` 头解析真实目标主机并透明转发）。

---

## 2. 关键痛点突破：规避服务端对 Burp TLS 指纹 (JA3/JA4) 的封杀！

在现代逆向中经常遇到一种诡异现象：**“浏览器正常打开网页，但只要一挂上 Burp Suite 代理，Cloudflare / Akamai / 大厂网关就直接返回 `403 Forbidden` 或弹无限验证码！”**

- **根本原因**：浏览器与 Burp 之间是一段 TLS 连接，而 **Burp 与目标服务器之间是另一段由 Java JSSE 发起的全新 TLS 连接**！服务端 WAF 检测到 Java 极度明显的 JA3/JA4 与 HTTP/2 指纹，直接封杀了代理出口。
- **根治架构（串联上游 TLS 伪装代理链）**：
  ```text
  Browser / App ──► Burp Suite (127.0.0.1:8080) ──► 本地 TLS 指纹伪装网关 (127.0.0.1:8899) ──► 目标服务器
                     [负责抓包审计、改包重放]        [基于 Go uTLS / mitm-ja3 模拟 Chrome 指纹发包]
  ```
  **配置路径**：`Settings -> Network -> Connections -> Upstream proxy servers` -> 添加规则 Destination host `*`，Proxy host `127.0.0.1`，Port `8899`（运行基于 `uTLS` / `curl-impersonate` 的透明上游转发器，如开源工具 `ja3proxy` / `mitmEngine`）。配置后即可在保留 Burp 全部改包能力的同时，以 100% 真浏览器指纹穿透 WAF！

---

## 3. Repeater 控制变量法：5 分钟摸清 API 签名校验边界

在耗费数小时去扣几万行混淆 JS 签名代码之前，**务必先在 Repeater (`Ctrl + R`) 中用“控制变量消去法”摸清服务端究竟验了什么**：

1. **剥离冗余 Cookie 与 Header**：二分法逐批删除请求中的十几个 Cookie 字段与自定义 Header（如 `X-Device-Id`, `X-Trace`, `Sec-Ch-Ua`），找出服务端真正强制校验的**最小必要集合**（很多看似吓人的长加密串其实只是前端埋点日志，服务端根本不验！）。
2. **测试防重放窗口与单次有效性（Nonce vs Timestamp）**：
   - 原封不动点击 `Send` 重放第二次：若第二次直接报 `sign expired / duplicate request`，说明服务端对 `nonce` 做了 Redis 单次消费去重；若 5 分钟内重放均返回 `200 OK`，说明仅校验了 `timestamp` 时间窗口。
3. **探测签名覆盖域（Query vs Body vs Headers）**：
   - 保持 `X-Sign` 不变，微调 URL 参数 `page=1` 为 `page=2`，或修改 JSON Body 中某个无关紧要的字段空格缩进（如 `{"a":1}` 改为 `{"a": 1}`）。
   - **黄金判断**：如果改了 JSON 缩进空格签名就失效，说明前端是对 **`JSON.stringify` 后的原始字节串**整体计算签名；如果改空格依然返回 `200 OK`、只有改键值才失效，说明服务端是解析 JSON 后**按 Key 字典序重新拼接**验签的！

---

## 4. Match & Replace 与 Bambdas 高级实战

### 利用 Match and Replace 无侵入注入 Hook 与解除 CSP
路径：`Proxy -> Proxy settings -> Match and replace rules`：

| 规则类型 | Match (正则) | Replace | 逆向实战效果 |
|---------|-------------|---------|------------|
| `Response header` | `^Content-Security-Policy.*$` | *(留空)* | **一键剥离 CSP 限制**，允许在控制台或注入脚本中自由发起本地 RPC `ws://127.0.0.1` 连接 |
| `Response header` | `^Content-Security-Policy-Report-Only.*$` | *(留空)* | 阻断违规行为上报给目标安全监控后台 |
| `Response body` | `<head>` | `<head><script>/* 你的早时机 Hook 如 debugger 屏蔽或 Cookie 断点 */</script>` | **比页面任何业务 `<script>` 更早执行**，精准捕获页面首屏初始化时的指纹采集与密钥生成 |

### 使用 Bambdas（Java 代码过滤器）精准筛选复杂流量
在 Burp 2023.10+ 的 `Proxy -> HTTP history` 过滤栏切换到 **Bambda mode**，可直接写数行 Java 逻辑过滤常规选项无法表达的加密报文（例如筛选出所有响应体大于 2KB 且包含加密字段 `"encData"` 的 JSON 接口）：

```java
return requestResponse.request().isInScope()
    && requestResponse.hasResponse()
    && requestResponse.response().statusCode() == 200
    && requestResponse.response().body().length() > 2048
    && requestResponse.response().bodyToString().contains("\"encData\"");
```

---

## 5. Montoya API 插件实战：打通本地 RPC 实现 Repeater 自动重签名

当你通过 JS RPC 或 Python Unidbg 服务在本地 `http://127.0.0.1:9999/sign` 暴露了签名算法后，每次在 Repeater 改完参数还要手动去终端算签名再粘贴回来极其痛苦。

利用新版 **Burp Montoya API**（或经典插件 **mitmproxy2burp / autoDecoder**），只需几十行代码即可让 Burp 在发出任何 Repeater / Intruder 请求前**自动更新时间戳并重算 `X-Sign`**：

```java
import burp.api.montoya.BurpExtension;
import burp.api.montoya.MontoyaApi;
import burp.api.montoya.core.ToolType;
import burp.api.montoya.http.handler.*;
import burp.api.montoya.http.message.requests.HttpRequest;

import java.net.URI;
import java.net.http.HttpClient;
import java.net.http.HttpResponse;

public class AutoResignExtension implements BurpExtension, HttpHandler {
    private final HttpClient rpcClient = HttpClient.newHttpClient();

    @Override
    public void initialize(MontoyaApi api) {
        api.extension().setName("RE Cookbook Auto-Resigner");
        api.http().registerHttpHandler(this);
    }

    @Override
    public RequestToBeSentAction handleHttpRequestToBeSent(HttpRequestToBeSent req) {
        // 仅对 Repeater 和 Intruder 工具发出的目标接口请求自动重算签名
        if (!req.toolSource().isFromTool(ToolType.REPEATER, ToolType.INTRUDER)
                || !req.path().startsWith("/api/v2/")) {
            return RequestToBeSentAction.continueWith(req);
        }
        try {
            String ts = String.valueOf(System.currentTimeMillis());
            String payload = req.bodyToString();
            // 调用本地逆向还原的 Python / Node.js / Unidbg 签名服务
            var rpcReq = java.net.http.HttpRequest.newBuilder()
                    .uri(URI.create("http://127.0.0.1:9999/sign?ts=" + ts))
                    .POST(java.net.http.HttpRequest.BodyPublishers.ofString(payload))
                    .build();
            String newSign = rpcClient.send(rpcReq, HttpResponse.BodyHandlers.ofString()).body().trim();

            HttpRequest updated = req
                    .withUpdatedHeader("X-Timestamp", ts)
                    .withUpdatedHeader("X-Sign", newSign);
            return RequestToBeSentAction.continueWith(updated);
        } catch (Exception e) {
            return RequestToBeSentAction.continueWith(req);
        }
    }

    @Override
    public ResponseReceivedAction handleHttpResponseReceived(HttpResponseReceived resp) {
        return ResponseReceivedAction.continueWith(resp);
    }
}
```

---

## 6. 逆向工程师必备 BApp 插件清单

在 `Extensions -> BApp Store` 中强烈推荐常驻以下四款利器：
1. **autoDecoder**：对接你本地编写的加解密 HTTP 接口，直接在 Repeater 请求/响应面板中新增一个“明文视图”标签页——你看的是解密后的 JSON 明文，点 Send 时插件自动帮你加密回密文发给服务端！
2. **Logger++**：全维度记录所有插件与模块实际发出的最终底层报文，支持高级正则检索与导出 CSV。
3. **Turbo Intruder**：基于自定义 Python 脚本的极速并发引擎（支持单连接 HTTP/2 多路复用爆破与条件竞态测试）。
4. **JSON Web Tokens (JWT Editor)**：一键可视化解码、篡改 Claims 与使用提取到的 HMAC/RSA 密钥重签 JWT。

---

## 7. 总结与关联章节

- **[浏览器开发者工具 (DevTools)](browser_devtools.md)** - 在前端定位签名生成调用栈，与 Burp Repeater 联动验证
- **[API 逆向工程](../03-Basic-Recipes/api_reverse_engineering.md)** - 系统掌握请求签名、Nonce 与加密载荷的还原套路
- **[Wireshark 指南](wireshark_guide.md)** - 当遇到非 HTTP 流量或需对比原始 TLS 握手时接力分析
