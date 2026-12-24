---
title: "Web 二进制协议 (Protobuf / gRPC-Web / MsgPack) 与流式接口 (SSE / Fetch Stream) 逆向"
date: 2026-12-24
lastmod: 2026-12-24
type: posts
tags: ["Web", "Protobuf", "gRPC-Web", "MsgPack", "SSE", "协议逆向", "进阶"]
weight: 10
---

# Web 二进制协议 (Protobuf / gRPC-Web / MsgPack) 与流式接口 (SSE / Fetch Stream) 逆向

> **📌 文档状态与前置阅读（最后更新：2026-12-24 (UTC+8)）**
>
> 随着高并发金融交易台、实时弹幕/音视频信令、AI 大模型流式对话及跨端微服务的普及，越来越多的核心接口放弃了明文 JSON，全面转向 **Protobuf、gRPC-Web、MessagePack** 等紧凑二进制序列化协议以及 **Fetch `ReadableStream` 流式传输**。建议配合以下基础章节阅读：
> - **[HTTP/HTTPS 协议基础](../01-Foundations/http_https_protocol.md)** 与 **[HTTP/2 与 HTTP/3 逆向挑战](./http2_http3.md)**
> - **[Web API 与 Ajax 通信](../01-Foundations/web_api_and_ajax.md)** 与 **[API 接口逆向工程](../03-Basic-Recipes/api_reverse_engineering.md)**

当你在 Chrome DevTools 的 Network 面板点开一个核心接口，却看到请求体是一串乱码般的二进制字节、`AAAAA...` 开头的神秘 Base64，或者响应标签页一片空白（一直处于流式传输态）时，本章提供的协议指纹速查表、前端 `.proto` 自动提取术与零依赖 Python 盲解流水线将帮你直接打穿这层黑盒。

---

## 1. Web 端非 JSON 协议全景与识别特征

在抓包工具（DevTools / Mitmproxy / Charles）中截获未知载荷时，优先交叉核对 **`Content-Type` 请求/响应头** 与 **载荷前 8 字节魔数（Hex / Base64 前缀）**：

| 协议体系 | 典型 `Content-Type` 头部 | 首字节魔数 / Base64 视觉特征 | 编码结构核心特征 | 典型应用场景 |
|---------|-------------------------|----------------------------|-----------------|-------------|
| **gRPC-Web (Binary)** | `application/grpc-web+proto` 或 `application/grpc-web` | `00 00 00 00 xx`（Data 帧）<br>`80 00 00 00 xx`（Trailer 帧） | **5 字节大端帧头** (`1B Flag + 4B Length`) 包裹 Protobuf 消息，末尾必带 `0x80` 状态帧 | Envoy / Istio 网关后的现代微服务 Web 台 |
| **gRPC-Web (Text)** | `application/grpc-web-text` 或 `...+proto` | 文本恒以 **`AAAAA`** 开头（当单帧 < 1KB 时 `00 00 00 0x` 的 Base64 前缀） | 将上述 5 字节帧流按 flush 批次做分段 Base64 编码（**注意中间可能夹杂 `=` 号！**） | 兼容不支持二进制流缓冲的旧版 HTTP/1.1 代理 |
| **Connect-RPC** | `application/connect+proto` | 流式模式同为 `00 00 00 00 xx`，结束帧 Flag 为 `0x02` | Buf 生态新一代协议；结束帧 `0x02` 内嵌 JSON 格式的 Trailer 与错误详情 | 采用 `@connectrpc/connect-web` 的现代 TypeScript 站点 |
| **原生 Protobuf** | `application/x-protobuf`、`application/octet-stream` | 常见 `08` (`field 1, varint`)、`0a` (`field 1, len`)、`12` (`field 2, len`) | 无 5 字节外层帧头，首字节直接是 `(field_number << 3) \| wire_type` 的 Tag Varint | 短视频弹幕包、地图瓦片矢量数据、行情快照 |
| **MessagePack** | `application/msgpack`、`application/x-msgpack` | `80`~`8f` (fixmap)、`90`~`9f` (fixarray)、`de`/`df` (map16/32) | 自描述二进制 JSON：保留键名字符串（Hex 视图中可直接看到明文 ASCII 字段名！） | 网页游戏状态同步、高吞吐 WebSocket 推送 |
| **CBOR (RFC 8949)** | `application/cbor` | `a0`~`b7` (Major Type 5 Map) 或自描述魔数 `d9 d9 f7` | 类似 MsgPack 的自描述键值编码，支持字节串与 BigNum 标签 | WebAuthn / Passkey (FIDO2) 认证载荷、IoT 控制台 |
| **GraphQL APQ** | `application/json` | URL 或 JSON 含 `extensions.persistedQuery.sha256Hash` | 请求不传完整 GraphQL `query` 语句，仅传查询文本的 SHA-256 摘要以隐藏 Schema 并省带宽 | 头部跨境电商、大型社交与流媒体门户 |

> 💡 **一秒区分 Protobuf 与 MsgPack / CBOR**：打开 Hex 视图观察是否有大量可读字段名（如 `user_id`、`price`）。**如果键名以明文字符串反复出现，大概率是自描述的 MsgPack 或 CBOR**（直接 `pip install msgpack cbor2` 一行解码）；**如果只有紧凑的数值字节与纯业务值字符串、完全看不见任何键名，则几乎 100% 是无键名 Schema 驱动的 Protobuf / Thrift**。

### 附：GraphQL 持久化查询 (Persisted Queries) 的两招破局法

遇到仅发送 `{"operationName":"GetFeed","variables":{...},"extensions":{"persistedQuery":{"version":1,"sha256Hash":"8f9c..."}}}` 的接口：
1. **固定查询直放**：若只需抓取现有接口数据，直接保留原 `operationName` 与 `sha256Hash` 不变，仅修改 `variables` 中的分页游标即可合法请求；
2. **还原完整 Schema / 注入自定义字段**：在前端 Webpack 产物中全局搜索该 `sha256Hash` 字符串或 `"kind":"Document"`，通常能直接找到前端预编译的 GraphQL AST 语法树；若后端采用 Apollo 标准动态 APQ（非白名单锁死模式），构造新查询计算 SHA-256 后，当服务端首次返回 `"PersistedQueryNotFound"` 时附带完整 `query` 文本重发一次即可完成注册。

---

## 2. gRPC-Web 帧格式与前端 Protobuf 运行时 Schema 提取

### gRPC-Web 5 字节帧封装解剖

为什么你把 `application/grpc-web+proto` 的请求体直接喂给 `protoc --decode_raw` 会报 `Failed to parse input`？**因为 gRPC-Web 在裸 Protobuf 载荷外层多套了一个 5 字节的传输帧头！**

由于浏览器 Fetch / XHR API 无法像原生 HTTP/2 客户端那样直接读取底层 HTTP/2 Trailing Headers（尾部帧），gRPC-Web 规范将 HTTP/2 的 Data 帧与 Trailer 状态帧统一编码进了 HTTP 响应体字节流中：

```mermaid
flowchart LR
    subgraph Stream["HTTP Response Body 连续字节流"]
        direction LR
        subgraph F1["Frame #1: Data Frame"]
            D_FLAG["Flag: 1 Byte (0x00 未压缩 / 0x01 gzip)"]
            D_LEN["Length: 4 Bytes Big-Endian uint32"]
            D_BODY["Protobuf Binary Payload (N Bytes)"]
        end
        subgraph F2["Frame #2: Trailer Frame (流结束标志)"]
            T_FLAG["Flag: 1 Byte (0x80 Trailer 标志位 MSB=1)"]
            T_LEN["Length: 4 Bytes Big-Endian uint32"]
            T_BODY["ASCII HTTP/1 风格头: grpc-status: 0\r\ngrpc-message: OK\r\n"]
        end
        F1 --> F2
    end
```

- **发请求时（客户端 -> 服务端）**：你构造好 Protobuf 字节串 `pb_bytes` 后，必须在头部拼上 `struct.pack(">BI", 0x00, len(pb_bytes))`，并携带请求头 `Content-Type: application/grpc-web+proto` 与 `X-Grpc-Web: 1`，否则 Envoy 网关会直接返回 HTTP 415 或空响应。
- **收响应时（服务端 -> 客户端）**：循环按 5 字节帧头切包——`flag == 0x00` 的切片交给 Protobuf 解码器；`flag == 0x80` 的切片按 CRLF 文本解析检查 `grpc-status` 是否为 `"0"`（非 0 代表业务或鉴权报错，详情在 `grpc-message` 头中）。

### Protobuf 底层 TLV (Tag-Length-Value) 与多字节 Tag 速查表

在手工对照 Hex 载荷与 JS 反序列化逻辑时，牢记每个字段均以 Varint 编码的 `Tag = (field_number << 3) | wire_type` 起始：

| `wire_type` | 助记名 | 长度决定方式 | 对应 `.proto` 标量与复合类型 | 逆向盲解关键陷阱 |
|------------|-------|-------------|----------------------------|-----------------|
| **`0`** | `VARINT` | 读至首个最高位 `MSB == 0` 的字节为止 | `int32`, `int64`, `uint32`, `uint64`, `sint32`, `sint64`, `bool`, `enum` | **负数 `int32` 恒占 10 字节补码**，而负数 `sint32` 采用 ZigZag 仅占 1~5 字节 |
| **`1`** | `I64` | 固定 **8 Bytes**（Little-Endian 小端序） | `fixed64`, `sfixed64`, `double` | 看到连续 8 字节且最高两字节在 `0x3f`~`0x41` 附近，大概率是 IEEE-754 `double` 浮点数 |
| **`2`** | `LEN` | 紧随 1 个表示字节长度的 Varint `L`，后跟 `L` 字节 | `string`, `bytes`, **嵌套 `message`**, **Packed `repeated` 数组** | **同一种 Wire Type 承载 4 种语义**！盲解器必须验证 `pos + L <= len(buf)` 才能区分字符串与子消息 |
| **`3` / `4`** | `SGROUP` / `EGROUP` | 成对标签闭合（Proto2 遗留，已废弃） | `group`（现代 Web 接口罕见） | 若盲解中大量出现 `wire_type 3/4`，说明输入根本不是裸 Protobuf（检查是否漏剥 5B 帧头或未解压 gzip！） |
| **`5`** | `I32` | 固定 **4 Bytes**（Little-Endian 小端序） | `fixed32`, `sfixed32`, `float` | 常用于 32 位时间戳、IPv4 地址整数或 3D 坐标 `float` |

> ⚠️ **字段号 `>= 16` 的双字节 Tag 视觉盲区**：当 `field_number` 在 `1..15` 时，`(fno << 3) | wtype <= 0x7f`，Tag 只占 1 个字节（例如 `field 1, string` 为 `0x0a`）；一旦 `field_number >= 16`（如 `field 16, string`），`(16 << 3) | 2 = 130 (0x82)`，Varint 编码会膨胀为**两个字节 `82 01`**！手工阅读 Hex 时切勿把第二个字节 `0x01` 误当成字符串长度。

### 如何在混淆后的前端 JS 中一键还原 `.proto` 定义？

虽然无 Schema 盲解（`protoc --decode_raw`）能看到字段编号和数值，但看不出字段业务含义（比如 `field 7` 究竟是 `discount_price` 还是 `tax_amount`）以及枚举常量名。**好消息是：前端 JS 为了完成序列化和反序列化，必然把完整的字段编号映射表打包进了浏览器里！** 主流前端 Protobuf 运行时分为三大流派，各有精准提取公式：

#### 流派 A：`protobufjs`（嵌入 JSON Descriptor —— 可 100% 无损还原 `.proto`）

使用 `pbjs -t json-module` 或 `protobuf.Root.fromJSON(...)` 编译的站点，会在 JS 包内直接内嵌一棵包含 `nested`、`fields`、`id`、`type`、`values` 的完整 JSON 树。只需在页面加载前（Tampermonkey `@run-at document-start` 或结合上一章的 Webpack `__req.m` 遍历）拦截 `fromJSON` 并运行以下还原器，即可在控制台自动吐出整站完整的 `.proto` 源文件：

```javascript
/**
 * 将前端 protobufjs 内嵌的 JSON Descriptor 一键逆向还原为标准 .proto 文件
 */
function descriptorToProto(node, indent = "", isRoot = true) {
  const lines = isRoot ? ['syntax = "proto3";\n'] : [];
  for (const [name, def] of Object.entries(node.nested || {})) {
    if (def.values) {
      lines.push(`${indent}enum ${name} {`);
      for (const [k, v] of Object.entries(def.values)) lines.push(`${indent}  ${k} = ${v};`);
      lines.push(`${indent}}`);
    } else if (def.fields || def.nested) {
      if (!def.fields && isRoot && def.nested) {
        lines.push(`package ${name};\n`, descriptorToProto(def, "", false));
      } else {
        lines.push(`${indent}message ${name} {`);
        if (def.nested) lines.push(descriptorToProto(def, indent + "  ", false));
        for (const [fname, f] of Object.entries(def.fields || {})) {
          const rule = f.rule === "repeated" ? "repeated " : "";
          const fieldType = f.keyType ? `map<${f.keyType}, ${f.type}>` : `${rule}${f.type}`;
          lines.push(`${indent}  ${fieldType} ${fname} = ${f.id};`);
        }
        lines.push(`${indent}}`);
      }
    }
  }
  return lines.join("\n");
}

// 实战自动捕获技巧：遍历 Webpack 模块缓存，自动搜寻并导出所有 protobufjs Root 实例
function scanWebpackForProtobufJs(webpackReq) {
  for (const [modId, cacheEntry] of Object.entries(webpackReq.c || {})) {
    const exp = cacheEntry?.exports;
    const rootCandidate = exp?.Root || exp?.default?.Root;
    if (rootCandidate && typeof rootCandidate.fromJSON === "function" && !rootCandidate.__hooked) {
      const rawFromJSON = rootCandidate.fromJSON;
      rootCandidate.fromJSON = function (jsonDesc, root) {
        console.log(`[+] 从模块 ${modId} 截获完整 Protobuf Schema:\n`, descriptorToProto(jsonDesc));
        return rawFromJSON.call(this, jsonDesc, root);
      };
      rootCandidate.__hooked = true;
    }
  }
}
```

#### 流派 B：`google-protobuf` (`protoc-gen-js`) 与 `ts-proto`（扫描 `switch-case` 读取表）

官方 `protoc --js_out=import_style=commonjs,binary` 生成的代码不含 JSON 树，但在每个消息类上都会生成高度模板化的 `deserializeBinaryFromReader` 与 `toObject` 方法——这正是天然的字段字典：

```javascript
// 在混淆 JS 中全局搜索 "nextField" 或 "getFieldNumber" 即可定位如下结构：
proto.order.QuoteTick.deserializeBinaryFromReader = function(msg, reader) {
  while (reader.nextField()) {
    if (reader.isEndGroup()) break;
    var field = reader.getFieldNumber();
    switch (field) {
      case 1: var v = reader.readString(); msg.setSymbol(v); break;      // -> string symbol = 1;
      case 2: var v = reader.readDouble(); msg.setPrice(v); break;       // -> double price = 2;
      case 3: var v = reader.readSint32(); msg.setDeltaBps(v); break;    // -> sint32 delta_bps = 3;
      case 4: var v = new proto.order.Depth; reader.readMessage(v, ...); // -> Depth depth = 4;
      default: reader.skipField(); break;
    }
  }
  return msg;
};
```

注意看 `case 3: reader.readSint32()`！如果在盲解时不知道它是 `sint32`（采用 **ZigZag 编码**：将有符号整数映射为无符号数 `(n << 1) ^ (n >> 31)`，即 `-1 -> 1, 1 -> 2, -2 -> 3`），直接按普通 `int32` Varint 解码会把 `-185` 错读成正数 `369`。通过前端 `readSint32` / `writeSint32` 关键字就能一锤定音！

#### 流派 C：`@bufbuild/protobuf` (`protobuf-es`)

新一代 TypeScript 站点广泛使用 `@bufbuild/protobuf`，直接在源码中搜索 `makeMessageType` 或 `newFieldList`，即可拿到极度清晰的字段元数据数组：
`{ no: 1, name: "symbol", kind: "scalar", T: 9 /* ScalarType.STRING */ }`（其中 `T` 严格对应 `google/protobuf/descriptor.proto` 中的 `FieldDescriptorProto.Type` 枚举：`1=DOUBLE, 3=INT64, 5=INT32, 8=BOOL, 9=STRING, 12=BYTES, 17=SINT32, 18=SINT64`）。

---

## 3. 现代流式接口逆向（SSE / Fetch `ReadableStream` / NDJSON）

### 为什么 DevTools Network 面板经常抓不到流式响应内容？

在逆向 AI 对话流、实时量化订单簿或分块加密数据流时，很多同学发现 Network 面板里请求状态显示 `200`，但点开 **Response** 或 **EventStream** 标签页却是一片空白，或者等到连接断开才一次性卡死刷新。原因在于：
1. 经典 `EventSource` API 只支持 `GET` 且不能自定义鉴权 Header（如 `Authorization` 或动态签名头），因此 95% 的现代站点改用 **`fetch(url, { method: "POST", headers, body })` + `response.body.getReader()`** 手工消费 `ReadableStream`；
2. 即便站点使用了原生 `EventSource`，当服务端推送自定义命名事件（例如 `event: orderbook_delta\ndata: {...}\n\n`）时，仅监听默认 `es.onmessage` 会完全漏掉自定义事件，因为 WHATWG 规范规定非 `message` 类型的命名事件仅触发 `es.addEventListener("orderbook_delta", ...)`；
3. 许多高防接口返回的不是标准 `text/event-stream`，而是 **`application/x-ndjson`（换行分隔 JSON）**、**分块二进制 `grpc-web+proto`**，甚至**每块经过 AES-CTR / XOR 流式混淆的 `application/octet-stream`**。

### 无损三层流式 Hook：克隆 `ReadableStream` + `EventSource` 命名事件 + `TextDecoder`

注意：`ReadableStream` 一旦被调用 `.getReader()` 加锁读取，流字节就会被消费耗尽，原网页业务逻辑会立即报错 `TypeError: ReadableStream is locked`。**正确的无损拦截姿势是调用标准 `response.clone()`（底层自动对流执行 `stream.tee()` 分叉）**，并同时覆盖 `EventSource` 自定义事件与 `TextDecoder` 明文出口：

```javascript
/**
 * 浏览器控制台 / 油猴 document-start 注入：全覆盖拦截 Fetch 流、EventSource 命名事件与 TextDecoder 明文
 */
(function installStreamingHooks() {
  // 第 1 层：无损分叉克隆 window.fetch 的 ReadableStream 字节流
  const rawFetch = window.fetch;
  window.fetch = async function (...args) {
    const reqUrl = typeof args[0] === "string" ? args[0] : args[0]?.url || "";
    const resp = await rawFetch.apply(this, args);
    const ctype = (resp.headers.get("content-type") || "").toLowerCase();

    if (resp.body && /event-stream|ndjson|grpc-web|octet-stream/.test(ctype)) {
      const clonedResp = resp.clone(); // 底层自动 tee() 双路分流，绝不干扰页面自身读取
      (async () => {
        const reader = clonedResp.body.getReader();
        const decoder = new TextDecoder("utf-8");
        let chunkSeq = 0;
        while (true) {
          const { done, value } = await reader.read();
          if (done) break;
          chunkSeq++;
          // 必须传 { stream: true }，防止多字节 UTF-8 中文跨 TCP 分片时出现乱码！
          const preview = ctype.includes("proto") || ctype.includes("octet")
            ? Array.from(value.slice(0, 32)).map((b) => b.toString(16).padStart(2, "0")).join(" ")
            : decoder.decode(value, { stream: true });
          console.debug(`[StreamHook][${reqUrl}] #${chunkSeq} (${value.byteLength}B):`, preview);
        }
      })().catch((err) => console.warn("[StreamHook] Reader error:", err));
    }
    return resp;
  };

  // 第 2 层：劫持原生 EventSource，同时捕获默认 message 与自定义 event: <name> 命名推送
  if (typeof window.EventSource === "function") {
    const NativeES = window.EventSource;
    window.EventSource = function (url, init) {
      const es = new NativeES(url, init);
      const origAdd = es.addEventListener.bind(es);
      origAdd("message", (ev) => console.debug(`[SSE][message] id=${ev.lastEventId}:`, ev.data));
      es.addEventListener = function (type, listener, options) {
        if (type !== "message" && typeof listener === "function") {
          const wrapped = function (ev) {
            console.debug(`[SSE][${type}] id=${ev.lastEventId}:`, ev.data);
            return listener.call(this, ev);
          };
          return origAdd(type, wrapped, options);
        }
        return origAdd(type, listener, options);
      };
      return es;
    };
    window.EventSource.prototype = NativeES.prototype;
  }

  // 第 3 层：若流式二进制块在 JS 层先解密再转字符串，直接 Hook TextDecoder 一网打尽明文！
  const rawDecode = TextDecoder.prototype.decode;
  TextDecoder.prototype.decode = function (input, options) {
    const text = rawDecode.call(this, input, options);
    if (text && text.length > 2 && /"delta"|"token"|"price"|grpc-status/.test(text)) {
      console.log("[TextDecoder 明文捕获]:", text);
    }
    return text;
  };
})();
```

---

## 4. 实战演练场 (Hands-on Lab)：零依赖 Python 实现 gRPC-Web 多帧编解码与无 Schema 盲解流水线

在实际爬虫或协议测试脚本中，如果每次遇到一个只有 4~5 个字段的 gRPC-Web 接口都要去装 `protoc` 编译一套桩代码，迭代效率极低；更隐蔽的是，**流式 `application/grpc-web-text` 响应中每一帧独立 flush 时都会产生 Base64 `=` 填充符（例如 `...==gAAA...=`）**，若直接调用 Python 标准库 `base64.b64decode(body)`，解码器会在遇到第一个内部 `=` 号时静默截断，导致后续数据帧与 `0x80` Trailer 状态帧全部丢失！

下面我们编写一个**零第三方依赖（仅用 Python 3 标准库）、经过完整边界校验**的实战工具 `grpc_web_protocol_lab.py`，涵盖：
1. Protobuf 核心 Wire 原语（64 位负数补码兼容 Varint、ZigZag 有符号编解码、64-bit `double` 与 Length-delimited 嵌套结构）；
2. gRPC-Web 5 字节帧打包器、抗内部 `=` 截断的分段 `grpc-web-text` Base64 解码器，以及 `0x00` Data + `0x80` Trailer 多帧解包器；
3. **带严格长度越界校验的无 Schema 递归盲解器 (`blind_decode_protobuf`)**——不会像简陋脚本那样把 `"BTC-PERP"` 这种碰巧符合 Tag 格式的普通 ASCII 字符串误判成嵌套子消息！

### 完整实验脚本 (`grpc_web_protocol_lab.py`)

```python
#!/usr/bin/env python3
"""
grpc_web_protocol_lab.py
零依赖实现 gRPC-Web (grpc-web+proto 与分段 Base64 grpc-web-text) 多帧编解码器
以及无 .proto 文件的递归 Protobuf 盲解 (Blind Decoder) 与往返完整性校验
"""
from __future__ import annotations
import base64, re, struct
from typing import Any

# ==================== 1. Protobuf Wire 原语编解码 ====================
def encode_varint(val: int) -> bytes:
    if val < 0:
        val &= (1 << 64) - 1
    out = bytearray()
    while val >= 0x80:
        out.append((val & 0x7F) | 0x80)
        val >>= 7
    out.append(val)
    return bytes(out)

def decode_varint(buf: bytes, pos: int) -> tuple[int, int]:
    res, shift = 0, 0
    while True:
        if pos >= len(buf) or shift >= 70:
            raise ValueError("Invalid varint")
        b = buf[pos]
        pos += 1
        res |= (b & 0x7F) << shift
        if not (b & 0x80):
            return res, pos
        shift += 7

def zigzag_encode(n: int) -> int:
    return (n << 1) ^ (n >> 63)

def zigzag_decode(z: int) -> int:
    return (z >> 1) ^ -(z & 1)

def pb_varint(fno: int, val: int) -> bytes:
    return encode_varint((fno << 3) | 0) + encode_varint(val)

def pb_bytes(fno: int, raw: bytes) -> bytes:
    return encode_varint((fno << 3) | 2) + encode_varint(len(raw)) + raw

def pb_f64(fno: int, val: float) -> bytes:
    return encode_varint((fno << 3) | 1) + struct.pack("<d", val)

# ==================== 2. gRPC-Web 5 字节帧封装与分段 Base64 解包 ====================
def pack_grpc_web_frame(payload: bytes, is_trailer: bool = False) -> bytes:
    return struct.pack(">BI", 0x80 if is_trailer else 0x00, len(payload)) + payload

def decode_grpc_web_text(b64_stream: str) -> bytes:
    # 实战坑点：流式 grpc-web-text 每次 flush 都会产生独立的 '=' 填充段，直接 b64decode 会在首个 '=' 处截断
    return b"".join(base64.b64decode(seg) for seg in re.findall(r"[A-Za-z0-9+/]+={0,2}", b64_stream))

def unpack_grpc_web_stream(raw_stream: bytes) -> tuple[list[bytes], dict[str, str]]:
    pos, data_frames, trailers = 0, [], {}
    while pos < len(raw_stream):
        flag, length = struct.unpack(">BI", raw_stream[pos : pos + 5])
        body = raw_stream[pos + 5 : pos + 5 + length]
        if len(body) != length:
            raise ValueError("Truncated gRPC-Web frame")
        pos += 5 + length
        if flag & 0x80:
            for line in body.decode("utf-8", errors="replace").splitlines():
                if ":" in line:
                    k, v = line.split(":", 1)
                    trailers[k.strip().lower()] = v.strip()
        else:
            data_frames.append(body)
    return data_frames, trailers

# ==================== 3. 无 Schema 递归盲解 Protobuf 语法树 ====================
def blind_decode_protobuf(buf: bytes, depth: int = 0) -> list[dict[str, Any]]:
    pos, fields = 0, []
    while pos < len(buf):
        tag, pos = decode_varint(buf, pos)
        fno, wtype = tag >> 3, tag & 0x07
        if fno <= 0 or fno > (1 << 29) - 1:
            raise ValueError("Invalid field number")
        if wtype == 0:
            v, pos = decode_varint(buf, pos)
            fields.append({"field": fno, "wire": "varint", "uint": v, "sint_zigzag": zigzag_decode(v)})
        elif wtype == 1:
            if pos + 8 > len(buf):
                raise ValueError("Truncated 64-bit")
            fields.append({"field": fno, "wire": "64bit", "double": round(struct.unpack("<d", buf[pos : pos + 8])[0], 6)})
            pos += 8
        elif wtype == 2:
            ln, pos = decode_varint(buf, pos)
            if pos + ln > len(buf):
                raise ValueError("Truncated length-delimited field")
            chunk, pos = buf[pos : pos + ln], pos + ln
            parsed: Any = None
            if depth < 4 and len(chunk) >= 2:
                try:
                    sub = blind_decode_protobuf(chunk, depth + 1)
                    if sub:
                        parsed = {"nested_msg": sub}
                except ValueError:
                    parsed = None
            if parsed is None:
                try:
                    txt = chunk.decode("utf-8")
                    parsed = txt if all(c.isprintable() for c in txt) else chunk.hex()
                except UnicodeDecodeError:
                    parsed = chunk.hex()
            fields.append({"field": fno, "wire": "len", "len": ln, "val": parsed})
        elif wtype == 5:
            if pos + 4 > len(buf):
                raise ValueError("Truncated 32-bit")
            fields.append({"field": fno, "wire": "32bit", "float": round(struct.unpack("<f", buf[pos : pos + 4])[0], 4)})
            pos += 4
        else:
            raise ValueError(f"Unsupported wire_type {wtype}")
    return fields

if __name__ == "__main__":
    def build_quote(seq: int, sym: bytes, price: float, delta_bps: int) -> bytes:
        tick = pb_bytes(1, sym) + pb_f64(2, price) + pb_varint(3, zigzag_encode(delta_bps))
        return pb_varint(1, seq) + pb_varint(2, 1766563200123) + pb_bytes(3, tick)

    f1 = pack_grpc_web_frame(build_quote(1001, b"BTC-PERP", 98420.75, -185))
    f2 = pack_grpc_web_frame(build_quote(1002, b"ETH-PERP", 3625.50, +42))
    ft = pack_grpc_web_frame(b"grpc-status:0\r\ngrpc-message:OK\r\nx-trace-id:req-9941a\r\n", is_trailer=True)
    raw_stream = f1 + f2 + ft

    # 模拟服务端逐帧 flush 产生的多段含 '=' 填充的 grpc-web-text Base64 响应流
    b64_chunks = "".join(base64.b64encode(f).decode() for f in (f1, f2, ft))
    print(f"[1] 捕获分段填充 grpc-web-text ({len(b64_chunks)} chars, 含内部 '='): {b64_chunks[:76]}...")

    recovered = decode_grpc_web_text(b64_chunks)
    assert recovered == raw_stream, "往返字节流不一致"
    frames, trailers = unpack_grpc_web_stream(recovered)
    print(f"[2] 帧解包完成 -> Data 帧: {len(frames)} 个, Trailer (0x80): {trailers}")

    for idx, payload in enumerate(frames, 1):
        tree = blind_decode_protobuf(payload)
        print(f"[3.{idx}] Frame #{idx} ({len(payload)} B) 盲解结果 ->", tree)
    assert blind_decode_protobuf(frames[0])[2]["val"]["nested_msg"][0]["val"] == "BTC-PERP"
    assert blind_decode_protobuf(frames[0])[2]["val"]["nested_msg"][2]["sint_zigzag"] == -185
    print("[4] 验证通过 (PASS)：多帧分段 Base64、嵌套子消息、ZigZag 负数与 Trailer 100% 还原！")
```

### 本地实测输出校验

在终端直接执行 `python3 grpc_web_protocol_lab.py`，完整验证输出如下：

```text
$ python3 grpc_web_protocol_lab.py
[1] 捕获分段填充 grpc-web-text (184 chars, 含内部 '='): AAAAACII6QcQ+/j8+rQzGhYKCEJUQy1QRVJQEQAAAABMB/hAGPECAAAAACEI6gcQ+/j8+rQzGhUK...
[2] 帧解包完成 -> Data 帧: 2 个, Trailer (0x80): {'grpc-status': '0', 'grpc-message': 'OK', 'x-trace-id': 'req-9941a'}
[3.1] Frame #1 (34 B) 盲解结果 -> [{'field': 1, 'wire': 'varint', 'uint': 1001, 'sint_zigzag': -501}, {'field': 2, 'wire': 'varint', 'uint': 1766563200123, 'sint_zigzag': -883281600062}, {'field': 3, 'wire': 'len', 'len': 22, 'val': {'nested_msg': [{'field': 1, 'wire': 'len', 'len': 8, 'val': 'BTC-PERP'}, {'field': 2, 'wire': '64bit', 'double': 98420.75}, {'field': 3, 'wire': 'varint', 'uint': 369, 'sint_zigzag': -185}]}}]
[3.2] Frame #2 (33 B) 盲解结果 -> [{'field': 1, 'wire': 'varint', 'uint': 1002, 'sint_zigzag': 501}, {'field': 2, 'wire': 'varint', 'uint': 1766563200123, 'sint_zigzag': -883281600062}, {'field': 3, 'wire': 'len', 'len': 21, 'val': {'nested_msg': [{'field': 1, 'wire': 'len', 'len': 8, 'val': 'ETH-PERP'}, {'field': 2, 'wire': '64bit', 'double': 3625.5}, {'field': 3, 'wire': 'varint', 'uint': 84, 'sint_zigzag': 42}]}}]
[4] 验证通过 (PASS)：多帧分段 Base64、嵌套子消息、ZigZag 负数与 Trailer 100% 还原！
```

---

## 5. 实战排错与工程化建议

1. **压缩标志位 `0x01` (`Compressed-Flag = 1`) 导致盲解报 `Invalid wire_type`？**
   当 gRPC-Web 5 字节帧头的第 1 个字节为 `0x01`（Data 压缩）或 `0x81`（Trailer 压缩）时，查看响应头 `grpc-encoding`（通常为 `gzip`）。先对帧体执行 `zlib.decompress(body, 16 + zlib.MAX_WBITS)` 解压后，再送入 `blind_decode_protobuf()`。
2. **Packed Repeated 数值数组的识别技巧**：
   在 `proto3` 中，`repeated int32 ids = 5;` 默认采用 **Packed 编码**，即在底层表现为 `wire_type = 2`（Length-delimited 连续拼接多个 Varint，无内部 Tag）。如果盲解器发现某个 `wire_type = 2` 字段既不是合法可打印 UTF-8 字符串，又无法按子消息对齐解析，尝试将其按连续无 Tag 的 Varint 数组或 `float32/float64` 定长数组切分，即可瞬间还原K线序列或坐标点阵！
3. **Python 生产环境轻量库选型**：
   若仅需免 `.proto` 快速读写与改包重放，推荐使用 `blackboxprotobuf`（自动推断 typedef JSON 并支持直接修改重编码）；若已通过本章第 2 节从前端 JS 导出了完整 `.proto`，则使用 `grpcio-tools` (`python -m grpc_tools.protoc`) 生成标准强类型桩代码，配合 `httpx` (`http2=True`) 手工加上 5 字节帧头即可实现万级 QPS 的高并发二进制接口请求。
