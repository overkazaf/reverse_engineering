---
title: "Wireshark 与 tshark 协议逆向指南"
date: 2024-09-24
lastmod: 2026-12-22
type: posts
tags: ["Web", "Wireshark", "TLS解密", "QUIC", "JA3", "抓包", "Frida"]
weight: 10
---

# Wireshark 与 tshark 协议逆向指南

## 概述

Wireshark 是网络协议逆向分析的终极“电子显微镜”。与 Burp Suite、Charles 等工作在应用层（L7）的中间人代理不同，Wireshark 直接在操作系统网卡/内核驱动层（L2–L4）旁路捕获原始数据包，**不修改 TLS 证书、不改变客户端 JA3/JA4 指纹、不触发应用层系统代理检测（`Proxy.NO_PROXY` / VPN 网卡嗅探）**。

在以下四大深水区场景中，Wireshark 是不可替代的主力武器：
1. **TLS / HTTP2 指纹精确取证**：对比你的爬虫与真实浏览器/App 的 `Client Hello` 字节级差异（GREASE、扩展顺序、H2 `SETTINGS` 帧）。
2. **无中间人无损解密 HTTPS / HTTP3 (QUIC)**：结合 `SSLKEYLOGFILE` 或 Frida/eBPF 导出的会话密钥直接旁路还原明文。
3. **非 HTTP 二进制私有长连接逆向**：分析 TCP 自定义封包头（魔数 + 长度 + Protobuf 载荷）、WebSocket 二进制帧或游戏 UDP 协议。
4. **中间人代理即断连的高敏目标**：目标开启了双向证书校验（mTLS）或服务端严格绑定代理指纹时，先旁路抓包看清全貌。

---

## 1. 逆向高频显示过滤器 (Display Filters) 速查

切勿在几万条背景噪音包里肉眼翻找！熟记以下精准过滤表达式：

| 分析目的 | Wireshark 显示过滤器语法 | 说明 |
|---------|-------------------------|------|
| **定位全部 TLS 握手包** | `tls.handshake.type == 1` | 精准筛选所有 `Client Hello`（查 `Server Hello` 用 `== 2`） |
| **按目标域名 (SNI) 过滤 HTTPS** | `tls.handshake.extensions_server_name contains "api.target.com"` | 即使 CDN 多域名共享 IP 也能一秒锁定目标连接 |
| **观察 HTTP/2 帧与指纹** | `http2 && !(http2.type == 0)` | 过滤掉海量 DATA 帧，专注观察 `SETTINGS(4)`、`WINDOW_UPDATE(8)`、`HEADERS(1)` |
| **观察 HTTP/3 (QUIC) 握手** | `quic && tls.handshake.type == 1` | 现代 Chrome 与大厂 App 默认优先走 UDP 443 QUIC 协议 |
| **追踪 WebSocket 帧** | `websocket` 或 `websocket.opcode == 2` | `opcode == 1` 为文本帧，`opcode == 2` 为二进制（常装载体为 Protobuf/Gzip） |
| **全包字节特征搜索** | `tcp.payload contains "X-Sign"` 或 `frame contains 08:96:01` | 支持 ASCII 字符串或十六进制字节序列暴力定位 |
| **排查 TCP 异常重置/风控踢出** | `tcp.flags.reset == 1 \|\| tls.alert_message` | 判断是被 WAF 握手阶段直接 `RST` 还是证书/协议告警断开 |

---

## 2. 旁路无损解密 TLS 1.2 / TLS 1.3 / QUIC 流量（核心技能！）

无需安装任何伪造 CA 证书！只要拿到客户端进程协商出的对称会话密钥日志（**NSS Key Log 格式**），Wireshark 就能实时把乱码的 TLS 密文还原为可检索的 HTTP/1.1、HTTP/2、HTTP/3 与 WebSocket 明文。

### 场景 A：桌面浏览器与爬虫脚本导出 `SSLKEYLOGFILE`

几乎所有基于 BoringSSL / NSS / OpenSSL 构建的现代客户端都支持或可配置密钥日志：

```bash
# 1. macOS / Linux 启动独立干净的 Chrome 实例并记录 TLS 会话密钥
export SSLKEYLOGFILE="$HOME/Desktop/tls_keys.log"
/Applications/Google\ Chrome.app/Contents/MacOS/Google\ Chrome \
  --user-data-dir=/tmp/chrome_re_profile \
  --auto-open-devtools-for-tabs

# Windows PowerShell 启动方式:
# $env:SSLKEYLOGFILE="C:\temp\tls_keys.log"
# & "C:\Program Files\Google\Chrome\Application\chrome.exe" --user-data-dir=C:\temp\re_profile
```

在 Python 3.8+（`ssl.SSLContext` / `httpx` / `urllib3` / `curl_cffi`）中同样原生支持读取 `SSLKEYLOGFILE` 环境变量——设置后抓自己爬虫发出的包即可与浏览器明文逐帧比对！

### 场景 B：Android 真机 App 导出 BoringSSL KeyLog（Frida 通用脚本）

Android 系统 `libssl.so`（Conscrypt）以及 Flutter / Cronet 内置的静态 BoringSSL 均实现了 `SSL_CTX_set_keylog_callback`。当 App 开启了强 SSL Pinning 甚至双向认证（mTLS）无法挂代理时，用 `tcpdump` 抓网卡包的同时运行以下 Frida 脚本即可无损拿到全部密钥：

```javascript
// dump_android_sslkeylog.js — 导出 Android BoringSSL 会话密钥供 Wireshark 解密
function hookKeylog(moduleName) {
    const mod = Process.findModuleByName(moduleName);
    if (!mod) return;

    const setKeylogCb = Module.findExportByName(moduleName, "SSL_CTX_set_keylog_callback");
    const sslNew = Module.findExportByName(moduleName, "SSL_new");
    if (!setKeylogCb || !sslNew) return;

    const setCbFunc = new NativeFunction(setKeylogCb, "void", ["pointer", "pointer"]);
    const keylogCallback = new NativeCallback(function (ssl, linePtr) {
        console.log("[KEYLOG] " + linePtr.readUtf8String());
    }, "void", ["pointer", "pointer"]);

    Interceptor.attach(sslNew, {
        onEnter(args) {
            const sslCtx = args[0];
            setCbFunc(sslCtx, keylogCallback);
        }
    });
    console.log(`[+] Hooked SSL_new -> SSL_CTX_set_keylog_callback in ${moduleName}`);
}

setImmediate(function () {
    hookKeylog("libssl.so");
    hookKeylog("libcronet.so");
});
```

> **无注入进阶方案**：若目标 App 具备极强反 Frida 检测，可直接结合 **[eBPF `ecapture`](../../../android/02-Tools/Dynamic/ebpf_guide.md)**：`ecapture tls --pcap -i wlan0 -w app.pcapng`，直接由内核态生成**内嵌解密密钥块（DSB）**的 `pcapng` 文件，双击用 Wireshark 打开即自动全明文展示！

### 在 Wireshark 中挂载密钥文件
打开 `Edit (或 Wireshark) -> Preferences -> Protocols -> TLS`：
- 将 **`(Pre)-Master-Secret log filename`** 指向 `tls_keys.log`。
- 立即生效！原本灰黑色的 `Application Data` 会瞬间展开为绿色的 `HTTP2` / `WebSocket` 明文帧，底部面板会出现 **`Decrypted TLS`** 标签页。

---

## 3. 使用 Wireshark 取证 TLS (JA3/JA4) 与 HTTP/2 指纹

Wireshark 4.2+ 已**原生内置 JA3 与 JA4 计算器**，无需额外装插件：
1. 过滤 `tls.handshake.type == 1` 选中任意一条 `Client Hello`。
2. 展开 Packet Details 面板：`Transport Layer Security -> TLSv1.2 Record Layer -> Handshake Protocol: Client Hello`。
3. 滑到最底部即可直接看到计算好的字段（右键可 `Apply as Column` 添加为列表列）：
   - `[JA3 Fullstring]` & `[JA3: e7d705a3...]`
   - `[JA4: t13d1516h2_8daaf6152771_...]`

### 对比爬虫与浏览器的 HTTP/2 Akamai 指纹
解密 TLS 后输入过滤器 `http2.type == 4 || http2.type == 8 || http2.headers`：
1. 检查连接建立后的**第一个 `Magic` + `SETTINGS` 帧**：记录各项参数顺序及数值（如 `HEADER_TABLE_SIZE(1)`、`ENABLE_PUSH(2)`、`MAX_CONCURRENT_STREAMS(3)`、`INITIAL_WINDOW_SIZE(4)`、`MAX_HEADER_LIST_SIZE(6)`）。
2. 检查紧随其后的 **`WINDOW_UPDATE` 增量值**（如 Chrome 典型值 `15663105`）。
3. 展开首条 `HEADERS` 帧，检查伪首部顺序（Chrome 为 `:method, :authority, :scheme, :path`，而 Firefox / Safari / OkHttp 顺序各不相同！）。

---

## 4. `tshark` 命令行自动化批量流提取

面对几百 MB 的抓包文件，使用 Wireshark 自带的命令行引擎 **`tshark`** 结合 Python / `jq` 处理效率远超图形界面：

```bash
# 1. 批量提取 PCAP 中所有连接的 SNI 域名、JA3 与 JA4 指纹并去重统计
tshark -r capture.pcapng \
  -Y "tls.handshake.type == 1" \
  -T fields \
  -e ip.dst \
  -e tls.handshake.extensions_server_name \
  -e tls.handshake.ja3 \
  -e tls.handshake.ja4 \
  | sort | uniq -c | sort -nr

# 2. 挂载密钥日志在命令行直接导出解密后的 HTTP/2 请求路径与 JSON 响应体
tshark -r capture.pcapng \
  -o "tls.keylog_file:$HOME/Desktop/tls_keys.log" \
  -Y "http2.headers.path contains \"/api/\" || http2.data.data" \
  -T json > decrypted_api_dump.json

# 3. 导出某条私有 TCP 长连接 (如 stream 7) 的纯原始十六进制载荷供 Python struct/protoc 解析
tshark -r capture.pcapng -q -z "follow,tcp,raw,7" | tail -n +7 | head -n -1 > stream7_raw.hex
```

---

## 5. 私有二进制协议逆向三板斧

当通过 `Follow -> TCP Stream`（切换底部显示格式为 **Hex Dump** 或 **C Arrays**）拿到未知二进制报文时：
1. **找帧边界与长度字段**：连续观察 3~5 个客户端发包前 16 字节——固定不变的前 2~4 字节通常是 **Magic Number**；随包体大小同步增减的 2/4 字节整数（注意核对 Big-Endian 网络序 vs Little-Endian）即为 **Payload Length**。
2. **测信息熵判断压缩/加密**：若载荷中存在大量 `0x00`、可读 ASCII 字段或以 `0x1f 0x8b`（Gzip）、`0x78 0x9c`（Zlib）、`0x28 0xb5 0x2f 0xfd`（Zstd）开头，直接解压即可；若见到大量 `0x08 ... 0x12 ... 0x1a ...` 键值特征，立即丢入 `protoc --decode_raw` 免 Schema 解码 Protobuf！
3. **高熵全随机分布**：若字节分布均匀接近 8 bits/byte，说明已做对称加密（AES/ChaCha20）——回到客户端 Hook `send`/`write` 或 WebSocket `.send()` 在入网加密前一刻截取明文。

---

## 6. 总结与关联章节

- **[TLS 指纹识别与模拟](../04-Advanced-Recipes/tls_fingerprinting.md)** 与 **[HTTP/2 与 HTTP/3 逆向挑战](../04-Advanced-Recipes/http2_http3.md)** - 将 Wireshark 提取出的协议栈特征转化为防拦截代码
- **[WebSocket 逆向](../03-Basic-Recipes/websocket_reversing.md)** - 深入分析双向长连接与二进制帧结构
- **[Burp Suite 指南](burp_suite_guide.md)** - 当完成底层取证后使用应用层代理进行交互式重放改包
