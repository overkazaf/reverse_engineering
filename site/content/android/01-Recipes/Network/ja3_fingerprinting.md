---
title: "JA3 TLS 指纹识别与伪造实战详解"
date: 2025-04-27
lastmod: 2026-12-22
type: posts
tags: ["TLS指纹", "JA3", "网络分析", "反爬虫", "curl_cffi", "uTLS", "Android"]
weight: 10
---

# JA3 TLS 指纹识别与伪造实战详解

> **📚 前置与关联章节**
>
> - **[网络抓包技术](./network_sniffing.md)** 与 **[Wireshark 指南](../../../web/02-Tooling/wireshark_guide.md)** - 捕获原始 TLS `Client Hello` 报文
> - **[TLS 指纹识别总览](./tls_fingerprinting_guide.md)** 与 **[JA4+ 指纹技术详解](./ja4_fingerprinting.md)** - 了解下一代模块化指纹演进

当你在 Android 或 Web 逆向中明明已经 100% 还原了所有 HTTP Headers、`Cookie` 乃至 `X-Sign` 加密签名，用 Python `requests` 或 `httpx` 发包却依然秒收 **`403 Forbidden` / Cloudflare 拦截 / 空数据降级** 时，罪魁祸首往往在 HTTP 层之下——**TLS 握手阶段的 JA3 客户端指纹泄露了你的编程语言身份**！

---

## 1. JA3 指纹的底层构造原理

在加密传输建立的第一步，客户端必须以**明文**发送一条 `TLS Client Hello` 报文，向服务端声明自己支持的密码学能力。不同的网络栈（如 Android 原生 `OkHttp + Conscrypt/BoringSSL`、Chrome `BoringSSL`、Python `OpenSSL`、Go `crypto/tls`、Java `JSSE`）在组装该报文时具有截然不同的默认参数与排列顺序。

Salesforce 开源的 **JA3 算法**从 `Client Hello` 中精确提取以下 **5 个十进制字段序列**：

```text
SSLVersion , Ciphers , Extensions , EllipticCurves , EllipticCurvePointFormats
```

| 序号 | 字段名 | TLS 报文位置 | 示例值（十进制） | 说明 |
|-----|-------|-------------|-----------------|------|
| 1 | `SSLVersion` | `ClientHello.client_version` | `771` (`0x0303` = TLS 1.2) | 注意：即便协商 TLS 1.3，为兼容中间件此处通常仍填 `771`，真实 1.3 在扩展 `43` (`supported_versions`) 中声明 |
| 2 | `Ciphers` | `CipherSuites` 列表 | `4865-4866-4867-49195-...` | 客户端支持的加密套件按原始声明顺序以 `-` 拼接 |
| 3 | `Extensions` | `Extensions` 类型 ID 列表 | `0-23-65281-10-11-35-16-5-13-18-51-45-43-27` | 扩展 Type ID 按出现顺序拼接（**对顺序极度敏感！**） |
| 4 | `EllipticCurves` | Extension `10` (`supported_groups`) | `29-23-24` (`X25519`, `secp256r1`, `secp384r1`) | 椭圆曲线/密钥交换组 ID 列表 |
| 5 | `EllipticCurvePointFormats` | Extension `11` (`ec_point_formats`) | `0` (`uncompressed`) | 椭圆曲线点压缩格式 |

### 关键细节：GREASE 值过滤规则 (RFC 8701)

现代浏览器与 Android BoringSSL（如 Cronet / WebView / 新版 Conscrypt）会在加密套件、扩展和椭圆曲线中随机插入形如 `0x0a0a`, `0x1a1a`, `0x2a2a`, ..., `0xfafa`（即十进制 `2570`, `6682`, ..., `64250`，满足 `(val & 0x0f0f) == 0x0a0a` 且高低字节相等）的 **GREASE（Generate Random Extensions And Sustain Extensibility）** 保留值。

- **标准规则**：计算 JA3 字符串时，**必须剔除所有 GREASE 值**，否则同一客户端每次握手的 MD5 都会改变！
- **反爬额外校验**：虽然计算 JA3 时剔除了 GREASE，但许多高级 WAF（如 Cloudflare / Akamai）会单独检查**原始报文是否包含 GREASE**——因为标准 Python `urllib3`/`requests` 默认完全不发 GREASE，一抓一个准！

---

## 2. 使用 Python 从 PCAP 抓包精确提取目标 App 的 JA3

在复现某个 Android App 接口前，先用 Wireshark / tcpdump 抓下真机 App 发出的真实握手包 `app_traffic.pcap`，运行以下脚本即可提取其精确的 JA3 原始串与 MD5 哈希（无需外部重型依赖，基于 `dpkt`）：

```python
#!/usr/bin/env python3
"""从 PCAP 文件中解析所有 TLS ClientHello 并计算标准 JA3 指纹（自动过滤 GREASE）"""
import hashlib
import socket
import struct
import dpkt

GREASE_TABLE = {
    0x0A0A, 0x1A1A, 0x2A2A, 0x3A3A, 0x4A4A, 0x5A5A, 0x6A6A, 0x7A7A,
    0x8A8A, 0x9A9A, 0xAAAA, 0xBABA, 0xCACA, 0xDADA, 0xEAEA, 0xFAFA,
}

def parse_u16_list(buf: bytes) -> list[int]:
    return [
        val for (val,) in struct.iter_unpack("!H", buf)
        if val not in GREASE_TABLE
    ]

def extract_ja3_from_client_hello(handshake_body: bytes) -> tuple[str, str]:
    # ClientHello: Version(2) + Random(32) + SessionID_Len(1) + SessionID + Ciphers_Len(2)...
    tls_ver = struct.unpack("!H", handshake_body[:2])[0]
    offset = 34
    sid_len = handshake_body[offset]
    offset += 1 + sid_len

    ciphers_len = struct.unpack("!H", handshake_body[offset:offset + 2])[0]
    offset += 2
    ciphers = parse_u16_list(handshake_body[offset:offset + ciphers_len])
    offset += ciphers_len

    comp_len = handshake_body[offset]
    offset += 1 + comp_len

    exts, curves, point_fmts = [], [], []
    if offset + 2 <= len(handshake_body):
        exts_total_len = struct.unpack("!H", handshake_body[offset:offset + 2])[0]
        offset += 2
        end = offset + exts_total_len
        while offset + 4 <= end:
            ext_type, ext_len = struct.unpack("!HH", handshake_body[offset:offset + 4])
            ext_data = handshake_body[offset + 4:offset + 4 + ext_len]
            offset += 4 + ext_len
            if ext_type in GREASE_TABLE:
                continue
            exts.append(ext_type)
            if ext_type == 10 and len(ext_data) >= 2:  # supported_groups
                list_len = struct.unpack("!H", ext_data[:2])[0]
                curves = parse_u16_list(ext_data[2:2 + list_len])
            elif ext_type == 11 and len(ext_data) >= 1:  # ec_point_formats
                fmt_len = ext_data[0]
                point_fmts = [b for b in ext_data[1:1 + fmt_len] if b not in GREASE_TABLE]

    ja3_str = ",".join([
        str(tls_ver),
        "-".join(map(str, ciphers)),
        "-".join(map(str, exts)),
        "-".join(map(str, curves)),
        "-".join(map(str, point_fmts)),
    ])
    ja3_hash = hashlib.md5(ja3_str.encode("ascii")).hexdigest()
    return ja3_str, ja3_hash

def scan_pcap(pcap_path: str):
    with open(pcap_path, "rb") as f:
        for _, pkt in dpkt.pcap.Reader(f):
            eth = dpkt.ethernet.Ethernet(pkt)
            if not isinstance(eth.data, dpkt.ip.IP) or not isinstance(eth.data.data, dpkt.tcp.TCP):
                continue
            ip, tcp = eth.data, eth.data.data
            payload = tcp.data
            # TLS Handshake Record (0x16), Handshake Type ClientHello (0x01)
            if len(payload) > 9 and payload[0] == 0x16 and payload[5] == 0x01:
                hs_len = int.from_bytes(payload[6:9], "big")
                body = payload[9:9 + hs_len]
                if len(body) == hs_len:
                    ja3_s, ja3_h = extract_ja3_from_client_hello(body)
                    dst = socket.inet_ntoa(ip.dst)
                    print(f"[{dst}:{tcp.dport}] JA3={ja3_h}\n  Raw: {ja3_s}\n")
```

---

## 3. Android 常见网络库 TLS 指纹特征差异

在 Android 生态中，同一个系统上不同 App 甚至同一 App 的不同接口可能呈现完全不同的 JA3 指纹：

| Android 发包技术栈 | 底层 TLS 引擎 | 典型特征（WAF 识别点） |
|-------------------|--------------|----------------------|
| **OkHttp / HttpURLConnection** | 系统 **Conscrypt** (BoringSSL 分支) | 随 Android 系统版本与 Google Play System Update 变化；加密套件精简，默认不开启部分浏览器专有扩展（如 `compress_certificate(27)` / `application_settings(17513)`） |
| **Cronet / WebView / 大厂自研网关** | 静态编译 **Chromium BoringSSL** | 包含完整 **GREASE**、Brotli 证书压缩 (`27`)、ALPS (`17513`)，且在 Chromium 110+ 中默认启用 **TLS 扩展顺序随机化**！ |
| **Flutter (`dart:io` HttpClient)** | 内置静态 **BoringSSL** (`libflutter.so`) | 具有极高辨识度的固定套件与扩展列表，与原生系统 Conscrypt 不同 |
| **自研 C/C++ Socket / 游戏引擎** | 静态链接 **OpenSSL / mbedTLS / wolfSSL** | 常携带大量老旧 CBC 套件或缺少 `signed_certificate_timestamp(18)`，极易做精准白名单绑定 |
| **Python `requests` / `aiohttp`（爬虫裸发）** | 宿主机系统 **OpenSSL 3.x** | Cipher 列表冗长（常达 30+ 个）、无 GREASE、扩展顺序固定，在风控后台一眼标红拦截！ |

---

## 4. 实战伪造与绕过方案

### 方案一：Python `curl_cffi` 模拟浏览器或自定义 JA3 字符串（最快落地）

`curl_cffi` 基于 `curl-impersonate`（直接链接修改版 BoringSSL），不仅支持一键模拟主流浏览器，还支持在最新版本中**直接传入刚才从真机 PCAP 提取出的 `ja3` 原始字符串与 `akamai` HTTP/2 指纹**：

```python
from curl_cffi import requests

# 方式 A：直接伪装标准移动端/桌面端浏览器 BoringSSL 栈
resp = requests.get(
    "https://tls.peet.ws/api/all",
    impersonate="chrome124",
    timeout=10,
)
print("Impersonated JA3:", resp.json()["tls"]["ja3_hash"])

# 方式 B：精确复刻从目标 Android App OkHttp 抓包提取出的 JA3 与 HTTP/2 指纹！
ANDROID_OKHTTP_JA3 = (
    "771,4865-4866-4867-49195-49199-49196-49200-52393-52392-49171-49172-156-157-47-53,"
    "0-23-65281-10-11-35-16-5-13-51-45-43,29-23-24,0"
)
ANDROID_OKHTTP_AKAMAI = "4:16777216|16711681|0|m,p,a,s"

resp_custom = requests.get(
    "https://tls.peet.ws/api/all",
    ja3=ANDROID_OKHTTP_JA3,
    akamai=ANDROID_OKHTTP_AKAMAI,
    headers={"User-Agent": "okhttp/4.12.0"},
)
print("Custom OkHttp JA3:", resp_custom.json()["tls"]["ja3_hash"])
```

### 方案二：Go `refraction-networking/utls` 高并发网关定制

在构建每秒数千请求的高并发分布式签名网关时，推荐使用 Go 语言的 **`uTLS`** 库——它允许你在字节级自由装配任意 TLS 扩展（包括精准复刻某款 App 专有魔改扩展或特定版 Conscrypt `ClientHelloSpec`）：

```go
package main

import (
	"context"
	"fmt"
	"net"
	"net/http"

	tls "github.com/refraction-networking/utls"
	"golang.org/x/net/http2"
)

func dialAndroidConscrypt(ctx context.Context, network, addr string) (net.Conn, error) {
	rawConn, err := (&net.Dialer{}).DialContext(ctx, network, addr)
	if err != nil {
		return nil, err
	}
	host, _, _ := net.SplitHostPort(addr)
	cfg := &tls.Config{ServerName: host}

	// 使用 HelloAndroid_11_OkHttp 预设或通过 HelloCustom 传入自定义 ClientHelloSpec
	uConn := tls.UClient(rawConn, cfg, tls.HelloAndroid_11_OkHttp)
	if err := uConn.HandshakeContext(ctx); err != nil {
		rawConn.Close()
		return nil, err
	}
	return uConn, nil
}

func main() {
	tr := &http2.Transport{
		DialTLSContext: func(ctx context.Context, network, addr string, _ *tls.Config) (net.Conn, error) {
			return dialAndroidConscrypt(ctx, network, addr)
		},
	}
	client := &http.Client{Transport: tr}
	resp, err := client.Get("https://tls.peet.ws/api/all")
	if err == nil {
		defer resp.Body.Close()
		fmt.Println("Status:", resp.Status)
	}
}
```

### 方案三：抓包中间人环节防 JA3 污染

很多逆向初学者发现：“**不挂代理时 App 正常，一挂 Burp Suite / Charles 抓包服务端就直接报 403 拒绝响应！**”
- **原因**：传统中间人代理在转发你的请求时，与目标服务器建立 TLS 握手的是 **Burp (Java JSSE)** 或 **Charles** 自身的网络栈，导致发往服务器的 JA3 变成了醒目的 Java 代理指纹！
- **解法**：在 Burp Suite / Mitmproxy 下游串联一层基于 `curl-impersonate` / `CycleTLS` / `mitm-tls-proxy` 的**上游指纹伪装转发代理（Upstream Proxy）**，由上游代理以真实 App 的 TLS 指纹与目标服务器握手。

---

## 5. JA3 的时代局限与向 JA4+ 的演进

自 **Chrome 110 / BoringSSL 2023+** 默认启用 **TLS Extension Permutation（扩展顺序随机化）** 以来，由于 JA3 直接对扩展原始顺序计算单一 MD5 哈希，同一个浏览器连续刷新 10 次页面会产生 **10 个截然不同的 JA3 MD5**！

为此，现代 WAF（Cloudflare、AWS WAF、FoxIO）已全面转向对扩展先排序、保留明文可读前缀并结合 ALPN/SNI/HTTP2 的 **[JA4 / JA4+ 指纹体系](./ja4_fingerprinting.md)**。在实战对抗中：
1. **切勿只核对 JA3**：必须同时使用 `https://tls.peet.ws/api/all` 核对 **JA3、JA4（排序后扩展集）以及 Akamai HTTP/2 帧指纹（`SETTINGS`、`WINDOW_UPDATE`、伪头部顺序 `:method,:path,:authority,:scheme`）** 三者与 `User-Agent` 完全自洽！
2. **排查顺序**：若接口返回异常，先原封不动复制抓包 Headers 放入 `curl_cffi` 复刻对应 TLS 指纹重放——若立刻恢复 `200 OK`，即 100% 确诊为 TLS / H2 协议栈指纹风控。
