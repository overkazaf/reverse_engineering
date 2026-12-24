---
title: "Hook (挂钩/劫持) 技术"
date: 2024-12-07
lastmod: 2026-12-24
type: posts
tags: ["Web", "Native层", "代理池", "加密分析", "Hook", "调试"]
weight: 10
---

# Hook (挂钩/劫持) 技术

掌握 JavaScript Hook 技术，拦截和修改函数调用，无需破解即可获取关键数据。

---

## 配方信息

| 项目 | 说明 |
| ------------ | ------------------------------------------ |
| **难度** | ⭐⭐ (初级-中级) |
| **预计时间** | 30 分钟 - 2 小时 |
| **所需工具** | Chrome DevTools, Tampermonkey (可选) |
| **适用场景** | 函数拦截、参数监控、返回值修改、反调试绕过 |

---

## 📚 前置知识

在开始本配方之前，建议先掌握以下内容：

| 知识领域 | 重要程度 | 参考资料 |
|----------|---------|---------|
| JavaScript 基础 | 必需 | [JavaScript 基础](../01-Foundations/javascript_basics.md) |
| JavaScript 执行机制 | 推荐 | [JavaScript 执行机制](../01-Foundations/javascript_execution_mechanism.md) |
| DOM 与 BOM | 推荐 | [DOM 与 BOM](../01-Foundations/dom_and_bom.md) |
| Chrome DevTools | 推荐 | [浏览器开发者工具](../02-Tooling/browser_devtools.md) |

> 💡 **提示**: Hook 技术是 Web 逆向的**核心技能**，建议深入理解 JavaScript 的原型链和 `this` 绑定机制，这对编写高级 Hook 代码至关重要。

---

## 学习目标

完成本配方后，你将能够：

- ✅ 理解 Hook 技术的核心原理
- ✅ 使用覆盖法 Hook 全局函数
- ✅ 使用 Object.defineProperty Hook 属性
- ✅ 使用 Proxy 实现深度拦截
- ✅ Hook 常见 Web API (fetch, XHR, crypto)
- ✅ 编写防检测的 Hook 代码

---

## 思考时刻

在开始学习 Hook 技术之前，先思考几个问题：

1. **你打过电话窃听的比喻吗？** Hook 技术和电话窃听有什么相似之处？
2. **如果函数是一个黑盒**，你无法看到它的源码，怎么知道它在做什么？
3. **修改函数会破坏原有功能吗？** 如何在不影响业务的前提下"偷听"？
4. **实际场景：** 一个网站的登录接口发送了加密密码，你如何在不破解加密算法的情况下，拿到加密前的明文？

这些问题的答案，就是 Hook 技术的精髓。

---

## 核心概念

Hook（挂钩/劫持）技术是 JS 逆向的灵魂。核心思想是：**修改原函数的定义，插入我们的逻辑，再执行原函数**。这允许我们像中间人一样，在不破坏业务逻辑的前提下，查看和修改参数、返回值。

**Hook 的本质**:

```
原流程: 调用者 → 函数 → 返回值
Hook后: 调用者 → 我们的代码 → 原函数 → 我们的代码 → 返回值
```

---

## 1. 基础 Hook (覆盖法)

最简单粗暴的方法，直接把函数覆盖掉。

### 示例: Hook `alert`

```javascript
let _alert = window.alert; // 1. 保存原函数
window.alert = function (msg) {
// 2. 覆盖为新函数
console.log("[Hook] Alert called with:", msg); // 3. 插入逻辑
debugger; // 方便调试断下
return _alert.apply(this, arguments); // 4. 调用（劫持）原函数
};
// 5. 伪装 toString (可选，防止被检测)
window.alert.toString = function () {
return "function alert() { [native code] }";
};
```

---

## 2. Object.defineProperty (属性 Hook)

当某些变量是直接赋值而不是函数调用时（例如 `document.cookie = "xxx"`），我们需要 Hook 属性。

### 示例: Hook `cookie`

```javascript
(function () {
let cookieCache = document.cookie;
Object.defineProperty(document, "cookie", {
get: function () {
return cookieCache;
},
set: function (val) {
console.log("[Hook] Setting cookie:", val);
if (val.includes("token")) {
debugger;
}
cookieCache = val; // 实际上这里应该调用原生的 setter，比较复杂，通常用 Proxy 代替
return val;
},
});
})();
```

---

## 3. ES6 Proxy (代理 Hook)

Proxy 是最强大的 Hook 方式，它可以代理整个对象的所有操作（读、写、函数调用、遍历等）。

### 示例: 代理全局对象 window

```javascript
window = new Proxy(window, {
get: function (target, prop, receiver) {
if (prop === "v_account") {
console.log("[Hook] Reading v_account");
}
return Reflect.get(target, prop, receiver);
},
set: function (target, prop, value, receiver) {
if (prop === "v_account") {
console.log("[Hook] Setting v_account =", value);
debugger;
}
return Reflect.set(target, prop, value, receiver);
},
});
```

_注意：直接代理 window 可能会比较卡，且容易被检测。通常只代理特定的配置对象。_

---

## 4. 常见 Hook 点

记住这些“交通要道”，90% 的加密参数都会经过这里：

1. **JSON.stringify**: 无论什么加密参数，最后往往都要转成 JSON 发给服务器。
2. **JSON.parse**: 服务器返回的加密数据，解密后往往要转成 JSON 对象。
3. **String.prototype.split / slice**: 字符串操作函数。
4. **XMLHttpRequest.prototype.open / send**: 网络请求入口。
5. **Headers.prototype.append / set & window.fetch**: Fetch API 添加签名请求头时。

---

## 5. 隐身 Hook 进阶：彻底绕过 `Function.prototype.toString` 与原型链自校验

初级教程中常见的 `fn.toString = () => "function xxx() { [native code] }"` 在现代反爬风控（如瑞数、Akamai、阿里系防护）面前**一触即溃**，因为风控脚本会执行以下多重校验：

1. **跨原型直调检测**：`Function.prototype.toString.call(window.fetch)` —— 直接绕过挂在函数实例上的自有 `.toString` 属性！
2. **自有属性枚举检测**：`Object.prototype.hasOwnProperty.call(window.fetch, "toString")` —— 原生函数自身**不应该**拥有 `toString` 属性（它继承自 `Function.prototype`）。
3. **套娃自检**：`Function.prototype.toString.toString()` —— 检查 `toString` 本身是否被篡改。
4. **函数元属性校验**：检查 `fn.name`、`fn.length` 的属性描述符（原生为 `{ writable: false, enumerable: false, configurable: true }`），以及内置方法（如 `JSON.stringify`、`window.fetch`）**不存在**自有 `prototype` 属性（`hasOwnProperty("prototype") === false`）。

### 生产级隐身 Hook 工具：`makeStealthHook`

下面的通用工具使用闭包私有的 `WeakMap` 集中接管 `Function.prototype.toString`（包括对 `toString` 自身的伪装），并严格还原 `name`、`length`、`prototype` 与原型链：

```javascript
const StealthHook = (() => {
  const nativeToString = Function.prototype.toString;
  const spoofedFns = new WeakMap();

  function markAsNative(fn, nativeName) {
    spoofedFns.set(fn, `function ${nativeName}() { [native code] }`);
    return fn;
  }

  // 使用对象方法简写语法创建无自身 .prototype 属性的函数
  const patchedToString = {
    toString() {
      if (typeof this === "function" && spoofedFns.has(this)) {
        return spoofedFns.get(this);
      }
      return Reflect.apply(nativeToString, this, arguments);
    },
  }.toString;

  Object.defineProperties(patchedToString, {
    name: { value: "toString", writable: false, enumerable: false, configurable: true },
    length: { value: 0, writable: false, enumerable: false, configurable: true },
  });
  // 让 Function.prototype.toString.toString() 同样返回 [native code]
  markAsNative(patchedToString, "toString");

  Object.defineProperty(Function.prototype, "toString", {
    value: patchedToString,
    writable: true,
    enumerable: false,
    configurable: true,
  });

  /**
   * 隐身 Hook 任意对象上的方法或构造函数
   * @param {object} targetObj 目标宿主对象，如 window, JSON, Headers.prototype
   * @param {string|symbol} propName 属性名，如 "fetch", "stringify"
   * @param {Function} wrapperFactory (originalFn, args, newTarget) => any
   * @returns {Function} 调用即可无痕卸载 Hook 的还原函数
   */
  function makeStealthHook(targetObj, propName, wrapperFactory) {
    const desc = Object.getOwnPropertyDescriptor(targetObj, propName);
    if (!desc || typeof desc.value !== "function") {
      throw new TypeError(`[StealthHook] ${String(propName)} 不是可 Hook 的函数数据属性`);
    }

    const originalFn = desc.value;
    const origName = originalFn.name || String(propName);
    const origLength = originalFn.length;
    const hasOwnProto = Object.prototype.hasOwnProperty.call(originalFn, "prototype");

    let stealthFn;
    if (hasOwnProto) {
      // 针对 XMLHttpRequest / WebSocket 等构造函数，保留 prototype 与 new.target 支持
      stealthFn = function (...args) {
        return wrapperFactory.call(this, originalFn, args, new.target);
      };
      const protoDesc = Object.getOwnPropertyDescriptor(originalFn, "prototype");
      if (protoDesc) {
        Object.defineProperty(stealthFn, "prototype", protoDesc);
      }
    } else {
      // 针对 fetch / JSON.stringify 等内置方法，使用简写方法避免产生多余的 .prototype
      stealthFn = {
        [origName](...args) {
          return wrapperFactory.call(this, originalFn, args, undefined);
        },
      }[origName];
    }

    // 还原原生 name、length 描述符与原型链
    Object.defineProperties(stealthFn, {
      name: { value: origName, writable: false, enumerable: false, configurable: true },
      length: { value: origLength, writable: false, enumerable: false, configurable: true },
    });
    Object.setPrototypeOf(stealthFn, Object.getPrototypeOf(originalFn));
    markAsNative(stealthFn, origName);

    Object.defineProperty(targetObj, propName, {
      ...desc,
      value: stealthFn,
    });

    return () => Object.defineProperty(targetObj, propName, desc);
  }

  return { makeStealthHook, markAsNative };
})();

// ===== 验证隐身效果 =====
StealthHook.makeStealthHook(JSON, "stringify", function (orig, args) {
  console.log("[StealthHook] JSON.stringify 捕获明文对象:", args[0]);
  return Reflect.apply(orig, this, args);
});

console.log(Function.prototype.toString.call(JSON.stringify)); // "function stringify() { [native code] }"
console.log(Function.prototype.toString.toString());           // "function toString() { [native code] }"
console.log(Object.hasOwn(JSON.stringify, "toString"));        // false
console.log(Object.hasOwn(JSON.stringify, "prototype"));       // false
console.log(JSON.stringify.name, JSON.stringify.length);       // "stringify" 3
```

---

## 6. 补环境神器：基于 ES6 `Proxy` 的全自动环境代理吐日志器 (`watchEnv`)

当你将扣出来的混淆加密 JS 放到 **Node.js 本地执行（补环境）** 时，最头疼的问题是：混淆代码默默读取了 `window.navigator.webdriver`、`document.createElement("canvas").getContext` 或 `screen.availWidth`，一旦读到 `undefined` 就会走入假分支产出错误签名（甚至不报错！）。

使用下面的 `watchEnv` 递归代理器包裹 `window`、`document`、`navigator`，即可全自动打印混淆脚本对宿主环境的每一次 **`GET` / `SET` / `CALL` (`apply`) / `NEW` (`construct`)**，并对缺失属性高亮告警：

```javascript
// watch_env.js —— Node.js 补环境全自动吐日志代理器 (直接 node watch_env.js 可运行验证)
function createEnvWatcher(options = {}) {
  const { log = console.log } = options;
  const rawToProxy = new WeakMap();
  const proxyToRaw = new WeakMap();
  const ignoredProps = new Set([Symbol.toPrimitive, Symbol.toStringTag, "valueOf", "inspect"]);

  const unwrap = (v) => (proxyToRaw.has(v) ? proxyToRaw.get(v) : v);

  function formatVal(v) {
    if (v === undefined) return "undefined";
    if (v === null) return "null";
    if (typeof v === "function") return `[Function ${v.name || "anonymous"}]`;
    if (typeof v === "symbol") return v.toString();
    try {
      const s = JSON.stringify(v);
      return s && s.length > 70 ? s.slice(0, 67) + "..." : s;
    } catch {
      return Object.prototype.toString.call(v);
    }
  }

  function watchEnv(target, pathName) {
    if (target === null || (typeof target !== "object" && typeof target !== "function")) {
      return target;
    }
    if (proxyToRaw.has(target)) return target;
    if (rawToProxy.has(target)) return rawToProxy.get(target);

    const proxy = new Proxy(target, {
      get(obj, prop) {
        const val = Reflect.get(obj, prop, obj);
        if (!ignoredProps.has(prop)) {
          const key = typeof prop === "symbol" ? prop.toString() : String(prop);
          const status = val === undefined ? "undefined ⚠️ [缺失环境!]" : `${typeof val} (${formatVal(val)})`;
          log(`[ENV][GET]  ${pathName}.${key} -> ${status}`);
        }
        // 遵守 ES6 Proxy 不变量：不可配置且只读的数据属性必须返回原始值
        const desc = Reflect.getOwnPropertyDescriptor(obj, prop);
        if (desc && !desc.configurable && !desc.writable && "value" in desc) {
          return val;
        }
        const nextPath = `${pathName}.${typeof prop === "symbol" ? prop.toString() : String(prop)}`;
        return watchEnv(val, nextPath);
      },

      set(obj, prop, value) {
        const key = typeof prop === "symbol" ? prop.toString() : String(prop);
        const rawVal = unwrap(value);
        log(`[ENV][SET]  ${pathName}.${key} = ${formatVal(rawVal)}`);
        return Reflect.set(obj, prop, rawVal, obj);
      },

      apply(fn, thisArg, argList) {
        const rawArgs = argList.map(unwrap);
        log(`[ENV][CALL] ${pathName}(${rawArgs.map(formatVal).join(", ")})`);
        const result = Reflect.apply(fn, unwrap(thisArg), rawArgs);
        return watchEnv(result, `${pathName}()`);
      },

      construct(fn, argList, newTarget) {
        const rawArgs = argList.map(unwrap);
        log(`[ENV][NEW]  new ${pathName}(${rawArgs.map(formatVal).join(", ")})`);
        const instance = Reflect.construct(fn, rawArgs, unwrap(newTarget));
        return watchEnv(instance, `(${pathName}#instance)`);
      },
    });

    rawToProxy.set(target, proxy);
    proxyToRaw.set(proxy, target);
    return proxy;
  }

  return { watchEnv, unwrap };
}

// ===== Node.js 补环境实战用法演示 =====
const { watchEnv } = createEnvWatcher();

function MockXMLHttpRequest() {
  this.readyState = 0;
}
MockXMLHttpRequest.prototype.open = function (method, url) {
  this.method = method;
  this.url = url;
};

const window = watchEnv(
  {
    navigator: {
      userAgent: "Mozilla/5.0 (Windows NT 10.0; Win64; x64) Chrome/131.0.0.0",
      language: "zh-CN",
    },
    document: {
      cookie: "session_id=init_001",
      createElement(tag) {
        return { tagName: String(tag).toUpperCase(), style: {} };
      },
    },
    XMLHttpRequest: MockXMLHttpRequest,
  },
  "window"
);
const document = window.document;
const navigator = window.navigator;

// 模拟一段混淆签名脚本在 Node.js 中的环境探测与调用：
const ua = navigator.userAgent;
const plugins = navigator.plugins; // <-- 自动揪出缺失的 plugins！
const canvas = document.createElement("canvas");
const ctx = canvas.getContext;     // <-- 自动揪出缺失的 canvas.getContext！
const xhr = new window.XMLHttpRequest();
xhr.open("POST", "/gw/h5/sign");
window._encrypted_token = "9f8e7d6c5b";
```

运行 `node watch_env.js` 后，你将看到清晰的链路日志，凡是标有 `⚠️ [缺失环境!]` 的属性就是你需要按真实浏览器返回值补齐的指纹点。

---

## 实战演练场：动手定位混淆代码中的 `_m_h5_tk` Cookie 与 `X-Sign` 请求头

光看原理不够，下面我们用**一个 45 行的自包含靶场页面**模拟真实电商 H5 接口的签名注入过程，并用一段全自动 Hook 脚本**精准断在生成加密参数的源码行**！

### 第一步：保存并启动本地靶场 `cookie_header_hook_lab.html`

将以下内容保存为 `cookie_header_hook_lab.html`，并在同目录运行 `python3 -m http.server 8080`，然后用 Chrome 访问 `http://localhost:8080/cookie_header_hook_lab.html`（注意：`file://` 协议下现代浏览器默认禁止读写 `document.cookie`，请务必通过 `http://localhost` 打开）：

```html
<!DOCTYPE html>
<html lang="zh-CN">
<head>
  <meta charset="UTF-8" />
  <title>Hook 实战靶场：捕获 _m_h5_tk 与 X-Sign</title>
</head>
<body>
  <h2>Hook 实战靶场</h2>
  <button id="btn-pay">发起加密订单请求</button>
  <pre id="out">等待点击...</pre>
  <script>
    // 模拟多层混淆闭包内的核心签名器
    (function (_0x9a, _0x3f) {
      function _0x4e21(str) {
        let h = 0x811c9dc5;
        for (let i = 0; i < str.length; i++) {
          h ^= str.charCodeAt(i);
          h = Math.imul(h, 0x01000193) >>> 0;
        }
        return h.toString(16).padStart(8, "0");
      }
      function _0x7c19(api, bodyObj) {
        const ts = Date.now();
        const seed = _0x4e21(navigator.userAgent + "|" + ts);
        // [目标点 1] 动态种下防重放令牌 Cookie: _m_h5_tk
        document.cookie = "_m_h5_tk=" + seed + "_" + ts + "; path=/";
        // [目标点 2] 计算请求体签名并写入 Fetch 请求头: X-Sign
        const raw = seed + "&" + ts + "&" + api + "&" + JSON.stringify(bodyObj);
        const sign = _0x4e21(raw) + _0x4e21(raw.split("").reverse().join(""));
        const hdrs = new Headers({ "Content-Type": "application/json" });
        hdrs.set("X-Sign", sign);
        return fetch(api + "?t=" + ts, {
          method: "POST",
          headers: hdrs,
          body: JSON.stringify(bodyObj),
        });
      }
      document.getElementById("btn-pay").addEventListener("click", async () => {
        const res = await _0x7c19("/api/v2/order/submit", { skuId: "9981", count: 1 }).catch((e) => e);
        document.getElementById("out").textContent = "请求已发出，请查看 Console 与 Sources 断点调用栈！ status=" + (res.status || res);
      });
    })(window, document);
  </script>
</body>
</html>
```

### 第二步：注入 Tampermonkey / Console 精准捕获脚本

打开 Chrome DevTools (`F12`) -> **Console** 面板（或在 Tampermonkey 中设置 `@run-at document-start`），粘贴回车注入以下捕获脚本，然后点击页面上的 **「发起加密订单请求」** 按钮：

```javascript
// ==UserScript==
// @name         Capture _m_h5_tk & X-Sign Lab Hook
// @match        http://localhost:8080/*
// @run-at       document-start
// @grant        none
// ==/UserScript==
(function () {
  "use strict";

  // 1. 从原型链底层提取原生 Cookie 访问器（避免假缓存破坏浏览器真实 Cookie 存储！）
  const cookieDesc =
    Object.getOwnPropertyDescriptor(Document.prototype, "cookie") ||
    Object.getOwnPropertyDescriptor(HTMLDocument.prototype, "cookie");

  if (cookieDesc && cookieDesc.set) {
    Object.defineProperty(document, "cookie", {
      configurable: true,
      enumerable: true,
      get() {
        return cookieDesc.get.call(this);
      },
      set(val) {
        if (String(val).includes("_m_h5_tk")) {
          console.group("%c[Hook 命中] 捕获 _m_h5_tk Cookie 写入!", "color:#16a34a;font-weight:bold");
          console.log("写入值:", val);
          console.trace("调用栈定位:");
          console.groupEnd();
          debugger; // <-- 断下后在右侧 Call Stack 点击上一帧，直接跳到 _0x7c19 源码行！
        }
        return cookieDesc.set.call(this, val);
      },
    });
  }

  // 2. 同时拦截 Headers.prototype.set / append 与 fetch 直传对象形式的 X-Sign
  function checkHeader(name, value, source) {
    if (String(name).toLowerCase() === "x-sign") {
      console.group(`%c[Hook 命中] 捕获 X-Sign 请求头 (${source})!`, "color:#2563eb;font-weight:bold");
      console.log("X-Sign =", value);
      console.trace("调用栈定位:");
      console.groupEnd();
      debugger; // <-- 一步回溯到 sign 拼接明文 raw 的下一行！
    }
  }

  // 拦截 new Headers({ "X-Sign": "..." }) 以及 hdrs.set("X-Sign", ...) / hdrs.append(...)
  for (const method of ["set", "append"]) {
    const orig = Headers.prototype[method];
    Headers.prototype[method] = function (name, value) {
      checkHeader(name, value, `Headers.prototype.${method}`);
      return Reflect.apply(orig, this, arguments);
    };
  }

  // 拦截 fetch(url, { headers: { "X-Sign": "..." } }) 纯对象传参形式
  const origFetch = window.fetch;
  window.fetch = function (input, init) {
    const rawHeaders = init && init.headers;
    if (rawHeaders && !(rawHeaders instanceof Headers)) {
      const entries = Array.isArray(rawHeaders) ? rawHeaders : Object.entries(rawHeaders);
      for (const [k, v] of entries) {
        checkHeader(k, v, "window.fetch(init.headers)");
      }
    }
    return Reflect.apply(origFetch, this, arguments);
  };

  console.log("[Lab] _m_h5_tk & X-Sign 双路 Hook 已就绪！");
})();
```

### 第三步：实战验证清单

1. 点击按钮后，浏览器首先在第一个 `debugger;` 暂停 —— 查看 DevTools 右侧 **Call Stack（调用栈）**，点击调用栈中的 `_0x7c19 (cookie_header_hook_lab.html:26)`，你会直接看到 `document.cookie = "_m_h5_tk=" + seed + "_" + ts` 以及局部变量 `seed` 的生成过程。
2. 按 `F8`（Resume script execution）继续运行，浏览器立即在第二个 `debugger;` 暂停 —— 点击 Call Stack 上一帧（第 31 行 `hdrs.set("X-Sign", sign)`），在 **Scope -> Local** 面板中即可直接读出尚未哈希的签名原文 `raw`（格式为 `seed&ts&api&body`）！

---

## 总结

Hook 的本质是 **AOP (面向切面编程)**。在逆向中，它是我们切入黑盒系统的主要手段。时刻记得：Hook 代码要尽可能早地注入（注入时机在业务脚本加载之前最佳，如使用油猴脚本 `@run-at document-start` 或 Chrome DevTools Local Overrides），并善用 `WeakMap` 伪装 `Function.prototype.toString` 以规避自校验检测。
