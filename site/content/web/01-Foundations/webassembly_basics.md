---
title: "WebAssembly 基础"
date: 2024-07-27
lastmod: 2026-12-24
type: posts
tags: ["Web", "HTTP", "Ghidra", "WebAssembly", "JavaScript", "加密分析"]
weight: 10
---

# WebAssembly 基础

## 概述

WebAssembly (Wasm) 是一种二进制指令格式，允许在 Web 上运行高性能代码（如 C/C++/Rust 编译而来）。随着越来越多的核心算法（加密、解码、复杂逻辑）被迁移到 Wasm，逆向 Wasm 已成为现代 Web 逆向的必备技能。

---

## Wasm 是什么？

### 1. 核心特性

- **二进制格式 (`.wasm`)**: 紧凑，加载快，但不可读。
- **文本格式 (`.wat`)**: Wasm 的汇编形式，S-expression 风格，可读性尚可。
- **线性内存 (Linear Memory)**: Wasm 只能访问一块连续的 ArrayBuffer，通过下标读写。
- **栈式虚拟机**: 指令基于操作数栈，例如 `i32.add` 会从栈顶弹出两个数，相加后结果压栈。

### 2. JS 与 Wasm 互操作

Wasm 模块需要 JS 来加载和实例化。

```javascript
// 这里可以 Hook !
WebAssembly.instantiate(buffer, imports).then((results) => {
// results.instance.exports 包含 Wasm 导出的函数
});
```

---

## Wasm 逆向流程

### 1. 获取 Wasm 文件

通常在 Network 面板可以看到 `.wasm` 文件的请求。

- _注意_: 有些站点会将 Wasm 二进制数据硬编码在 JS 字符串或 ArrayBuffer 中，然后动态加载。可以通过 Hook `WebAssembly.instantiate` 来捕获 buffer。

### 2. 静态分析 (Disassembly / Decompilation)

拿到 `.wasm` 文件后，需要将其还原为可读代码。

- **wasm2wat (WABT 工具包)**: 转换为 `.wat` 汇编。
```lisp
(func $add (param $p0 i32) (param $p1 i32) (result i32)
local.get $p0
local.get $p1
i32.add)
```
- **Decompilers (反编译器)**: 尝试还原为类 C 代码（伪代码）。
- **JEB Decompiler**: 商业软件，反编译效果较好。
- **Ghidra**: 需要安装 Wasm 插件。
- **wasm-decompile**: WABT 自带，输出类似 C 的伪代码。

### 3. 动态调试

Chrome DevTools 已经很好地支持 Wasm 调试。

1. Sources 面板 -> 找到 `wasm` 文件（通常在 `wasm://` 协议下）。
2. 点击代码行号下断点。
3. 单步调试，观察 Stack（栈）和 Memory（内存）的变化。

---

## 关键逆向技巧

### 1. 寻找导出函数 (Exports)

Wasm 模块通常会导出一个入口函数给 JS 调用（如 `encrypt`, `hash`）。这是我们分析的起点。

### 2. 分析导入函数 (Imports)

Wasm 经常需要调用 JS 函数（因为 Wasm 不能直接操作 DOM 或发送网络请求）。

- 查看 Imports 列表，如果发现导入了 `console.log` 或者网络相关的 JS 函数，可以在这些 JS 函数上 Hook，从而窥探 Wasm 内部状态。

### 3. 内存视图

Wasm 的内存是一个 `WebAssembly.Memory` 对象，本质上是 JS 的 `ArrayBuffer`。

- 任何时候，你都可以通过 JS 读取这块内存：
```javascript
let mem = instance.exports.memory;
let view = new Uint8Array(mem.buffer);
console.log(view.slice(0, 100)); // 查看前100字节
```
- 如果 Wasm 在进行加密操作，密钥往往就在这块内存里。

---

## 实战演练场：亲手编译、反汇编并动态调试一个 Wasm 签名模块

下面我们构建一个**完全自包含的 Wasm 签名逆向靶场**：该模块将一段 8 字节私有 XOR 密钥硬编码在线性内存起始位置，导出 `sign_buffer(ptr, len)` 对输入报文执行 **XOR 密钥混淆 + FNV-1a 32 位哈希**，并在每轮循环回调导入函数 `env.on_hash_step`。

即使你本地没有安装任何 C/Rust/WABT 编译环境，也可以直接用 Node.js 或浏览器 Console 运行下方的预编译字节码脚本完成全流程实战！

### 1. 目标模块源码 (`sign_module.wat`)

先看对应的 28 行 WebAssembly Text (`.wat`) 汇编结构（也是你用 `wasm2wat` 反汇编真实目标后看到的形态）：

```wat
(module
  (import "env" "on_hash_step" (func $on_hash_step (param i32 i32)))
  (memory (export "memory") 1)
  ;; 偏移 0x00 处硬编码 8 字节私有 XOR 密钥: "R3vK3y!9"
  (data (i32.const 0) "R3vK3y!9")

  (func (export "sign_buffer") (param $ptr i32) (param $len i32) (result i32)
    (local $i i32)
    (local $hash i32)
    (local.set $hash (i32.const -2128831035)) ;; 0x811c9dc5 (FNV-1a offset basis)
    (local.set $i (i32.const 0))
    (block $exit
      (loop $loop
        (br_if $exit (i32.ge_u (local.get $i) (local.get $len)))
        ;; mixed = mem[ptr + i] ^ mem[i & 7]
        ;; hash  = (hash ^ mixed) * 16777619 (0x01000193, FNV-1a prime)
        (local.set $hash
          (i32.mul
            (i32.xor
              (local.get $hash)
              (i32.xor
                (i32.load8_u (i32.add (local.get $ptr) (local.get $i)))
                (i32.load8_u (i32.and (local.get $i) (i32.const 7)))))
            (i32.const 16777619)))
        (call $on_hash_step (local.get $i) (local.get $hash))
        (local.set $i (i32.add (local.get $i) (i32.const 1)))
        (br $loop)))
    (local.get $hash)))
```

### 2. 使用 WABT (`wat2wasm` / `wasm2wat`) 编译与反汇编

如果你安装了 [WABT (WebAssembly Binary Toolkit)](https://github.com/WebAssembly/wabt)（macOS 可执行 `brew install wabt`，Ubuntu/Debian 可执行 `sudo apt-get install wabt`），可在终端双向验证：

```bash
# 1. 正向编译：将 .wat 汇编为 173 字节的二进制 sign_module.wasm
wat2wasm sign_module.wat -o sign_module.wasm

# 2. 逆向静态分析：查看段结构、导入/导出表与数据段偏移
wasm-objdump -xh sign_module.wasm

# 3. 反汇编还原为可读的 .wat（加 --generate-names 自动生成可读符号名）
wasm2wat --generate-names sign_module.wasm -o disassembled.wat

# 4. 反编译为类 C 伪代码，快速定位 FNV 魔数 0x811c9dc5 与 16777619
wasm-decompile sign_module.wasm -o decompiled.dcmp
```

### 3. 零依赖全自动动态逆向脚本 (`wasm_lab.js`)

将以下代码保存为 `wasm_lab.js`，直接执行 `node wasm_lab.js`（或整段粘贴到任意网页的 Chrome DevTools Console 中）。脚本演示了如何在**不读源码**的前提下，通过 **Hook `WebAssembly.instantiate` + 劫持 `imports.env` + 扫描线性内存 (`WebAssembly.Memory`)** 抠出密钥并用纯 JS 100% 还原算法：

```javascript
// wasm_lab.js —— 零外部编译器依赖，直接运行: node wasm_lab.js
(async () => {
  // 1. 预编译好的 sign_module.wasm 二进制字节码 (共 173 字节)
  const WASM_BYTES = new Uint8Array([
    0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00, 0x01, 0x0c, 0x02, 0x60,
    0x02, 0x7f, 0x7f, 0x00, 0x60, 0x02, 0x7f, 0x7f, 0x01, 0x7f, 0x02, 0x14,
    0x01, 0x03, 0x65, 0x6e, 0x76, 0x0c, 0x6f, 0x6e, 0x5f, 0x68, 0x61, 0x73,
    0x68, 0x5f, 0x73, 0x74, 0x65, 0x70, 0x00, 0x00, 0x03, 0x02, 0x01, 0x01,
    0x05, 0x03, 0x01, 0x00, 0x01, 0x07, 0x18, 0x02, 0x06, 0x6d, 0x65, 0x6d,
    0x6f, 0x72, 0x79, 0x02, 0x00, 0x0b, 0x73, 0x69, 0x67, 0x6e, 0x5f, 0x62,
    0x75, 0x66, 0x66, 0x65, 0x72, 0x00, 0x01, 0x0a, 0x4c, 0x01, 0x4a, 0x01,
    0x02, 0x7f, 0x41, 0xc5, 0xbb, 0xf2, 0x88, 0x78, 0x21, 0x03, 0x41, 0x00,
    0x21, 0x02, 0x02, 0x40, 0x03, 0x40, 0x20, 0x02, 0x20, 0x01, 0x4f, 0x0d,
    0x01, 0x20, 0x03, 0x20, 0x00, 0x20, 0x02, 0x6a, 0x2d, 0x00, 0x00, 0x20,
    0x02, 0x41, 0x07, 0x71, 0x2d, 0x00, 0x00, 0x73, 0x73, 0x41, 0x93, 0x83,
    0x80, 0x08, 0x6c, 0x21, 0x03, 0x20, 0x02, 0x20, 0x03, 0x10, 0x00, 0x20,
    0x02, 0x41, 0x01, 0x6a, 0x21, 0x02, 0x0c, 0x00, 0x0b, 0x0b, 0x20, 0x03,
    0x0b, 0x0b, 0x0e, 0x01, 0x00, 0x41, 0x00, 0x0b, 0x08, 0x52, 0x33, 0x76,
    0x4b, 0x33, 0x79, 0x21, 0x39,
  ]);

  // ==================== [逆向者注入区] Hook WebAssembly.instantiate ====================
  const origInstantiate = WebAssembly.instantiate;
  WebAssembly.instantiate = async function (bufferSource, importObject = {}) {
    console.log(`[WasmHook] 捕获模块加载, 字节长度 = ${bufferSource.byteLength}`);

    // (A) 自动包装 imports.env 下的所有导入函数，窥探 Wasm 内部每轮计算状态
    if (importObject.env) {
      for (const [fnName, origFn] of Object.entries(importObject.env)) {
        if (typeof origFn === "function") {
          importObject.env[fnName] = function (...args) {
            if (args[0] < 3 || args[0] === 22) {
              console.log(
                `  [ImportHook] env.${fnName}(round=${args[0]}, state=0x${(args[1] >>> 0).toString(16).padStart(8, "0")})`
              );
            }
            return Reflect.apply(origFn, this, args);
          };
        }
      }
    }

    const result = await Reflect.apply(origInstantiate, this, [bufferSource, importObject]);
    const inst = result.instance || result;

    // (B) 实例化完成后立即扫描导出的线性内存 (偏移 0x00..0x10)，提取静态 Data 段硬编码密钥
    if (inst.exports && inst.exports.memory) {
      const headerView = new Uint8Array(inst.exports.memory.buffer, 0, 16);
      const asciiPreview = new TextDecoder().decode(headerView.subarray(0, 8));
      console.log("[MemoryDump] 线性内存 [0x00..0x08] 发现可疑静态常量:", asciiPreview, headerView.subarray(0, 8));
    }

    // (C) 包装导出签名函数 sign_buffer(ptr, len)，实时 Dump 入参缓冲区明文
    if (inst.exports && typeof inst.exports.sign_buffer === "function") {
      const rawExports = inst.exports;
      // 注意：原生 inst.exports 是冻结对象 (Object.isFrozen === true)，需展开浅拷贝后再覆写属性
      const wrappedExports = { ...rawExports };
      wrappedExports.sign_buffer = function (ptr, len) {
        const inputBytes = new Uint8Array(rawExports.memory.buffer, ptr, len);
        console.log(`[ExportHook] sign_buffer(ptr=${ptr}, len=${len}) 输入明文:`, new TextDecoder().decode(inputBytes));
        const ret = rawExports.sign_buffer(ptr, len) >>> 0;
        console.log(`[ExportHook] sign_buffer 返回 32 位无符号签名: 0x${ret.toString(16).padStart(8, "0")}`);
        return ret;
      };
      Object.defineProperty(inst, "exports", { value: wrappedExports, configurable: true });
    }
    return result;
  };

  // ==================== [目标业务执行区] 加载并调用 Wasm ====================
  const { instance } = await WebAssembly.instantiate(WASM_BYTES, {
    env: {
      on_hash_step(_idx, _state) {
        /* 原始业务里的空回调或埋点函数 */
      },
    },
  });

  const payloadStr = "uid=10086&ts=1735000000";
  const payloadBytes = new TextEncoder().encode(payloadStr);
  const inputPtr = 256; // 将待签名报文写入线性内存偏移 0x100 (256) 处
  new Uint8Array(instance.exports.memory.buffer, inputPtr, payloadBytes.length).set(payloadBytes);

  const wasmSig = instance.exports.sign_buffer(inputPtr, payloadBytes.length) >>> 0;

  // ==================== [算法还原验证] 纯 JS 复现 FNV-1a + XOR ====================
  const dumpedKey = new Uint8Array(instance.exports.memory.buffer, 0, 8); // 从内存抠出的 "R3vK3y!9"
  function pureJsSign(bytes, xorKey) {
    let hash = 0x811c9dc5;
    for (let i = 0; i < bytes.length; i++) {
      const mixed = bytes[i] ^ xorKey[i & 7];
      hash = Math.imul(hash ^ mixed, 0x01000193) >>> 0;
    }
    return hash;
  }

  const jsSig = pureJsSign(payloadBytes, dumpedKey);
  console.log(
    `\n[算法还原校验] Wasm = 0x${wasmSig.toString(16).padStart(8, "0")} | PureJS = 0x${jsSig.toString(16).padStart(8, "0")} | 完全一致: ${wasmSig === jsSig}`
  );
})();
```

### 4. 分步动态调试练习清单

1. **本地一键验证**：终端运行 `node wasm_lab.js`，观察输出：
   - `[MemoryDump]` 直接从 `new Uint8Array(memory.buffer, 0, 16)` 揪出了隐藏在 Data 段的 8 字节密钥 `"R3vK3y!9"`。
   - `[ImportHook]` 捕获了首轮（`round=0`）和末轮（`round=22`）哈希中间态。
   - `[算法还原校验]` 输出 `Wasm = 0x24044b5c | PureJS = 0x24044b5c | 完全一致: true`。
2. **浏览器 DevTools 单步跟踪线性内存**：
   - 打开任意空白页 (`about:blank`)，按 `F12` 打开 Console 粘贴上面的脚本。
   - 切到 **Sources** 面板 -> 展开左侧 **`wasm://`** 节点 -> 打开刚刚加载的 Wasm 模块，在 `i32.xor` 指令行下断点。
   - 在 Console 中再次调用 `instance.exports.sign_buffer(256, 23)`，断下后右键右侧 **Scope -> Module -> memories -> `$memory0`**，选择 **"Reveal in Memory Inspector panel"**，跳转到地址 `0x00000000`（查看密钥 `"R3vK3y!9"`）与 `0x00000100`（查看明文 `"uid=10086&ts=1735000000"`）！

---

## 总结

Wasm 逆向 = **二进制分析** (IDA/Ghidra) + **Web 动态调试** (DevTools)。虽然门槛比纯 JS 逆向高，但核心逻辑依然是：输入 -> [黑盒处理] -> 输出。只要能控制输入输出，并有能力窥探黑盒内部（Hook Imports, Dump Memory），就能攻克。
