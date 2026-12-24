---
title: "Charles Proxy 指南"
date: 2024-09-02
lastmod: 2026-12-24
type: posts
tags: ["Web", "Charles", "代理池", "Frida", "SSL Pinning", "Hook", "Protobuf", "抓包"]
weight: 10
---

# Charles Proxy 指南

## 概述

Charles 是 macOS / Windows / Linux 上最经典的图形化 HTTP/HTTPS 与 SOCKS 中间人抓包工具，以树状域名视图（Structure View）清晰、移动端代理链路稳定、静态资源映射便捷著称。在 **App 内嵌 H5 / WebView 逆向、微信小程序抓包以及无浏览器插件环境（如独立桌面客户端、iOS/Android 真机）的 JS 注入调试** 中，Charles 的 **Map Local** 与 **Rewrite** 组合往往比浏览器 DevTools 更具穿透力。

---

## 1. 基础配置与 HTTPS 证书信任链

### 1.1 桌面端证书安装与按需解密

1. **安装并信任根证书**：
   - 菜单栏进入 `Help -> SSL Proxying -> Install Charles Root Certificate`。
   - **macOS 必做步骤**：打开“钥匙串访问 (Keychain Access)”，搜索 `Charles Proxy CA`，双击展开 **“信任 (Trust)”**，将“使用此证书时”改为 **“始终信任 (Always Trust)”**。
2. **精准配置 SSL Proxying 白名单（切勿盲目全局 `*:443`）**：
   - 进入 `Proxy -> SSL Proxying Settings -> SSL Proxying`，勾选 `Enable SSL Proxying`。
   - 虽然添加 `*:443` 可以一键解密所有流量，但在真机抓包时会导致 Google Play / Apple iCloud / 银行类内置强 SSL Pinning 的后台服务大面积断网报错。实战推荐**按目标域名通配符放行**，或配合 Exclude 排除干扰域名：

```text
# Include (仅解密目标业务与静态资源域名)
Host: *.target.com        Port: 443
Host: api.target-cdn.cn   Port: 443

# Exclude (排除开启了双向认证 mTLS 或强 Pinning 的风控心跳域名)
Host: pinning.target.com  Port: 443
```

### 1.2 移动端（Android / iOS）证书配置要点

1. 查看本机局域网 IP 与端口（默认 HTTP 代理端口 `8888`）：`Help -> SSL Proxying -> Install Charles Root Certificate on a Mobile Device or Remote Browser`。
2. 手机 Wi-Fi 手动设置代理为 `<PC局域网IP>:8888`，首次连接时 Charles 会弹出 `Connection from 192.168.x.x` 授权弹窗，点击 **Allow**。
3. 手机浏览器访问 `http://chls.pro/ssl` 下载证书：
   - **iOS**：安装描述文件后，还需进入 `设置 -> 通用 -> 关于本机 -> 证书信任设置`，手动开启对 Charles 根证书的完全信任开关。
   - **Android 7.0 ~ 15+**：系统默认禁止第三方 App 信任用户级（User Store）CA 证书。在 Root 真机上需先从 Charles 导出 PEM 证书（`Help -> SSL Proxying -> Save Charles Root Certificate...`），计算旧版 OpenSSL Subject Hash 后注入系统证书区（Android 14+ APEX 挂载完整脚本参见 **[Android 环境配置指南](../../android/00-Quick-Start/setup.md)**）：

```bash
# 将导出的 charles-root.pem 转换为 Android 系统证书命名格式 (<hash>.0)
HASH=$(openssl x509 -inform PEM -subject_hash_old -in charles-root.pem | head -n 1)
cp charles-root.pem "${HASH}.0"
openssl x509 -inform PEM -text -in charles-root.pem -out /dev/null >> "${HASH}.0"
echo "生成系统证书文件: ${HASH}.0"
```

   - 若目标 App 还内置了 OkHttp `CertificatePinner`、`libflutter.so` 或自定义 BoringSSL 校验，需配合 Frida / Xposed SSL Unpinning 脚本放行流量。

---

## 2. 四大逆向核心功能详解

### Map Local (本地文件映射)

这是**无侵入替换移动端 WebView / 小程序 / PC 客户端线上 JS 文件**的头号利器。

- **典型场景**：目标 App 内的 H5 签名页面无法打开 F12，也没有 Local Overrides。你在 Charles 抓到线上混淆脚本 `https://static.target.com/app.8f3a1c.js`，将其保存到本地去混淆、删掉反调试并插入日志上报代码，然后通过 Map Local 让手机直接加载你电脑上的修改版 JS！
- **快捷入口**：右键目标请求 -> `Map Local...`（全局管理位于 `Tools -> Map Local`）。
- **路径匹配技巧**：线上打包产物常带时间戳或 Query 参数（如 `app.js?v=1735001`），配置 Map Local 时将 `Query` 字段留空或设为 `*`，即可忽略动态缓存参数稳定命中。

### Map Remote (远程服务重定向)

将客户端发往线上域名的请求透明转发到另一个远端或本地自建 Mock 服务：

- **典型场景**：把线上生产接口 `https://api.target.com:443/v2/*` 映射到你本地启动的 Python FastAPI 调试网关 `http://127.0.0.1:8000/v2/*`，在本地代码中打印、篡改或记录 App 发出的完整请求体后再决定是否代理回源站。
- **操作路径**：`Tools -> Map Remote` -> 配置 `Map From`（原协议/域名/路径）与 `Map To`（目标协议/主机/端口）。

### Rewrite (细粒度流式重写)

比 Map Local 更轻量，作用类似于 **[Burp Suite](burp_suite_guide.md)** 的 Match and Replace，支持对 Header、URL、Query 参数、状态码以及 Request/Response Body 执行正则搜索与替换：

- **操作路径**：`Tools -> Rewrite`。
- **高频逆向用途**：
  - **Add / Modify Header**：强行注入 `Access-Control-Allow-Origin: *` 解决跨域报错，或剥离 `Content-Security-Policy` 以便注入外部 Hook 脚本。
  - **Body 正则改写**：将响应 JSON 中的权限字段 `"is_vip":false` 实时改写为 `"is_vip":true` 测试客户端本地鉴权漏洞。
  - **Modify Status**：将服务端返回的 `403 Forbidden` 强制改为 `200 OK` 绕过前端状态码拦截页。

### Breakpoints (交互式断点) 与 Compose / Repeat

- **Breakpoints**：右键请求勾选 `Breakpoints`（全局开关在顶部红色六边形按钮）。可在请求发出前（Edit Request）或响应抵达客户端前（Edit Response）手动暂停修改内容。
  - *实战避坑*：移动端 App 通常设置了严格的 `3s ~ 5s` Socket Read Timeout，手动断点极易导致客户端超时断开重连。**凡是固定模式的改包，一律优先固化为 Rewrite 或 Map Local 规则**。
- **Compose & Repeat Advanced**：
  - 右键请求 -> `Compose`（钢笔图标）可原地修改任意参数与签名头重发测试；
  - 右键请求 -> `Repeat Advanced...` 支持设定并发线程数（Concurrency）与迭代次数，快速压测目标接口的 **签名重放窗口期** 与 **单 IP 速率限制阈值**；
  - 右键请求 -> `Copy cURL Request` 可一键导出带完整 Cookie 与 Header 的终端复现命令。

---

## 3. 移动端进阶抓包技巧

### 抓取绕过系统 HTTP 代理的流量 (SOCKS Proxy + VPN 透明强转)

部分 App 在代码中显式指定了 `Proxy.NO_PROXY`（如 Flutter `HttpClient`、Unity 游戏或自定义长连接 SDK），此时手机 Wi-Fi 里配的 HTTP 代理会被直接无视。

1. 在 Charles 开启 SOCKS 代理监听：`Proxy -> Proxy Settings -> SOCKS Proxy`，勾选 `Enable SOCKS Proxy`（默认端口 `8889`，同时勾选 `Enable HTTP connections through SOCKS proxy`）。
2. 在 Android 手机上使用全局 TUN 级转发工具（如 **Postern / Tun2Socks / Clash TUN 模式 / Magisk `iptables` 透明代理**），将目标 App 的全部 TCP 流量强制推入 `<PC局域网IP>:8889`，实现无死角拦截。

### 识别并处理二进制乱码 (Protobuf / 自定义压缩包)

当看到 `Content-Type: application/x-protobuf`、`application/grpc` 或 `application/octet-stream`，且 Charles 的 Response Text 面板呈现大量不可见乱码夹杂零星可读英文字符串时，大概率是 **Protocol Buffers (Protobuf)** 序列化数据：
- 可在 Charles 切换到 `Hex` 视图观察字段 Tag 特征（如 `0a` 代表 Field 1 Length-delimited 字符串，`10` 代表 Field 2 Varint 整数）；
- 或右键该请求 -> **`Save Response...`** 导出原始字节流交由命令行 `protoc --decode_raw` 无 `.proto` 裸解结构（见下方实战演练场）。

---

## 实战演练场：Map Local 去混淆替换 + Rewrite 自动剥离 CSP 与解码 Protobuf

下面是一套可直接照搬到真实 Web / App WebView 逆向项目中的三步连招实战。

### 演练 1：配置 Rewrite 规则表与一键导入 XML（剥离 CSP + 注入全局 Hook + 改写 VIP 响应）

在很多大厂 Web 页面或 App H5 中，即便你用代理向 HTML 注入了 `<script>`，浏览器也会因为响应头带有严格的 **`Content-Security-Policy` (CSP)** 而拒绝执行你的 Hook 脚本。我们需要用 Charles **Rewrite** 一次性完成 **“删 CSP 头 + 注入本地/内联 Hook `<script>` + 改写 JSON 响应 `{"vip":0}` -> `{"vip":1}`”**。

#### 1. 规则配置明细表（`Tools -> Rewrite` 新建规则集）

| 规则动作类型 (Type) | 作用位置 (Where) | Match (匹配条件) | Replace (替换值) | 逆向工程目的 |
| :--- | :--- | :--- | :--- | :--- |
| **Remove Header** | Response | Name: `Content-Security-Policy` | *(留空)* | 彻底剥离 CSP 限制，允许执行注入的内联/跨域 Hook 脚本 |
| **Remove Header** | Response | Name: `Content-Security-Policy-Report-Only` | *(留空)* | 阻止浏览器将我们的脚本注入行为通过 `report-uri` 上报给安全后台！ |
| **Body** | Response | Value: `</head>` | `<script>window.__HOOK_ACTIVE__=true;const _stringify=JSON.stringify;JSON.stringify=function(v){console.log("[Charles Hook] JSON.stringify:",v);return _stringify.apply(this,arguments);};</script></head>` | 在页面所有业务 JS 加载前抢先劫持 `JSON.stringify`，捕获加密前的明文对象 |
| **Body** (勾选 *Match whole value: 否*, *Regex: 是*) | Response | Value: `"vip"\s*:\s*0` | `"vip":1` | 实时将接口返回的非会员标识改写为 VIP 状态 |

#### 2. 可直接导入 Charles 的标准 Rewrite XML 配置文件

将下方内容保存为 `charles_re_lab_rewrite.xml`，打开 Charles -> `Tools -> Rewrite` -> 勾选 `Enable Rewrite` -> 点击左下角 **`Import...`** 即可一键载入整套规则（将 `target.com` 改为你的目标域名即可）：

```xml
<?xml version='1.0' encoding='UTF-8' ?>
<?charles serialisation-version='2.0' ?>
<rewriteSet-array>
  <rewriteSet>
    <active>true</active>
    <name>RE_Lab_CSP_Hook_And_VIP</name>
    <hosts>
      <locationPatterns>
        <locationMatch>
          <location>
            <host>*.target.com</host>
          </location>
          <enabled>true</enabled>
        </locationMatch>
      </locationPatterns>
    </hosts>
    <rules>
      <rewriteRule>
        <active>true</active>
        <ruleType>2</ruleType>
        <matchHeader>Content-Security-Policy</matchHeader>
        <matchValue></matchValue>
        <matchHeaderRegex>false</matchHeaderRegex>
        <matchValueRegex>false</matchValueRegex>
        <matchRequest>false</matchRequest>
        <matchResponse>true</matchResponse>
        <newHeader></newHeader>
        <newValue></newValue>
        <newHeaderRegex>false</newHeaderRegex>
        <newValueRegex>false</newValueRegex>
        <matchWholeValue>false</matchWholeValue>
        <caseSensitive>false</caseSensitive>
        <replaceType>2</replaceType>
      </rewriteRule>
      <rewriteRule>
        <active>true</active>
        <ruleType>2</ruleType>
        <matchHeader>Content-Security-Policy-Report-Only</matchHeader>
        <matchValue></matchValue>
        <matchHeaderRegex>false</matchHeaderRegex>
        <matchValueRegex>false</matchValueRegex>
        <matchRequest>false</matchRequest>
        <matchResponse>true</matchResponse>
        <newHeader></newHeader>
        <newValue></newValue>
        <newHeaderRegex>false</newHeaderRegex>
        <newValueRegex>false</newValueRegex>
        <matchWholeValue>false</matchWholeValue>
        <caseSensitive>false</caseSensitive>
        <replaceType>2</replaceType>
      </rewriteRule>
      <rewriteRule>
        <active>true</active>
        <ruleType>7</ruleType>
        <matchValue>&lt;/head&gt;</matchValue>
        <matchHeaderRegex>false</matchHeaderRegex>
        <matchValueRegex>false</matchValueRegex>
        <matchRequest>false</matchRequest>
        <matchResponse>true</matchResponse>
        <newValue>&lt;script&gt;const _s=JSON.stringify;JSON.stringify=function(v){console.log(&quot;[Hook]&quot;,v);return _s.apply(this,arguments);};&lt;/script&gt;&lt;/head&gt;</newValue>
        <newHeaderRegex>false</newHeaderRegex>
        <newValueRegex>false</newValueRegex>
        <matchWholeValue>false</matchWholeValue>
        <caseSensitive>false</caseSensitive>
        <replaceType>1</replaceType>
      </rewriteRule>
      <rewriteRule>
        <active>true</active>
        <ruleType>7</ruleType>
        <matchValue>&quot;vip&quot;\s*:\s*0</matchValue>
        <matchHeaderRegex>false</matchHeaderRegex>
        <matchValueRegex>true</matchValueRegex>
        <matchRequest>false</matchRequest>
        <matchResponse>true</matchResponse>
        <newValue>&quot;vip&quot;:1</newValue>
        <newHeaderRegex>false</newHeaderRegex>
        <newValueRegex>false</newValueRegex>
        <matchWholeValue>false</matchWholeValue>
        <caseSensitive>false</caseSensitive>
        <replaceType>2</replaceType>
      </rewriteRule>
    </rules>
  </rewriteSet>
</rewriteSet-array>
```

---

### 演练 2：Map Local 替换混淆 `app.bundle.js` 并保留 CORS 跨域头

当目标页面通过独立 CDN 域名（例如 `<script src="https://cdn.target-static.com/js/app.bundle.js" crossorigin="anonymous"></script>`）加载混淆核心脚本时，直接做 Map Local 极易踩中两个经典大坑：**① 浏览器 304 强缓存导致根本不走本地文件；② Map Local 返回的本地响应丢失了 CDN 原本的 `Access-Control-Allow-Origin` 响应头，触发浏览器 CORS 拦截报错！**

按以下标准 4 步操作可 100% 避坑：

1. **下载原始混淆包并本地美化插桩**：
   - 在 Charles 中找到 `app.bundle.js` 请求 -> 右键 **`Save Response...`** 保存为 `~/re_labs/app.bundle.raw.js`。
   - 使用 `prettier` 或 `js-beautify` 格式化后，定位到签名拼接函数并在返回前植入 `console.trace`（如果是在无法开控制台的手机 WebView 中，可改为 `navigator.sendBeacon("https://debug.local/collect", JSON.stringify({ rawStr, sign }))` 直接发包让 Charles 抓到明文！）：

```bash
# 1. 格式化单行压缩的混淆脚本
npx prettier --parser babel ~/re_labs/app.bundle.raw.js > ~/re_labs/app.bundle.hooked.js
```

```javascript
// 2. 在 ~/re_labs/app.bundle.hooked.js 的签名出口处插入调用栈与入参打印
function _0x4a2b(rawStr) {
  const sign = _0x91c3_md5_hmac(rawStr);
  console.trace("[SIGN]", rawStr, sign); // 实时打印待签原文、最终签名与完整调用栈！
  return sign;
}
```

2. **绑定 Map Local 映射**：
   - 打开 `Tools -> Map Local` -> 勾选 `Enable Map Local` -> `Add`：
     - **Protocol**: `https`
     - **Host**: `cdn.target-static.com`
     - **Port**: `443`
     - **Path**: `/js/app.bundle.js`（若文件名含动态 Hash 可写 `/js/app.bundle.*.js`）
     - **Query**: `*`
     - **Local path**: `/Users/yourname/re_labs/app.bundle.hooked.js`
3. **补齐 CORS 响应头与禁用缓存（关键！）**：
   - 勾选 Charles 菜单 `Tools -> No Caching`（自动剥离请求中的 `If-Modified-Since` / `If-None-Match`，杜绝 `304 Not Modified` 绕过本地文件）。
   - 在 `Tools -> Rewrite` 中针对 `cdn.target-static.com` 添加两条 **Add Header (Response)** 规则（勾选 *Replace existing*）：
     - `Access-Control-Allow-Origin`: `*`
     - `Content-Type`: `application/javascript; charset=utf-8`
   - 若页面同时在 `<script>` 标签上写了 **`integrity="sha384-..."` (SRI 子资源完整性校验)**，再加一条 HTML Body Rewrite 规则将 `integrity="[^"]+"` 正则替换为空字符串即可完美放行！
4. **验证生效**：刷新客户端页面，在 Charles 的 `Notes` 栏看到 `Mapped to local file: .../app.bundle.hooked.js`，同时控制台立即输出 `[SIGN]` 明文与调用栈。

---

### 演练 3：从 Charles 导出二进制响应并在终端裸解 Protobuf 结构

当你在 Charles 抓到某 App 接口 `POST https://api.target.com/v3/feed` 返回二进制数据，没有 `.proto` 源文件时，按如下流水线在终端快速还原协议字段：

1. 在 Charles 请求列表右键该会话 -> **`Save Response...`** -> 保存为 `response.bin`（注意：不要选 Copy Response Text，必须用 `Save Response...` 保持原始字节不被 UTF-8 损坏！）。
2. 在终端使用 `xxd` 检查头部魔数（区分纯 Protobuf、Gzip 残余还是 gRPC 5 字节帧头）：

```bash
# 1. 查看前 32 字节的十六进制与可打印字符
xxd -l 32 response.bin
# 示例输出 A（纯 Protobuf，首字节 0x0a = field 1, wire type 2 字符串）：
# 00000000: 0a10 7573 6572 5f39 3837 3635 3433 3231  ..user_987654321
# 00000010: 10e8 071a 1808 0112 1444 6576 546f 6f6c  .........DevTool

# 2. 若请求头 Content-Type 为 application/grpc，前 5 字节为 [1字节压缩标志 + 4字节大端长度]
#    例如首字节是 00 00 00 00 4a ...，先用 dd 剥掉前 5 字节再喂给 protoc：
# dd if=response.bin bs=1 skip=5 of=payload.pb

# 3. 使用 protoc --decode_raw 无 Schema 裸解嵌套字段编号与数据值！
protoc --decode_raw < response.bin
```

执行后即可在终端清晰看到还原后的协议层级树，据此直接编写 Python `blackboxprotobuf` 或反推 `.proto` 定义：

```protobuf
1: "user_987654321"
2: 1000
3 {
  1: 1
  2: "DevTools_Protobuf_Sample"
}
```

---

## 总结

Charles 是连接桌面端分析环境与移动端/客户端流量的轻量级枢纽：

- **SSL Proxying + 系统证书**：按域名白名单精准解开 HTTPS 流量。
- **Map Local + No Caching + CORS Rewrite**：无需 Root App 或反编译重打包，原地热替换线上混淆 JS 并回传明文日志。
- **Rewrite XML + `protoc --decode_raw`**：自动化剥离 CSP 防护、篡改业务响应状态，并快速解析二进制私有协议。
