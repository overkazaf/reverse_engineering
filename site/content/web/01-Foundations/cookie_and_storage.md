---
title: "Cookie 与 Storage"
date: 2024-04-09
lastmod: 2026-12-24
type: posts
tags: ["Web", "HTTP", "签名验证", "JavaScript", "基础知识", "Hook"]
weight: 10
---

# Cookie 与 Storage

## 概述

Web 应用需要在客户端存储数据，用于维持会话状态（Session）、保存用户偏好或缓存数据。在逆向工程中，这些存储位置往往是寻找 Token、密钥或敏感信息的首选之地。

---

## Cookie

Cookie 是最早的客户端存储机制，主要用于 HTTP 状态管理。

### 1. 结构与属性

一个 Cookie 包含以下关键属性：

- **Name/Value**: 键值对。
- **Domain/Path**: 作用域。
- **Expires/Max-Age**: 有效期。
- **HttpOnly**: **关键属性**。如果设置为 `true`，JS 无法读取（`document.cookie` 读不到），但这不影响抓包。这主要是为了防止 XSS 攻击窃取 Cookie。
- **Secure**: 仅通过 HTTPS 传输。
- **SameSite**: `Strict` / `Lax` / `None`，限制跨站请求携带 Cookie（防止 CSRF）。

### 2. [Reverse Engineering Context] Cookie 逆向

- **Hook Setter**: 如前文所述，Hook `document.cookie` 的 setter 可以定位 JS 是在哪里生成/设置 Cookie 的。
```javascript
var cookie_cache = document.cookie;
Object.defineProperty(document, "cookie", {
get: function () {
return cookie_cache;
},
set: function (val) {
console.log("Setting cookie", val);
cookie_cache = val;
return val;
},
});
```
- **HttpOnly Bypass?**: 如果 Cookie 是 HttpOnly 的，你无法通过 JS Hook 拿到（因为浏览器内核阻止了）。但你可以：
1. 抓包（Burp/Fiddler/Network Panel）。
2. 如果是 Electron 应用，可以尝试调试主进程或使用 Protocol Monitor。

---

## Web Storage (Local / Session)

HTML5 引入的键值对存储，比 Cookie 更大（~5MB），接口更简单。

### 1. LocalStorage vs SessionStorage

- **LocalStorage**: 持久化存储，除非主动删除，否则一直存在。
- **SessionStorage**: 会话级存储，关闭标签页后消失。

### 2. API

- `getItem(key)`
- `setItem(key, value)`
- `removeItem(key)`
- `clear()`

### 3. [Reverse Engineering Context] 监控存储

很多 JWT (JSON Web Token) 存储在 LocalStorage 中。

```javascript
// 简单的 Hook 监控 setItem
const originalSetItem = localStorage.setItem;
localStorage.setItem = function (key, value) {
if (key === "token") {
console.log("[LocalStorage] Token detected:", value);
debugger;
}
return originalSetItem.apply(this, arguments);
};
```

**实战技巧**: 在 DevTools 的 Application 面板可以直接查看和编辑 Storage 数据。

---

## IndexedDB

浏览器内置的非关系型数据库，用于存储大量结构化数据。

### 1. 特点

- 支持事务。
- 支持索引。
- 异步 API。

### 2. 逆向场景

较少用于存储简单的 Token，但在复杂的 Web App（如在线文档、即时通讯、离线应用）以及**现代设备指纹风控 SDK（如数美、同盾、顶象、FingerprintJS Pro）**中，经常会把生成的持久设备指纹 ID（Device Token）、不可导出的 `CryptoKey` 对象或抗清除（Evercookie）备份偷偷藏进 `IndexedDB`，与 `Cookie` / `localStorage` 交叉比对以识别伪造客户端。如果发现应用在 Application 面板的 IndexedDB 里存了很多数据，非常值得重点排查。

---

## 实战演练场：追踪动态加密 Cookie 与 IndexedDB 隐藏指纹密钥

面对复杂的反爬挑战（例如阿里云 WAF 动态生成的 `acw_sc__v2`、瑞数动态 Cookie，或风控 SDK 写入 `IndexedDB` 的隐藏设备凭证），如果只靠肉眼翻 Application 面板，你只能看到“结果”却找不到“生成算法在哪一行”。

下面提供一套可直接存入 **Chrome DevTools -> Sources -> Snippets**（或油猴 `@run-at document-start`）的**全栈客户端存储监控工具箱**，外加一段一键自测靶场代码。

### 第一步：注入客户端全存储监控 Snippet (`storage_radar.js`)

在任意 HTTP/HTTPS 页面的 DevTools Console（或 Snippets）中运行以下脚本：

```javascript
// storage_radar.js —— 一键监控动态加密 Cookie + Web Storage + IndexedDB 指纹落盘
(function () {
  "use strict";

  // 配置你关心的目标关键词与是否自动触发断点
  const CONFIG = {
    cookieTargetKeys: ["acw_sc__v2", "_m_h5_tk", "FSSBBIl1UgzbN7N80T"],
    storageKeywords: ["token", "fp", "device", "sign", "secret", "smid"],
    breakOnCookieMatch: true,
    breakOnIDBWrite: true,
  };

  // ==================== (A) document.cookie 精准条件断点 ====================
  // 关键技巧：必须从 Document.prototype 取出浏览器原生 getter/setter 并转发，
  // 绝不能用普通字符串变量充当假缓存，否则会导致过期时间、path 以及 HTTP 请求自动携带 Cookie 全部失效！
  const nativeCookieDesc =
    Object.getOwnPropertyDescriptor(Document.prototype, "cookie") ||
    Object.getOwnPropertyDescriptor(HTMLDocument.prototype, "cookie");

  if (nativeCookieDesc && nativeCookieDesc.set) {
    Object.defineProperty(document, "cookie", {
      configurable: true,
      enumerable: true,
      get() {
        return nativeCookieDesc.get.call(this);
      },
      set(val) {
        const strVal = String(val);
        console.log("%c[Radar][Cookie.set]", "color:#d97706", strVal);

        // 针对特定动态加密 Cookie (如阿里云 WAF acw_sc__v2) 触发精准条件断点
        if (strVal.includes("acw_sc__v2") || CONFIG.cookieTargetKeys.some((k) => strVal.includes(k))) {
          console.group("%c[Radar 命中!] 捕获目标动态加密 Cookie 生成点", "color:#dc2626;font-weight:bold");
          console.log("Cookie 内容:", strVal);
          console.trace("生成调用栈:");
          console.groupEnd();
          if (CONFIG.breakOnCookieMatch) {
            if (val.includes("acw_sc__v2")) debugger; // 核心条件断点
            else debugger;
          }
        }
        return nativeCookieDesc.set.call(this, val);
      },
    });
  }

  // ==================== (B) Hook Storage.prototype.setItem ====================
  // Hook 原型方法可同时覆盖 localStorage 与 sessionStorage！
  const origSetItem = Storage.prototype.setItem;
  Storage.prototype.setItem = function (key, value) {
    const storeName = this === window.localStorage ? "localStorage" : "sessionStorage";
    const k = String(key);
    const hit = CONFIG.storageKeywords.some((kw) => k.toLowerCase().includes(kw));

    console.log(
      `%c[Radar][${storeName}.setItem] ${k} =`,
      hit ? "color:#dc2626;font-weight:bold" : "color:#2563eb",
      value
    );
    if (hit) {
      console.trace(`[${storeName}] 命中敏感关键字 "${k}" 调用栈:`);
    }
    return Reflect.apply(origSetItem, this, arguments);
  };

  // ==================== (C) Hook IDBObjectStore.prototype.put / add ====================
  // 专抓风控指纹 SDK 将 deviceToken / CryptoKey 偷偷塞进 IndexedDB 的隐蔽行为
  for (const method of ["put", "add"]) {
    const origIDBWrite = IDBObjectStore.prototype[method];
    IDBObjectStore.prototype[method] = function (value, key) {
      const dbName = this.transaction && this.transaction.db ? this.transaction.db.name : "unknown_db";
      const storeName = this.name;

      console.group(
        `%c[Radar][IndexedDB.${method}] 库="${dbName}" 表="${storeName}"`,
        "color:#7c3aed;font-weight:bold"
      );
      console.log("Key:", key !== undefined ? key : "(使用内联 keyPath)");
      console.log("Value (深层对象/CryptoKey):", value);
      console.trace("IndexedDB 写入调用栈:");
      console.groupEnd();

      if (CONFIG.breakOnIDBWrite) {
        debugger; // 断下后沿 Call Stack 向上回溯即可找到指纹采集与加密打包函数！
      }
      return Reflect.apply(origIDBWrite, this, arguments);
    };
  }

  console.log("%c[Storage Radar] Cookie + Storage + IndexedDB 三路监控已激活！", "color:#16a34a;font-weight:bold");
})();
```

### 第二步：在 Console 中运行模拟风控自测脚本

为了立刻体验捕获效果，打开任意 `http://localhost` 或 `https://` 站点（例如在本地运行 `python3 -m http.server 8080` 并打开 `http://localhost:8080`），先执行上面的 `storage_radar.js`，再将下面这段**模拟 WAF + 指纹 SDK 双重写入**的靶场代码粘贴到 Console 执行：

```javascript
// 模拟混淆风控 SDK：计算 acw_sc__v2 动态挑战 Cookie + 往 IndexedDB 藏匿设备指纹密钥
(async function simulateAntiBotSDK() {
  // 1. 模拟阿里云 WAF 挑战题解算后写入 acw_sc__v2
  function solveWafChallenge(arg1) {
    const mask = "3000176000856006061501533003690027800375";
    let out = "";
    for (let i = 0; i < Math.min(arg1.length, mask.length); i++) {
      out += ((parseInt(arg1[i], 16) ^ parseInt(mask[i], 16)) & 0xf).toString(16);
    }
    document.cookie = `acw_sc__v2=${out}; path=/; max-age=3600`;
  }

  // 2. 模拟指纹 SDK 将短期会话标记写入 localStorage，同时将核心私钥与永久设备号藏入 IndexedDB
  function persistDeviceFingerprint() {
    const fpPayload = {
      id: "fp_v4_9a8b7c6d5e4f",
      canvasHash: "e3b0c44298fc1c14",
      hmacSeed: "K9#mP2$vL8@qX5!z",
      createdAt: Date.now(),
    };
    localStorage.setItem("sdk_fp_cache", fpPayload.id);

    const openReq = indexedDB.open("__sec_fingerprint_vault__", 1);
    openReq.onupgradeneeded = () => {
      openReq.result.createObjectStore("device_keys", { keyPath: "id" });
    };
    openReq.onsuccess = () => {
      const db = openReq.result;
      const tx = db.transaction("device_keys", "readwrite");
      tx.objectStore("device_keys").put(fpPayload); // <-- 将被 IDBObjectStore.prototype.put 精准截获！
    };
  }

  solveWafChallenge("5f3a9c1d7e2b480619ab34cd56ef789012345678");
  persistDeviceFingerprint();
})();
```

### 第三步：观察捕获结果与逆向技巧

1. **第一次断停（`acw_sc__v2` 条件断点）**：调用栈上一帧直接指向 `solveWafChallenge`，在右侧 **Scope -> Local** 面板中可一眼拿到输入挑战串 `arg1`、固定置换异或掩码 `mask` 与输出结果 `out`！
2. **Console 高亮告警（`Storage.prototype.setItem`）**：捕获 `localStorage.setItem("sdk_fp_cache", "fp_v4_9a8b7c6d5e4f")` 并打印完整调用栈。
3. **第二次断停（`IDBObjectStore.prototype.put`）**：清晰打印出隐藏库名 `__sec_fingerprint_vault__`、表名 `device_keys` 以及包含 `hmacSeed: "K9#mP2$vL8@qX5!z"` 在内的完整结构化对象！
   - 💡 **进阶提示**：有些高强度 WebCrypto 风控会将**不可导出**（`extractable: false`）的 `CryptoKey` 对象存入 IndexedDB。此时你在 `IDBObjectStore.prototype.put` 抓到它是 `CryptoKey` 类型后，只需顺着调用栈向上找到 `crypto.subtle.generateKey` 或 `crypto.subtle.importKey`，将第三个参数 `extractable` 篡改为 `true`，即可用 `crypto.subtle.exportKey("jwk", key)` 把原始公私钥导出！

---

## 总结

| 存储类型 | 容量 | 生命周期 | JS 可访问性 | 逆向关注点 |
| :----------------- | :--- | :---------- | :-------------- | :------------------- |
| **Cookie** | 4KB | 可设 / 会话 | 取决于 HttpOnly | Session ID, 签名参数 |
| **LocalStorage** | 5MB | 永久 | 是 | JWT Token, 用户配置 |
| **SessionStorage** | 5MB | Tab 关闭 | 是 | 临时状态 |
| **IndexedDB** | 无限 | 永久 | 是 | 大量业务数据 |

**逆向第一步**: F12 -> Application 面板，把这几个地方翻一遍，看看有没有名为 `token`, `auth`, `sign`, `key` 的可疑字段。
