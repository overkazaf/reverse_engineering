---
title: "Fiddler Classic 指南"
date: 2024-06-18
lastmod: 2026-12-24
type: posts
tags: ["Web", "Fiddler", "FiddlerScript", "签名验证", "代理池", "Hook", "抓包"]
weight: 10
---

# Fiddler Classic 指南

## 概述

Fiddler Classic 是 Windows 平台上历史最悠久、可编程上限极高的 HTTP/HTTPS 调试代理工具。虽然界面保持着经典的 WinForms 风格，但在 Windows PC 客户端逆向（如 PC 微信内置浏览器/小程序、Electron 桌面端、CefSharp 应用）以及大规模自动化被动采集中，它的核心杀手锏——**FiddlerScript (`CustomRules.js`)**——允许你直接调用完整的 **.NET Framework 类库（文件 I/O、正则引擎、加密库、本地 HTTP RPC 通信）**，在毫秒级流式拦截中操纵每一个字节。

---

## 1. 基础配置与证书排雷

### 1.1 HTTPS 解密配置 (`Tools -> Options -> HTTPS`)

1. 勾选 **`Decrypt HTTPS traffic`**。
2. 点击右侧 **`Actions -> Trust Root Certificate`**，在弹出的两次 Windows 系统安全警告中均点击“是”。
3. 在下方协议列表中确认包含 `<client>;ssl3;tls1.0;tls1.1;tls1.2`（注：Fiddler Classic 现代版本已支持 TLS 1.2/1.3 协商；若重启后证书异常，可点 `Actions -> Reset All Certificates` 一键重建）。
4. **开启按进程过滤**：利用顶部工具栏的 **`Any Process` 靶心图标**，按住拖拽到目标 PC 客户端窗口（如 `WeChatAppEx.exe`）上松开，即可瞬间屏蔽整台电脑所有无关后台噪音，只抓目标进程流量！

### 1.2 网络监听与 WinHTTP / UWP 代理同步 (`Tools -> Options -> Connections`)

- **Fiddler listens on port**: `8888`（默认）。
- 勾选 **`Act as system proxy on startup`**（自动接管 WinINET 系统代理）。
- 勾选 **`Allow remote computers to connect`**（需要抓取手机或局域网虚拟机流量时必开，开启后需重启 Fiddler）。
- **Windows 客户端常见漏包补丁**：
  - **UWP / 应用商店应用无法联网**：点击顶部工具栏 **`WinConfig`**（即 Loopback Exemption 工具）-> `Exempt All` -> `Save Changes`，解除 Windows 应用容器回环代理隔离。
  - **Node.js / Go / WinHTTP 服务不走 WinINET 代理**：在管理员终端同步 WinHTTP 代理或显式注入环境变量：
    ```powershell
    # 将当前 Fiddler 的 WinINET 代理同步给底层 WinHTTP 服务
    netsh winhttp import proxy source=ie
    # 抓包结束后恢复直连：
    netsh winhttp reset proxy
    ```

---

## 2. 核心工作台功能

### Composer (请求构造与重放器)

- **功能**：手动构造或篡改任意 HTTP/HTTPS 请求并观察原始响应。
- **高效用法**：直接将左侧会话列表（Session List）中的加密请求**鼠标左键拖拽到右侧 `Composer` 标签页**，即可完整克隆 URL、Headers 与 POST Body。修改某个参数后点击 `Execute`，立刻验证服务端签名是否与该字段绑定。

### AutoResponder (本地自动响应器)

对标 **[Charles Proxy](charles_guide.md)** 的 Map Local，用于将线上静态资源或 API 响应无缝重定向到本地磁盘文件：

1. 切换到右侧 `AutoResponder` 标签页，勾选 **`Enable rules`** 和 **`Unmatched requests passthrough`**（极其重要：不勾选第二项会导致未命中规则的所有其他网页请求全部报 404 断网！）。
2. 点击 `Add Rule` 编写精准匹配或正则规则（忽略动态版本号参数）：

```text
# 规则示例 1：忽略 ?v=xxx 查询串，精准接管线上混淆脚本
EXACT:https://static.target.com/js/sign.bundle.js
# 或使用大小写不敏感正则匹配带 Hash 的文件名：
REGEX:(?insx)^https://static\.target\.com/js/sign\.[0-9a-f]+\.js(\?.*)?$

# Action（本地替换文件路径）：
C:\re_labs\overrides\sign.hooked.js
```

> **跨域避坑**：若网页通过 `<script crossorigin="anonymous">` 加载该文件，右键该 AutoResponder 规则 -> `Edit Response Headers`，手动补上 `Access-Control-Allow-Origin: *`。

### QuickExec 底部黑框命令行（老手提速秘籍）

Fiddler 左下角会话列表正下方有一条黑色输入框（快捷键 `Alt+Q` 聚焦），无需点菜单即可秒级下断：

```text
bpu /api/v1/order     # 请求发出前自动断下所有 URL 包含 /api/v1/order 的请求（空输 bpu 回车即清除）
bpafter sign.js       # 响应返回客户端前自动断下包含 sign.js 的响应（空输 bpafter 回车即清除）
?login_token          # 在当前所有抓包会话的 URL 中高亮搜索包含 login_token 的条目
=POST                 # 瞬间筛选高亮所有 POST 请求
cls                   # 清空当前会话列表
```

---

## 3. FiddlerScript 架构解析（终极杀器）

按下快捷键 **`Ctrl+R`**（或点击右侧 **`FiddlerScript`** 标签页 / `Rules -> Customize Rules...`），即可打开核心规则脚本 `CustomRules.js`。它运行在 **JScript.NET** 引擎之上，拥有完整的强类型 `.NET` API 调用能力。

### 核心生命周期钩子

| 生命周期函数 | 触发时机 | 典型逆向操作 |
| :--- | :--- | :--- |
| `OnBeforeRequest(oSession)` | 客户端请求刚进入 Fiddler，**尚未发往目标服务器** | UI 染色高亮、剥离 `If-None-Match` 防 304 缓存、动态追加/改写 Header、通过 `x-overrideHost` 转发请求 |
| `OnPeekAtResponseHeaders(oSession)` | 刚收到服务端响应头，尚未下载大型响应体 | 发现是大体积视频/图片流时直接 `oSession.oResponse.headers` 判定跳过处理，节省内存 |
| `OnBeforeResponse(oSession)` | 服务端响应已完整接收，**尚未返回给客户端浏览器/App** | `utilDecodeResponse()` 解压 Gzip/Brotli、正则批量抹除 JS 里的 `debugger`、剥离 CSP、自动落盘 JSON 数据集 |

### 基础语法速览

```csharp
// 请求前：篡改表单或 JSON 参数
static function OnBeforeRequest(oSession: Session) {
    if (oSession.uriContains("/api/v1/sign")) {
        var sBody: String = oSession.GetRequestBodyAsString();
        sBody = sBody.Replace("vip=false", "vip=true");
        oSession.utilSetRequestBody(sBody); // 自动重算并修正 Content-Length！
        FiddlerObject.log("[Tampered Request] " + oSession.fullUrl);
    }
}

// 响应前：解压并改写权限字段
static function OnBeforeResponse(oSession: Session) {
    if (oSession.HostnameIs("api.target.com")) {
        oSession.utilDecodeResponse(); // 必须先解压 gzip/br/chunked，否则读出乱码！
        var sBody: String = oSession.GetResponseBodyAsString();
        if (sBody.Contains("\"is_admin\":false")) {
            sBody = sBody.Replace("\"is_admin\":false", "\"is_admin\":true");
            oSession.utilSetResponseBody(sBody);
            oSession.oResponse.headers.Remove("Content-Security-Policy");
        }
    }
}
```

---

## 4. 移动端与模拟器抓包速查

1. **PC 端开启远程连接**：勾选 `Options -> Connections -> Allow remote computers to connect` 并重启 Fiddler；确保 Windows 防火墙放行 `Fiddler.exe` 的局域网入站 `8888` 端口。
2. **手机设置代理**：将 Wi-Fi 代理指向 `<PC局域网IP>:8888`。
3. **安装移动端根证书**：手机浏览器访问 `http://<PC局域网IP>:8888`，点击页面底部的 `FiddlerRoot certificate` 下载安装（Android 7.0+ 系统证书注入方案同 **[Charles 指南](charles_guide.md)**）。
4. **优势联动**：手机流量经过 PC Fiddler 时，下方编写的所有 `FiddlerScript` 去反调试与自动落盘逻辑**对手机 App WebView 和小程序同样 100% 实时生效**！

---

## 实战演练场：编写 FiddlerScript (`CustomRules.js`) 实现全自动去反调试、响应解密落盘与 RPC 转发

在实际逆向工程中，最耗时的往往不是分析单个包，而是：
1. 每次刷新页面或打开小程序都要面对十几个混淆 JS 文件里的 `debugger` 轰炸；
2. 想要边刷 App 边把所有经过前端渲染前的原始 JSON 接口数据自动存盘组装成离线数据集（完全不触发任何额外爬虫风控请求！）；
3. 抓到了 AES/RSA 密文响应，想自动转发给本地 Python 解密服务实时联动。

下面给出一段**完整、可直接复制粘贴进 `CustomRules.js`** 的工业级实战规则模板。

### 第一步：引入 .NET 命名空间

按下 `Ctrl+R` 打开 `CustomRules.js`，在文件最顶部的 `import Fiddler;` 下方确认或补充以下 `.NET` 命名空间声明：

```javascript
import System;
import System.IO;
import System.Net;
import System.Text;
import System.Text.RegularExpressions;
import Fiddler;
```

### 第二步：在 `Handlers` 类中植入全自动流水线代码

在 `class Handlers` 内找到 `OnBeforeRequest` 与 `OnBeforeResponse`，将以下完整代码段合入（支持通过 Fiddler `Rules` 菜单动态开关！）：

```javascript
    // 在 Fiddler 顶部 Rules 菜单新增一键开关，随时启停自动化流水线！
    public static RulesOption("启用逆向实战流水线 (去反调试 + 自动落盘 + RPC)", "逆向工程工具箱")
    var m_EnableREPipeline: boolean = true;

    // 配置目标域名、本地落盘目录与本地 Python RPC 服务地址
    private static var TARGET_API_HOST: String = "api.target.com";
    private static var DUMP_DIR: String = "C:\\fiddler_dumps\\";
    private static var LOCAL_RPC_URL: String = "http://127.0.0.1:8000/rpc/inspect";

    // ==================== 1. 请求发出前拦截 (OnBeforeRequest) ====================
    static function OnBeforeRequest(oSession: Session) {
        if (!m_EnableREPipeline) return;

        // [功能 A] 自动识别带签名头的敏感 API 请求，在会话列表中用【粗体亮绿色】醒目高亮
        if (oSession.oRequest.headers.Exists("X-Sign") ||
            oSession.oRequest.headers.Exists("X-Token") ||
            oSession.uriContains("/api/v1/")) {
            oSession["ui-color"] = "green";
            oSession["ui-bold"] = "true";

            // 注入自定义追踪请求头（或在此改写 Header 参数）
            oSession.oRequest["X-RE-Trace-ID"] = Guid.NewGuid().ToString("N");
        }

        // [功能 B] 强制剥离 .js 脚本请求的协商缓存头，严防服务器返回 304 Not Modified 绕过下方的反调试清洗！
        if (oSession.url.EndsWith(".js") || oSession.uriContains(".js?")) {
            oSession.oRequest.headers.Remove("If-None-Match");
            oSession.oRequest.headers.Remove("If-Modified-Since");
        }

        // [功能 C] 可选：将特定测试接口透明代理转发到本地 Mock/RPC 网关（类似 Map Remote）
        if (oSession.HostnameIs("mock-sign.target.com")) {
            oSession["x-overrideHost"] = "127.0.0.1:8000";
            oSession["ui-color"] = "purple";
        }
    }

    // ==================== 2. 响应返回前拦截 (OnBeforeResponse) ====================
    static function OnBeforeResponse(oSession: Session) {
        if (!m_EnableREPipeline) return;

        // 跳过 CONNECT 隧道握手包与无响应体的空包
        if (oSession.HTTPMethodIs("CONNECT") || oSession.responseBodyBytes == null) {
            return;
        }

        var mime: String = oSession.oResponse.MIMEType.ToLower();
        var isJs: boolean = mime.Contains("javascript") || oSession.url.EndsWith(".js") || oSession.uriContains(".js?");
        var isHtml: boolean = mime.Contains("text/html");
        var isTargetJson: boolean = oSession.HostnameIs(TARGET_API_HOST) && mime.Contains("json");

        // 仅对需要处理的文本类响应执行解压，避免浪费 CPU 解压大体积图片/视频流
        if (!isJs && !isHtml && !isTargetJson) {
            return;
        }

        // 【核心铁律】读取或修改响应体前，必须先解开 Gzip / Deflate / Brotli 与 Chunked 编码！
        oSession.utilDecodeResponse();

        // [功能 D] 全自动流式剥离所有 .js / .html 中的无限 debugger 陷阱与 CSP 限制
        if (isJs || isHtml) {
            oSession.oResponse.headers.Remove("Content-Security-Policy");
            oSession.oResponse.headers.Remove("Content-Security-Policy-Report-Only");
            // 禁止浏览器本地强缓存清洗后的脚本，方便随时调整规则立即生效
            oSession.oResponse["Cache-Control"] = "no-store, no-cache, must-revalidate";

            var jsCode: String = oSession.GetResponseBodyAsString();
            var cleaned: String = jsCode;

            // 1) 替换动态构造型反调试：Function("debugger") -> Function("")
            cleaned = Regex.Replace(
                cleaned,
                "Function\\s*\\(\\s*[\"']debugger[\"']\\s*\\)",
                "Function(\"\")"
            );
            // 2) 替换拼接型构造反调试：.constructor("debugger") -> .constructor("")
            cleaned = Regex.Replace(
                cleaned,
                "\\.constructor\\s*\\(\\s*[\"']debugger[\"']\\s*\\)",
                ".constructor(\"\")"
            );
            // 3) 替换独立的裸 debugger 语句（使用单词边界 \\b，绝不误伤变量名如 isDebuggerActive）
            cleaned = Regex.Replace(cleaned, "\\bdebugger\\b\\s*;?", "/* stripped_by_fiddler */;");

            if (cleaned.Length != jsCode.Length) {
                oSession.utilSetResponseBody(cleaned);
                oSession["ui-comments"] = "[JS Cleaned: debugger stripped]";
                FiddlerObject.log("[+] 已净化反调试脚本: " + oSession.fullUrl);
            }
        }

        // [功能 E] 被动流量采集：将 api.target.com 的全部 JSON 响应连同请求上下文自动落盘到 C:\fiddler_dumps\
        if (isTargetJson && oSession.responseCode == 200) {
            try {
                if (!Directory.Exists(DUMP_DIR)) {
                    Directory.CreateDirectory(DUMP_DIR);
                }

                var respJson: String = oSession.GetResponseBodyAsString();
                var reqBody: String = oSession.GetRequestBodyAsString();

                // 提取干净的接口路径用于生成可读文件名，例如 api_v1_feed_20261224_093015_412.json
                var safePath: String = Regex.Replace(oSession.PathAndQuery.Split('?')[0], "[^a-zA-Z0-9]+", "_").Trim('_');
                if (safePath.Length > 40) safePath = safePath.Substring(0, 40);
                var ts: String = DateTime.Now.ToString("yyyyMMdd_HHmmss_fff");
                var filePath: String = Path.Combine(DUMP_DIR, safePath + "_" + ts + "_" + oSession.id + ".json");

                // 组装包含请求 URL、请求体与原始响应体的结构化样本信封
                var envelope: String = "{\n" +
                    "  \"session_id\": " + oSession.id + ",\n" +
                    "  \"captured_at\": \"" + DateTime.UtcNow.ToString("o") + "\",\n" +
                    "  \"method\": \"" + oSession.RequestMethod + "\",\n" +
                    "  \"url\": \"" + oSession.fullUrl.Replace("\"", "\\\"") + "\",\n" +
                    "  \"x_sign\": \"" + oSession.oRequest["X-Sign"] + "\",\n" +
                    "  \"request_body_raw\": " + (reqBody.StartsWith("{") ? reqBody : "\"" + reqBody.Replace("\\", "\\\\").Replace("\"", "\\\"") + "\"") + ",\n" +
                    "  \"response_body\": " + respJson + "\n" +
                    "}\n";

                File.WriteAllText(filePath, envelope, Encoding.UTF8);
                oSession["ui-backcolor"] = "#E8F5E9";
                oSession["ui-comments"] = "Dumped -> " + Path.GetFileName(filePath);

                // [功能 F] 可选 RPC 联动：异步/轻量转发加密字段到本地 Python 解密服务 (127.0.0.1:8000)
                // 若本地启用了解密 RPC，可将密文 POST 过去并将返回的明文直接写回 Fiddler 面板供直观审计！
                if (respJson.Contains("\"enc_data\"")) {
                    ForwardToLocalRpc(oSession, respJson);
                }
            } catch (err: Exception) {
                FiddlerObject.log("[!] 自动落盘失败 (" + oSession.fullUrl + "): " + err.Message);
            }
        }
    }

    // 辅助函数：将捕获的密文包实时推送到本地 Python FastAPI / Flask 解密 RPC 服务
    static function ForwardToLocalRpc(oSession: Session, payload: String) {
        try {
            var wc: WebClient = new WebClient();
            wc.Encoding = Encoding.UTF8;
            wc.Headers.Add("Content-Type", "application/json; charset=utf-8");
            wc.Headers.Add("X-Original-URL", oSession.fullUrl);
            var decryptedJson: String = wc.UploadString(LOCAL_RPC_URL, "POST", payload);

            // 注意：如果客户端本身需要接收原始密文才能正常渲染，千万不要覆盖 utilSetResponseBody！
            // 而是把解密后的明文挂载到自定义响应头或独立落盘，既不影响 App 正常运行，又能在 Fiddler 里直接看明文！
            File.WriteAllText(
                Path.Combine(DUMP_DIR, "decrypted_" + oSession.id + ".json"),
                decryptedJson,
                Encoding.UTF8
            );
            oSession["ui-comments"] = "[RPC Decrypted] 已同步解密落盘";
        } catch (rpcErr: Exception) {
            // 本地 RPC 未启动时静默忽略，绝不阻塞正常抓包浏览
            FiddlerObject.log("[RPC Skip] 本地服务未响应: " + rpcErr.Message);
        }
    }
```

### 第三步：保存编译与实战验证清单

1. **保存生效**：在 FiddlerScript 编辑器中按 `Ctrl+S` 保存。若听到清脆的提示音且底部状态栏没有红色语法报错，即代表 JScript.NET 动态编译加载成功；同时顶部 `Rules -> 逆向工程工具箱` 下会自动出现 **`启用逆向实战流水线`** 勾选菜单！
2. **验证去反调试**：用浏览器挂上 Fiddler 代理访问任意带有 `Function("debugger")()` 或裸 `debugger;` 的页面（如我们在 **[浏览器 DevTools 指南](browser_devtools.md)** 中编写的靶场），打开 F12 会发现所有 `debugger` 已被实时替换为 `/* stripped_by_fiddler */;`，且会话列表 `Comments` 列清晰标注 `[JS Cleaned: debugger stripped]`。
3. **验证被动数据集落盘**：将 `TARGET_API_HOST` 改为你正在分析的目标域名并在客户端正常滑动浏览，打开 `C:\fiddler_dumps\` 目录，即可看到按时间戳整齐归档的 UTF-8 JSON 数据集，直接用 Python `glob.glob(r"C:\fiddler_dumps\*.json")` 即可批量分析签名规律或直接完成业务数据采集！

---

## 总结

在 Windows 逆向工作流中，Fiddler Classic 远不止一个看包工具，而是一台**挂载在网络协议栈上的可编程流式中间件**：

- **拖拽靶心 + `WinConfig` + `Composer`**：最快锁定 Windows 客户端与小程序独立进程流量并完成控制变量重放。
- **`OnBeforeRequest` + `OnBeforeResponse`**：一行代码强制禁缓存、全站实时清洗 JS 反调试陷阱。
- **被动落盘 + 本地 RPC 联动**：在零风控风险的真实用户交互中完成海量数据归档与实时密文旁路解密。
