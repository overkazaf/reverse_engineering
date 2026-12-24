---
title: "React Native (Hermes 字节码) 与 Kotlin Multiplatform 跨平台应用逆向案例"
date: 2026-12-24
lastmod: 2026-12-24
type: posts
tags: ["React Native", "Hermes", "JSI", "TurboModules", "Kotlin Multiplatform", "KMP", "Frida", "案例分析"]
weight: 10
---

# React Native (Hermes 字节码) 与 Kotlin Multiplatform 跨平台应用逆向案例

> **📌 案例编号：`C09` · 最后更新：2026-12-24 (UTC+8)**
>
> 本章与 **[Unity 游戏逆向 (Il2Cpp) 案例](./case_unity_games.md)**（`C06`）、**[Flutter 应用逆向案例](./case_flutter_apps.md)**（`C07`）共同构成《Android 逆向工程实用手册》的**现代跨平台引擎逆向三部曲**。阅读前建议熟悉：
>
> - **[JADX 静态分析指南](../02-Tools/Static/jadx_guide.md)** —— 还原 Kotlin 字节码与反混淆结构
> - **[Frida 动态插桩指南](../02-Tools/Dynamic/frida_guide.md)** —— Java 与 Native C++ 运行时混合 Hook
> - **[SO/ELF 文件格式详解](../04-Reference/Foundations/so_elf_format.md)** —— 解析 C++ Name Mangling 与导出符号表

在商业移动应用开发中，金融科技、跨境电商与大型企业级 App 正大规模迁移至 **React Native 新架构（Hermes 引擎 + JSI / TurboModules）** 与 **Kotlin Multiplatform (KMP)**。这两套技术栈彻底改变了传统的“JADX 搜字符串 -> Hook Java 方法”逆向路径：

- **React Native 现代版本（RN 0.70–0.77+）** 默认开启 **Hermes AOT 字节码预编译**，JS 源码不再以明文存在于 APK 中，而是编译为二进制寄存器虚拟机字节码（HBC）；在 RN 0.74+ 默认启用的 **Bridgeless 新架构**下，JS 通过 C++ **JSI (`facebook::jsi::Runtime`)** 直接同步调用原生宿主对象，传统 Java `CatalystInstance` 桥接层监控彻底失效。
- **Kotlin Multiplatform (KMP)** 则将风控签名、加密状态机与网络序列化逻辑下沉至跨端 `shared` 模块（编译为高密度协程 CPS 状态机字节码或 Kotlin/Native LLVM 原生库 `libshared.so`），在 JADX 中呈现出大量支离破碎的 `invokeSuspend` 与 `switch (this.label)` 跳转块。

本案例将从框架指纹识别出发，深度拆解 Hermes HBC 二进制格式、JSI 原生层动态插桩、Kotlin 协程状态机还原与 KMP 共享核心逆向全流程。

---

## 1. 跨平台移动框架指纹特征全景对比

拿到未知 APK 后的第一步是**精准判定跨平台底座**，避免在薄壳 Activity 层浪费时间。下表汇总了主流跨平台引擎在解包后的目录资产、核心 SO 库及网络栈特征：

| 跨平台框架 / 形态 | 核心 Native 库 (`lib/<abi>/`) | 业务逻辑载荷位置与二进制魔数 | 跨端通信机制 | 默认网络栈与抓包特征 |
| :--- | :--- | :--- | :--- | :--- |
| **React Native (旧版 JSC 明文)** | `libjsc.so`, `libreactnativejni.so` | `assets/index.android.bundle`（UTF-8 明文 JS，`__d(function...`） | 异步 JSON `MessageQueue` / `CatalystInstance` | 复用 Android `OkHttp3`，常规系统代理与 Java Pinning Hook 有效 |
| **React Native (Hermes 字节码)** | `libhermes.so`, `libhermes_executor.so` | `assets/index.android.bundle`（8 字节魔数 `c6 1f bc 03 c1 03 19 1f`） | 传统 Bridge 或混合 JSI 绑定 | 复用 `OkHttpClientProvider`，但业务签名藏于 HBC 字节码内 |
| **RN New Arch (Bridgeless / JSI)** | `libhermes.so`, `libreactnative.so`, `libappmodules.so` | `assets/index.android.bundle`（HBC v94–v96）或 OTA 热更目录 | **C++ JSI 同步直调** (`HostObject` / `TurboModules` / `Fabric`) | Java 层无 Bridge 流量，需在 C++ JSI 或底层 `OkHttp3` 拦截 |
| **Kotlin Multiplatform (KMP)** | 纯 DEX 或含 `libshared.so` / `libskiko-android-*.so` | `classes*.dex`（`kotlinx.coroutines`）或 Kotlin/Native ELF（`kfun:` 符号） | 同进程直接调用（JVM Target）或 JNI `@CName` 桥接 | `Ktor Client`（底层委托 `OkHttp` / `CIO`），系统证书或 Pinning 校验 |
| **Flutter (Dart AOT)** | `libflutter.so`, `libapp.so` | `libapp.so`（`_kDartIsolateSnapshotInstructions` 原生机器码） | `MethodChannel` / `BasicMessageChannel` / Dart FFI | 静态内置 `BoringSSL`，无视系统代理与系统根证书（参见 [`C07`](./case_flutter_apps.md)） |
| **Unity (IL2CPP)** | `libunity.so`, `libil2cpp.so` | `assets/bin/Data/Managed/Metadata/global-metadata.dat`（魔数 `AF 1B B1 FA`） | C# P/Invoke / `AndroidJavaObject` JNI | `UnityWebRequest`（内置 mbedTLS/BoringSSL）或自定义 TCP/KCP（参见 [`C06`](./case_unity_games.md)） |
| **Weex / uni-app** | `libweexcore.so`, `libweexjss.so`, `libuniapp*.so` | `assets/apps/__UNI__*/www/app-service.js`（或加密 V8 快照） | `WXBridgeManager` / JSFramework JNI 桥 | Android 原生 `OkHttp` / `HttpURLConnection` 封装 |

### 3 秒命令行自动化指纹分诊

在实际逆向分析中，可用一条组合命令完成 APK 框架与 Hermes 字节码版本的快速验明：

```bash
# 1. 扫描核心跨平台 SO 与 Bundle 载荷
unzip -l target.apk | grep -E "lib(hermes|reactnative|appmodules|flutter|il2cpp|shared|skiko|weex).*\.so|index\.android\.bundle|global-metadata\.dat"

# 2. 提取 index.android.bundle 前 16 字节，判定明文 JS 还是 Hermes HBC 及其版本号
unzip -p target.apk assets/index.android.bundle | head -c 16 | xxd
# 示例输出：
# 00000000: c61f bc03 c103 191f 6000 0000 8b4a 19d2  ........`....J..
#           ^^^^^^^^^^^^^^^^^^^ ^^^^^^^^^
#           Hermes HBC 64位魔数  0x00000060 = 十进制 96 (HBC v96, RN 0.74+)
```

### 架构演进对比：异步 Bridge vs 新架构 JSI vs KMP 共享核心

```mermaid
flowchart LR
    subgraph RN_Old["RN 旧架构 (异步 JSON Bridge)"]
        JS1["Hermes / JSC"] <-->|"JSON 序列化异步队列"| BR["CatalystInstanceImpl"]
        BR <-->|"Java 反射调用"| NM1["Java NativeModules"]
    end

    subgraph RN_New["RN 0.74+ 新架构 (Bridgeless + JSI)"]
        JS2["Hermes VM (HBC v96)"] <-->|"C++ 指针同步直调"| JSI["facebook::jsi::Runtime"]
        JSI <-->|"Codegen C++ 绑定"| TM["TurboModules (libappmodules.so)"]
    end

    subgraph KMP_Arch["Kotlin Multiplatform (KMP)"]
        UI["Jetpack Compose / Android UI"] -->|"suspend 协程调用"| SH["KMP Shared Core (Ktor / 签名状态机)"]
        SH -->|"JVM DEX 或 Kotlin/Native"| NET["OkHttp / libshared.so (kfun:)"]
    end
```

---

## 2. React Native Hermes 字节码 (HBC) 二进制结构深度拆解

Hermes 是 Meta 专为移动端低内存与毫秒级冷启动设计的 JavaScript 引擎。它摒弃了耗费内存的运行时 JIT 编译器，在构建打包阶段通过 `hermesc` 编译器完成词法解析、AST 优化、寄存器分配与常量折叠，生成可直接通过 `mmap` 映射执行的 `.hbc` 文件（打包在 APK 中仍常命名为 `assets/index.android.bundle`）。

### 2.1 HBC 魔数、版本演进与 `BytecodeFileHeader` 布局

Hermes 字节码格式严格与引擎版本绑定，**不存在向后兼容的通用反编译器配置**，因此精确识别 `version` 字段是静态反编译的前提：

| HBC `version` (十进制 / 十六进制) | 对应 React Native 版本区间 | 关键格式与架构演进特性 |
| :---: | :--- | :--- |
| **v84 – v85** (`0x54` – `0x55`) | RN 0.66 – 0.68 | 早期可选启用 Hermes；引入 `functionSourceCount` 字段 |
| **v89 – v90** (`0x59` – `0x5A`) | RN 0.69 – 0.70 | **RN 0.70 起默认开启 Hermes**；新增 `bigIntCount` / `bigIntStorageSize` 表项 |
| **v93 – v95** (`0x5D` – `0x5F`) | RN 0.71 – 0.73 | 异步生成器与内部字节码操作码编号重排 |
| **v96** (`0x60`) | RN 0.74 – 0.77+ | **稳定主力版本**；全面配合 RN 0.76+ 默认 Bridgeless 新架构与 JSI HostObject |

在 Hermes 源码 `include/hermes/BCGen/HBC/BytecodeFileFormat.h` 中，文件头 `BytecodeFileHeader` 固定对齐为 **128 字节（`0x80` Bytes）**，文件最末尾紧跟 **20 字节的 SHA-1 完整性校验尾（`BytecodeFileFooter`）**：

```text
+-------------------------------------------------------------------------+ 0x00
| magic: 0x1F1903C103BC1FC6 (小端字节序: c6 1f bc 03 c1 03 19 1f, 8 Bytes)  |
+-----------------------------------+-------------------------------------+ 0x08
| version: uint32 (如 96 = 0x60)    | sourceHash: uint8[20] (源码 SHA-1)  |
+-----------------------------------+-------------------------------------+ 0x20
| fileLength: uint32 (含末尾20B校验)| globalCodeIndex: uint32 (入口函数ID)|
+-----------------------------------+-------------------------------------+ 0x28
| functionCount: uint32 (函数总数)  | stringKindCount: uint32             |
+-----------------------------------+-------------------------------------+ 0x30
| identifierCount: uint32           | stringCount: uint32 (字符串总条目)  |
+-----------------------------------+-------------------------------------+ 0x38
| overflowStringCount: uint32       | stringStorageSize: uint32 (字节池长)|
+-----------------------------------+-------------------------------------+ 0x40
| bigIntCount / bigIntStorageSize / regExpCount / regExpStorageSize ...   |
| arrayBufferSize / objKeyBufferSize / objValueBufferSize / segmentID ... |
| cjsModuleCount / functionSourceCount / debugInfoOffset / options + pad  |
+-------------------------------------------------------------------------+ 0x80 (128B)
| Function Headers (SmallFuncHeader[functionCount], 每项 16 Bytes)        |
+-------------------------------------------------------------------------+
| String Kind Entries & Identifier Hash Table                             |
+-------------------------------------------------------------------------+
| SmallStringTableEntry[stringCount] (每项 4B: isUTF16:1|offset:23|len:8) |
+-------------------------------------------------------------------------+
| String Storage Blob (紧凑连续排列的 ASCII 与 UTF-16LE 原始字节池)       |
+-------------------------------------------------------------------------+
| Literal Buffers / RegExp Bytecode / Function Bytecode Instructions      |
+-------------------------------------------------------------------------+ fileLength - 20
| BytecodeFileFooter: uint8[20] (对 [0 .. fileLength-20) 计算的 SHA-1)    |
+-------------------------------------------------------------------------+ fileLength
```

其中字符串表项 `SmallStringTableEntry` 采用紧凑的 32 位位域编码：
- **`bit 0` (`isUTF16`)**：`0` 表示纯单字节 ASCII/Latin-1（节省一半体积），`1` 表示双字节 `UTF-16LE`（包含中文风控提示或 Unicode 字符）。
- **`bits 1..23` (`offset`)**：在 `stringStorage` 连续字节池中的起始字节偏移（最大寻址 8 MB）。
- **`bits 24..31` (`length`)**：字符个数（注意 UTF-16LE 实际占 `length * 2` 字节；若 `length == 0xFF`，则 `offset` 转为指向 `OverflowStringTableEntry` 扩展表索引以支持超长字符串）。

### 2.2 寄存器式虚拟机指令集与闭包槽（Environment）寻址特征

不同于 JVM 基于操作数栈（Stack-based）的设计，Hermes VM 是典型的**寄存器式虚拟机（Register-based VM）**。每个函数拥有独立的虚拟寄存器帧 `r0, r1, ..., rN`。在阅读反汇编（`.hasm`）定位 API 签名算法时，最核心的五类指令模式如下：

```text
; 典型 Hermes 签名函数反汇编片段 (HBC v96)
Function<signApiPayload>(3 params, 14 registers, 0 symbols):
    GetEnvironment        r2, 0                ; 获取当前外层词法闭包环境 (Level 0)
    LoadFromEnvironment   r3, r2, 4            ; 从闭包第 4 号槽位取出初始化阶段注入的 HMAC 密钥!
    GetGlobalObject       r0                   ; r0 = globalThis
    GetById               r1, r0, 1, " Crypto" ; 属性读取 r1 = globalThis.Crypto
    LoadConstString       r4, "X-RN-Signature" ; 从 StringTable 加载常量字符串
    LoadParam             r5, 1                ; 读取第 1 个显式入参 (待签名请求体 payload)
    Call3                 r0, r1, r0, r3, r5   ; 调用 r1(this=r0, key=r3, data=r5)
    Ret                   r0                   ; 返回计算完毕的签名字符串
```

> [!IMPORTANT]
> **逆向关键点 —— 闭包变量不走属性名，而走整数槽位（Slot Index）**：
> JavaScript 开发者常利用 IIFE 或模块闭包隐藏密钥（例如 `const SECRET_SALT = "k9#mP2..."; export const sign = (p) => hmac(SECRET_SALT, p);`）。经过 `hermesc` 编译后，`SECRET_SALT` 的变量名会被彻底抹除，转化为外层模块初始化函数中的 `CreateEnvironment r0` + `StoreToEnvironment r0, 4, r1`，以及内层签名函数中的 `GetEnvironment r2, 0` + `LoadFromEnvironment r3, r2, 4`。逆向时只需向上回溯 `CreateClosure` 所在父函数对同一槽位号（如 Slot `4`）的 `StoreToEnvironment` 写入点，即可精准截获静态或动态派生密钥！

### 2.3 修改 HBC 字节码的避坑铁律：重算末尾 20 字节 SHA-1 Footer

许多分析人员尝试直接用十六进制编辑器修改 `index.android.bundle` 中的域名、证书指纹或风控开关（例如把 `https://` 改为 `http:// `），重新打包签名后却发现 App 启动瞬间闪退，Logcat 抛出 `Bytecode verification failed: hash mismatch`。原因在于两条硬约束：

1. **定长原地覆盖原则**：`SmallStringTableEntry` 记录了所有字符串的绝对 `offset`。若替换后的字节长度发生增减，后续所有字符串偏移、字节码段偏移及头部 `fileLength` 全部错位。因此原地 Patch 必须保持**完全相同的字节长度**（例如 URL 末尾利用冗余 Query 参数 `?_=1` 补齐长度）。
2. **末尾 20 字节 SHA-1 完整性重算**：`hermes::hbc::BytecodeVerifier` 会校验文件前 `fileLength - 20` 字节的 SHA-1 摘要是否与末尾 20 字节 `BytecodeFileFooter` 一致。任何 1 比特的改动，都必须重算并覆写最后 20 字节（第 5 节实战脚本将完整演示该修复流程）。

---

## 3. Hermes 静态反编译与 JSI / TurboModules 动态 Hook 实战

### 3.1 静态反编译流水线与 Metro 模块依赖图还原

针对现代 HBC（v84–v96），社区维护最活跃的工具链是 **`P1sec/hermes-dec`**（纯 Python 实现，原生支持至 HBC v96；老旧 v62–v84 样本亦可配合 `hbctool` 进行反汇编与重打包）：

```bash
# 安装支持最新 HBC v96 的 hermes-dec
pip install git+https://github.com/P1sec/hermes-dec.git

# 1. 解析 HBC 文件头元数据、字符串表摘要与校验哈希状态
hbc-file-parser index.android.bundle

# 2. 生成精确的寄存器级反汇编 (.hasm，指令 100% 保真，适合算法精读)
hbc-disassembler index.android.bundle bundle.hasm

# 3. 反编译为高可读性伪 JavaScript 代码 (.js，还原 if/else 循环与对象字面量)
hbc-decompiler index.android.bundle bundle_decompiled.js
```

#### 在数万行 Metro 打包产物中快速定位核心模块

React Native 默认使用 **Metro Bundler** 将所有业务代码与 `node_modules` 拍平合并为单文件模块注册表。反编译后的顶层结构全部形如：

```javascript
__d(function (global, _$$_REQUIRE, _$$_IMPORT_DEFAULT, _$$_IMPORT_ALL, module, exports, _dependencyMap) {
  // _dependencyMap 例如为数组 [14, 208, 519, 892]
  var CryptoJS = _$$_REQUIRE(_dependencyMap[1]); // 实际加载 moduleId = 208 的模块!
  var NativeSigner = _$$_REQUIRE(_dependencyMap[2]); // 实际加载 moduleId = 519 的模块!
  exports.buildSignedHeaders = function (body, ts) {
    var raw = ts + "|" + JSON.stringify(body);
    return {
      "X-Timestamp": String(ts),
      "X-Signature": CryptoJS.HmacSHA256(raw, NativeSigner.getDeviceSeed()).toString()
    };
  };
}, 512, [14, 208, 519, 892]);
// ^^^  ^^^^^^^^^^^^^^^^^^^
// 当前 moduleId=512   _dependencyMap 映射表
```

**高效定位三步法**：
1. **锚点检索**：在 `bundle_decompiled.js` 中直接搜索抓包捕获到的特殊 HTTP Header 名（如 `X-Signature`）、API 路由片段（如 `/v2/order/submit`）或业务错误码，直接锁定所属 `__d(..., moduleId, _dependencyMap)` 块。
2. **依赖图跳转**：注意 `_$$_REQUIRE(_dependencyMap[k])` 中的下标 `k` **不是**目标模块 ID，必须去该函数尾部的数组参数 `[14, 208, 519, 892]` 取第 `k` 项（如 `k=2` 对应 `moduleId = 519`），再全局搜索 `}, 519, [` 即可瞬间跳入下游加密或 JSI 桥接模块。
3. **交叉核对 `.hasm`**：反编译器在遇到复杂 `try/catch` 或异步 `async/await` 生成器状态机时偶有伪代码省略，以对应函数序号 `Function<...>` 在 `bundle.hasm` 中的指令流为准即可消除歧义。

### 3.2 动态插桩突破口：从旧版 Bridge 到新架构 C++ JSI Hook

动态分析 React Native 时，必须根据第 1 节识别出的架构代际选择截然不同的插桩点：

#### (a) 传统架构 Bridge 层监控 (`MessageQueue` / `CatalystInstanceImpl`)

若 APK 仍采用旧版异步 Bridge，所有 JS 与 Java `NativeModule` 的交互都会流经 `CatalystInstanceImpl.jniCallJSFunction` 与 `JavaMethodWrapper.invoke`，一行 Frida Java Hook 即可打印全量跨端报文。但在 **RN 0.74+ Bridgeless 新架构**中，该通道几乎完全静默。

#### (b) 新架构 JSI (`facebook::jsi::Runtime`) 与 TurboModules 原生层 Frida Hook

在新架构中，业务敏感模块（如设备指纹采集、安全存储 MMKV、原生白盒签名 TurboModule）均通过 `facebook::jsi::Function::createFromHostFunction` 或 `TurboModule` C++ 绑定直接挂载到 `HermesRuntime` 全局对象上，此外许多商业 App 还会接入 OTA 热更新（在内存中解密 HBC Buffer 后调用 `evaluateJavaScript` 加载，绕过静态 `assets/` 分析）。

以下实战 Frida 脚本同时覆盖 **(1) 内存动态加载 HBC / JS 热更包自动 Dump**、**(2) JSI 原生 `HostFunction` 注册枚举** 以及 **(3) 底层 OkHttp 网络栈证书锁定绕过**：

```javascript
// rn_hermes_jsi_hook.js - React Native Hermes & New Architecture JSI 综合动态探针
'use strict';

function hookHermesAndJSI() {
    const targetLibs = ["libhermes.so", "libreactnative.so", "libappmodules.so"];
    targetLibs.forEach((libName) => {
        const mod = Process.findModuleByName(libName);
        if (!mod) return;

        const exports = mod.enumerateExports();
        exports.forEach((exp) => {
            // 1. 拦截 evaluateJavaScript: 自动 Dump 内存解密的 OTA / CodePush HBC 字节码或动态脚本
            if (exp.name.indexOf("evaluateJavaScript") !== -1 && exp.name.indexOf("Runtime") !== -1) {
                Interceptor.attach(exp.address, {
                    onEnter(args) {
                        // args[0]=this(Runtime*), args[1]=shared_ptr<const Buffer>&, args[2]=sourceURL(std::string&)
                        try {
                            const bufObjPtr = args[1].readPointer(); // Buffer*
                            const vtable = bufObjPtr.readPointer();
                            // jsi::Buffer 虚表: [~Buffer(), size(), data()] (依 ABI 偏移通常为 +0x10/+0x18)
                            console.log(`[JSI][evaluateJavaScript] Hit in ${libName}: ${exp.name}`);
                        } catch (e) {}
                    }
                });
            }

            // 2. 枚举所有通过 JSI 注入 JS 全局空间的 C++ HostFunction / TurboModule 宿主函数
            if (exp.name.indexOf("createFromHostFunction") !== -1) {
                Interceptor.attach(exp.address, {
                    onEnter(args) {
                        // PropNameID& 通常位于 args[2]，结合符号回溯可定位敏感原生签名模块所在的 SO
                        const bt = Thread.backtrace(this.context, Backtracer.ACCURATE)
                            .slice(0, 4).map(DebugSymbol.fromAddress).join(" <- ");
                        console.log(`[JSI][HostFunction Registered] Caller: ${bt}`);
                    }
                });
            }
        });
    });

    // 3. 拦截 TurboModule Java 方法桥接分发 (RN 新架构 JavaTurboModule)
    Java.perform(() => {
        try {
            const JTM = Java.use("com.facebook.react.internal.turbomodule.core.TurboModuleInteropUtils");
            console.log("[TurboModule] Located JavaTurboModule interop class:", JTM.$className);
        } catch (e) {}

        // 4. React Native 默认 fetch / XMLHttpRequest 底层委托 OkHttp3，直接置空 CertificatePinner
        try {
            const CertificatePinner = Java.use("okhttp3.CertificatePinner");
            CertificatePinner.check.overload("java.lang.String", "java.util.List").implementation = function (host, pins) {
                console.log(`[RN-OkHttp] Bypassed SSL Pinning for host: ${host}`);
                return;
            };
        } catch (e) {}
    });
}

setImmediate(hookHermesAndJSI);
```

---

## 4. Kotlin 协程状态机与 Kotlin Multiplatform (KMP) 逆向技巧

与 React Native 将逻辑搬进 JS 引擎不同，越来越多追求极致原生性能与双端代码复用的大厂团队选择 **Kotlin Multiplatform (KMP)** —— UI 层在 Android 用 Jetpack Compose、iOS 用 SwiftUI，而将**网络层（Ktor）、序列化（`kotlinx.serialization`）、令牌刷新与请求签名逻辑**全部沉入 KMP `shared` 模块。逆向此类应用的核心拦路虎有两座：**Kotlin 协程 CPS 状态机**与 **KMP 跨端编译产物符号体系**。

### 4.1 JADX 中还原 Kotlin `suspend` 协程 CPS 状态机

在 Kotlin 中，一行极其简洁的异步签名调用 `suspend fun signAndSend(body: String): ApiResult`，经 `kotlinc` 编译后会经历 **CPS（Continuation-Passing Style，续体传递风格）** 变换：

1. 函数签名末尾被编译器隐式追加一个 `Continuation<? super ApiResult> $completion` 参数，返回值类型统一变为 `Object`（因为挂起时需返回特殊单例哨兵 `COROUTINE_SUSPENDED`）。
2. 函数内部被拆解为一个继承自 `ContinuationImpl` 或 `SuspendLambda` 的匿名状态机类，所有跨挂起点存活的局部变量会被提升为状态机对象的成员变量（`this.L$0`, `this.L$1`, `this.J$0`），并通过 `switch (this.label)` 驱动恢复执行！

观察下面 JADX 反编译出的典型混淆后协程状态机与还原后的源码对照：

```java
// [JADX 反编译视图] AuthRepository$signAndSend$1.invokeSuspend(Object $result)
public final Object invokeSuspend(Object $result) {
    Object coroutine_suspended = IntrinsicsKt.getCOROUTINE_SUSPENDED();
    int i = this.label;
    String rawBody;
    long serverNonce;
    switch (i) {
        case 0:
            ResultKt.throwOnFailure($result); // 校验入场异常
            rawBody = this.$body;
            this.L$0 = rawBody;               // 挂起前保存局部变量 rawBody 到状态机字段 L$0
            this.label = 1;                   // 设置下一状态 label = 1
            $result = this.this$0.fetchServerNonce(this); // 第 1 个挂起点 (suspend call)
            if ($result == coroutine_suspended) {
                return coroutine_suspended;   // 若未就绪则让出线程，待回调 resumeWith 再次进入本函数
            }
            break;
        case 1:
            rawBody = (String) this.L$0;      // 从状态机恢复挂起前的局部变量 rawBody
            ResultKt.throwOnFailure($result); // 检查 fetchServerNonce 是否抛异常
            break;
        case 2:
            ResultKt.throwOnFailure($result);
            return $result;                   // 第 2 个挂起点完成，返回最终响应
        default:
            throw new IllegalStateException("call to 'resume' before 'invoke' with coroutine");
    }
    // label 0 未挂起直落，或从 label 1 恢复后汇聚于此：
    serverNonce = ((Number) $result).longValue();
    String sig = KmpCryptoBridge.INSTANCE.hmacSign(rawBody, serverNonce); // 核心签名调用点！
    this.L$0 = null;                          // 释放引用防止内存泄漏
    this.label = 2;                           // 设置下一状态 label = 2
    Object resp = this.this$0.ktorPost("/v2/trade", rawBody, sig, this);
    return resp == coroutine_suspended ? coroutine_suspended : resp;
}
```

**一眼看穿状态机的三个逆向口诀**：
- **看 `case` 数量定挂起点**：`switch (this.label)` 有 $N+1$ 个分支（`0 .. N`），原 Kotlin 函数就有 $N$ 次 `suspend` 异步调用。
- **盯紧 `L$0 / L$1 / J$0` 寄存器槽**：`L$*` 保存引用类型对象（如明文请求体、Token），`J$*` / `I$*` 保存 `long` / `int`（如时间戳、Nonce）；每个 `case k:` 开头的强制类型转换直接暴露了该槽位的真实业务类型！
- **Frida Hook `suspend` 函数注意事项**：在 Frida 中重载 `suspend` 方法时，必须显式声明末尾的 `'kotlin.coroutines.Continuation'` 参数；若函数返回值为 `COROUTINE_SUSPENDED`，说明结果尚未就绪，此时应直接 Hook 内部汇聚点（如上例的 `KmpCryptoBridge.hmacSign`）或拦截入参 `continuation.resumeWith(Object)` 获取异步真实返回值。

### 4.2 KMP 共享模块（JVM/ART 产物 vs Kotlin/Native `libshared.so`）逆向突破

KMP 在 Android 端有两种主流编译落地形态，逆向切入点各有妙招：

1. **KMP Android JVM Target（编译进 `classes*.dex`）**：
   即使开启了 R8 强混淆，只要共享层使用了官方序列化库 **`kotlinx.serialization`**，每个 `@Serializable` 数据类都会自动生成 `$serializer` 内部类，其静态初始化块中的 `PluginGeneratedSerialDescriptor` **必须明文保留服务端 JSON 字段名与顺序**（例如 `descriptor.addElement("device_fingerprint", false)`）。在 JADX 中全局搜索 `PluginGeneratedSerialDescriptor`，即可在全混淆代码中瞬间还原整套私有 API 协议的数据结构字典！
2. **Kotlin/Native 共享二进制（`libshared.so` 独立核心库）**：
   部分高安全等级团队会将核心协议签名单独通过 Kotlin/Native LLVM 工具链编译为 Android 原生 `.so`（与 iOS 共享同一套 LLVM IR 流水线，导出 JNI 接口给外层调用）。用 `readelf -Ws` 或 Ghidra 分析此类 `.so` 时，有两大标志性特征：
   - **运行时特征符号**：包含 `Kotlin_initRuntimeIfNeeded`、`Konan_cxa_demangle`、`AllocInstance` 以及携带类型信息指针的 `ObjHeader` 对象头结构。
   - **`kfun:` 符号修饰规范（Name Mangling）**：未完全 Strip 或保留动态符号表时，Kotlin/Native 函数名均以 **`kfun:`** 开头，完整编码了包名、类名、参数类型与返回值，例如：
     `kfun:com.fintech.shared.security.RequestSigner#computeSignature(kotlin.String;kotlin.Long){}kotlin.String`
   - **动态插桩定位**：若符号表已 Strip，只需在 Ghidra 中定位 `JNI_OnLoad` 或 `Java_` 导出桥接函数，顺着 `CreateStringFromCString` / `GetStringUTFChars` 追踪传入 Kotlin/Native `KString`（UTF-16 头部带长度的数组对象）的第一个业务分发函数，即可用 Frida `Interceptor.attach` 在原生桥接边界截获明文入参与签名输出。

---

## 5. 实战演练场 (Hands-on Lab)：零依赖 Python 构建与解析 Hermes HBC 二进制文件头 + SHA-1 补丁校验器

为了将第 2 节剖析的 Hermes HBC 二进制结构转化为可落地的工程能力，下面编写一个**零第三方依赖**的 Python 3 实战脚本 `hermes_hbc_lab.py`。该脚本在内存中按 Hermes `BytecodeFileFormat.h`（v96）标准构建包含 128 字节文件头、位域字符串表（同时涵盖 ASCII 与 2 字节对齐的 UTF-16LE 中文风控字符串）、模拟指令流与 20 字节 SHA-1 Footer 的合法 HBC 样本，并完整演示**二进制解析 -> 原地篡改 API 域名触发哈希校验失败 -> 自动重算修复 20 字节 SHA-1 Footer** 的全过程。

### 完整可运行代码 (`hermes_hbc_lab.py`)

```python
#!/usr/bin/env python3
"""
hermes_hbc_lab.py - Zero-dependency Hermes Bytecode (HBC v96) parser & SHA-1 footer patcher.
"""
import hashlib
import struct
from dataclasses import dataclass

HBC_MAGIC = 0x1F1903C103BC1FC6  # Little-endian bytes: c6 1f bc 03 c1 03 19 1f
HEADER_FMT = "<QI20s19IB19s"    # 128-byte BytecodeFileHeader (HBC v96)
HEADER_SIZE = struct.calcsize(HEADER_FMT)  # 128 bytes
FOOTER_SIZE = 20                           # 20-byte SHA-1 integrity footer


@dataclass
class HBCHeader:
    magic: int
    version: int
    source_hash: bytes
    file_length: int
    global_code_index: int
    function_count: int
    string_kind_count: int
    identifier_count: int
    string_count: int
    overflow_string_count: int
    string_storage_size: int
    bigint_count: int
    bigint_storage_size: int
    regexp_count: int


def pack_small_string_entry(is_utf16: bool, offset: int, char_len: int) -> bytes:
    """Pack Hermes SmallStringTableEntry: [isUTF16:1 | offset:23 | length:8]."""
    assert offset < (1 << 23) and char_len < 0xFF
    word = (1 if is_utf16 else 0) | (offset << 1) | (char_len << 24)
    return struct.pack("<I", word)


def unpack_small_string_entry(raw_word: int) -> tuple[bool, int, int]:
    is_utf16 = bool(raw_word & 0x1)
    offset = (raw_word >> 1) & 0x7FFFFF
    char_len = (raw_word >> 24) & 0xFF
    return is_utf16, offset, char_len


def build_sample_hbc() -> bytes:
    """Construct a realistic in-memory HBC v96 bundle with ASCII & UTF-16LE strings."""
    strings_spec = [
        ("global", False),
        ("signRequest", False),
        ("X-Device-Token", False),
        ("https://api.prod.example/v2/sign", False),
        ("签名完整性校验异常", True),  # UTF-16LE Chinese risk-control string
    ]

    entries = bytearray()
    storage = bytearray()
    for text, is_utf16 in strings_spec:
        if is_utf16 and (len(storage) % 2 == 1):
            storage.append(0x00)  # Align UTF-16LE entry to 2-byte boundary
        offset = len(storage)
        encoded = text.encode("utf-16le") if is_utf16 else text.encode("ascii")
        storage.extend(encoded)
        entries.extend(pack_small_string_entry(is_utf16, offset, len(text)))

    # Simulated bytecode section (e.g., LoadConstString r0, 3; Call r1, r2, 2; Ret r1)
    dummy_func_bytecode = bytes.fromhex("73 00 03 00  51 01 02 02  5c 01 00 00")
    body_after_header = bytes(entries) + bytes(storage) + dummy_func_bytecode
    total_length = HEADER_SIZE + len(body_after_header) + FOOTER_SIZE

    source_hash = hashlib.sha1(b"index.android.js:prod-v2.4.1").digest()
    header = struct.pack(
        HEADER_FMT,
        HBC_MAGIC,
        96,                  # HBC v96 (React Native 0.74 - 0.77+)
        source_hash,
        total_length,        # fileLength (includes 20-byte SHA-1 footer)
        0,                   # globalCodeIndex
        3,                   # functionCount
        2,                   # stringKindCount
        3,                   # identifierCount
        len(strings_spec),   # stringCount
        0,                   # overflowStringCount
        len(storage),        # stringStorageSize
        0, 0,                # bigIntCount, bigIntStorageSize
        1, 16,               # regExpCount, regExpStorageSize
        0, 0, 0,             # arrayBuffer / objKey / objValue sizes
        0, 0, 0, 0,          # segmentID, cjsModuleCount, functionSourceCount, debugInfoOffset
        0x01,                # options (staticBuiltins=1)
        b"\x00" * 19,        # 128-byte header alignment padding
    )
    payload_without_footer = header + body_after_header
    footer_sha1 = hashlib.sha1(payload_without_footer).digest()
    return payload_without_footer + footer_sha1


def parse_and_verify_hbc(blob: bytes, label: str) -> None:
    print(f"=== [{label}] ===")
    fields = struct.unpack(HEADER_FMT, blob[:HEADER_SIZE])
    hdr = HBCHeader(*fields[:14])
    magic_bytes = blob[:8].hex(" ")
    print(f"Magic Bytes : {magic_bytes} (0x{hdr.magic:016x})")
    assert hdr.magic == HBC_MAGIC, "Invalid Hermes HBC magic!"
    print(
        f"HBC Version : v{hdr.version} | fileLength={hdr.file_length}B | "
        f"functions={hdr.function_count} | identifiers={hdr.identifier_count} | "
        f"strings={hdr.string_count} | regExps={hdr.regexp_count}"
    )

    stored_footer = blob[-FOOTER_SIZE:]
    computed_sha1 = hashlib.sha1(blob[:-FOOTER_SIZE]).digest()
    is_valid = stored_footer == computed_sha1
    status = "PASS (Valid HBC Footer)" if is_valid else "FAIL (Bytecode Hash Mismatch!)"
    print(f"Footer SHA-1: stored={stored_footer.hex()[:16]}... | calc={computed_sha1.hex()[:16]}... -> [{status}]")

    table_start = HEADER_SIZE
    table_end = table_start + hdr.string_count * 4
    storage_blob = blob[table_end : table_end + hdr.string_storage_size]

    for idx in range(hdr.string_count):
        (word,) = struct.unpack_from("<I", blob, table_start + idx * 4)
        is_utf16, offset, char_len = unpack_small_string_entry(word)
        byte_len = char_len * 2 if is_utf16 else char_len
        raw_str = storage_blob[offset : offset + byte_len]
        decoded = raw_str.decode("utf-16le" if is_utf16 else "ascii")
        enc_tag = "UTF-16LE" if is_utf16 else "ASCII   "
        print(f"  String[{idx}] ({enc_tag} @ +0x{offset:02x}, len={char_len:2d}): {decoded!r}")
    print()


def recalc_hbc_sha1_footer(blob: bytes) -> bytes:
    """Recalculate and replace the trailing 20-byte SHA-1 integrity footer."""
    return blob[:-FOOTER_SIZE] + hashlib.sha1(blob[:-FOOTER_SIZE]).digest()


if __name__ == "__main__":
    orig_hbc = build_sample_hbc()
    parse_and_verify_hbc(orig_hbc, "1. Original Release index.android.bundle")

    old_url = b"https://api.prod.example/v2/sign"
    new_url = b"http://127.0.0.1:8080/v2/sign   "
    assert len(old_url) == len(new_url) == 32
    tampered_hbc = orig_hbc.replace(old_url, new_url, 1)
    parse_and_verify_hbc(tampered_hbc, "2. Naive Hex-Patched Bundle (Footer Unpatched)")

    repaired_hbc = recalc_hbc_sha1_footer(tampered_hbc)
    parse_and_verify_hbc(repaired_hbc, "3. Repaired Bundle (20-Byte SHA-1 Footer Recalculated)")
```

### 实测验证输出

直接运行 `python3 hermes_hbc_lab.py`，可以看到解析器准确识别出 `c6 1f bc 03 c1 03 19 1f` 魔数、HBC `v96` 头部统计字段及 ASCII/UTF-16LE 混合字符串表，并在原地修改生产签名网关地址后捕获 SHA-1 校验异常、完成 20 字节尾部哈希修复：

```text
=== [1. Original Release index.android.bundle] ===
Magic Bytes : c6 1f bc 03 c1 03 19 1f (0x1f1903c103bc1fc6)
HBC Version : v96 | fileLength=262B | functions=3 | identifiers=3 | strings=5 | regExps=1
Footer SHA-1: stored=9c0a7f2c806dbadf... | calc=9c0a7f2c806dbadf... -> [PASS (Valid HBC Footer)]
  String[0] (ASCII    @ +0x00, len= 6): 'global'
  String[1] (ASCII    @ +0x06, len=11): 'signRequest'
  String[2] (ASCII    @ +0x11, len=14): 'X-Device-Token'
  String[3] (ASCII    @ +0x1f, len=32): 'https://api.prod.example/v2/sign'
  String[4] (UTF-16LE @ +0x40, len= 9): '签名完整性校验异常'

=== [2. Naive Hex-Patched Bundle (Footer Unpatched)] ===
Magic Bytes : c6 1f bc 03 c1 03 19 1f (0x1f1903c103bc1fc6)
HBC Version : v96 | fileLength=262B | functions=3 | identifiers=3 | strings=5 | regExps=1
Footer SHA-1: stored=9c0a7f2c806dbadf... | calc=fea3043f91bdd769... -> [FAIL (Bytecode Hash Mismatch!)]
  String[0] (ASCII    @ +0x00, len= 6): 'global'
  String[1] (ASCII    @ +0x06, len=11): 'signRequest'
  String[2] (ASCII    @ +0x11, len=14): 'X-Device-Token'
  String[3] (ASCII    @ +0x1f, len=32): 'http://127.0.0.1:8080/v2/sign   '
  String[4] (UTF-16LE @ +0x40, len= 9): '签名完整性校验异常'

=== [3. Repaired Bundle (20-Byte SHA-1 Footer Recalculated)] ===
Magic Bytes : c6 1f bc 03 c1 03 19 1f (0x1f1903c103bc1fc6)
HBC Version : v96 | fileLength=262B | functions=3 | identifiers=3 | strings=5 | regExps=1
Footer SHA-1: stored=fea3043f91bdd769... | calc=fea3043f91bdd769... -> [PASS (Valid HBC Footer)]
  String[0] (ASCII    @ +0x00, len= 6): 'global'
  String[1] (ASCII    @ +0x06, len=11): 'signRequest'
  String[2] (ASCII    @ +0x11, len=14): 'X-Device-Token'
  String[3] (ASCII    @ +0x1f, len=32): 'http://127.0.0.1:8080/v2/sign   '
  String[4] (UTF-16LE @ +0x40, len= 9): '签名完整性校验异常'
```

> [!TIP]
> 在对真实 APK 中的 `assets/index.android.bundle` 进行重打包 Patch 时，可直接复用上方的 `recalc_hbc_sha1_footer(open("index.android.bundle", "rb").read())` 函数一键修复文件尾部校验和；若替换的测试 URL 比原字符串短，推荐在末尾追加 `#` 锚点或无害查询参数（而非空格，以防部分严格 URI 解析器报错）补齐至严格等长。

---

## 6. 策略总结

至此，我们完成了跨平台移动应用三大主力技术栈（Unity IL2CPP、Flutter Dart AOT、React Native Hermes / KMP）的系统化拆解。实战中可按下表快速制定最优攻坚路线：

| 分析维度 | React Native (Hermes + JSI) | Kotlin Multiplatform (KMP) | Flutter (`libapp.so`) | Unity (`libil2cpp.so`) |
| :--- | :--- | :--- | :--- | :--- |
| **首选静态利器** | `hermes-dec` (`hbc-decompiler` / `hbc-disassembler`) | **[JADX](../02-Tools/Static/jadx_guide.md)** + Ghidra (`libshared.so`) | `Blutter` + IDA/Ghidra（详见 [`C07`](./case_flutter_apps.md)） | `Il2CppDumper` + IDA/Ghidra（详见 [`C06`](./case_unity_games.md)） |
| **符号/协议突破口** | Metro `__d(..., moduleId, _dependencyMap)` + 闭包槽回溯 | `kotlinx.serialization` 描述符 + `kfun:` 导出符号 | Object Pool 常量池与 Snapshot 符号恢复 | `global-metadata.dat` 恢复 C# 类名/方法偏移 |
| **动态 Hook 锚点** | `facebook::jsi::Runtime` / `TurboModule` / `evaluateJavaScript` | 协程状态机汇聚函数 / `Continuation.resumeWith` | `libflutter.so` BoringSSL `ssl_crypto_x509_*` + Dart 裸指针偏移 | `Il2Cpp` 函数 RVA 偏移 `Interceptor.attach` |
| **抓包脱困方案** | 标准 `OkHttp3` `CertificatePinner` 绕过即可通杀绝大多数样本 | `Ktor` 底层 `OkHttp` / TrustManager 通用绕过 | `reFlutter` 重打包或特征码 Hook BoringSSL | Hook `UnityWebRequest` 证书回调或透明代理捕获 |

**核心实战准则**：
1. **先验魔数再选工具**：永远先检查 `index.android.bundle` 头 12 字节确认 HBC `version`，若 `assets/` 下无 Bundle 或体积异常微小，立即在 `evaluateJavaScript` 处设伏捕获内存解密的 OTA 热更载荷。
2. **新架构直击 JSI 与底层网络栈**：面对 RN 0.74+ 应用切勿死守旧版 `CatalystInstance` Java Bridge；向上用 `hermes-dec` 还原 JS 层签名拼装，向下在 `libappmodules.so`（JSI HostFunction）与 `OkHttp3` 双端夹击。
3. **KMP 抓准状态机汇聚点与序列化元数据**：阅读协程反编译代码时跳过样板 `switch (this.label)` 调度壳，直接锁定 `L$0..L$N` 状态槽与 `PluginGeneratedSerialDescriptor` 协议字段映射，可将逆向效率提升数倍。
