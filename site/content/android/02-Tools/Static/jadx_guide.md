---
title: "JADX 静态分析与高级反编译指南"
date: 2026-12-22
lastmod: 2026-12-24
type: posts
tags: ["Android", "静态分析", "JADX", "DEX", "反混淆", "Frida"]
weight: 5
---

# JADX 静态分析与高级反编译指南

> **📚 前置知识**
>
> 阅读本章前，建议了解以下基础概念：
>
> - **[APK 文件结构详解](../../04-Reference/Foundations/apk_structure.md)** - 理解 `classesN.dex`、资源表与 Manifest 关系
> - **[DEX 文件格式](../../04-Reference/Foundations/dex_format.md)** 与 **[Smali 语法速查](../../04-Reference/Foundations/smali_syntax.md)** - 当高级语法糖还原失败时对照底层字节码

在 Android 逆向工程中，**JADX**（DEX to Java Decompiler）是当之无愧的第一入口工具。它能够直接读取 APK、DEX、AAB、AAR 乃至脱壳 Dump 出的原始字节码文件，将其重构为高可读性的 Java 伪代码，同时内建资源解码（`AndroidManifest.xml`、`resources.arsc`）、全局交叉引用检索、反混淆重命名、Frida 脚本一键生成以及基于 Kotlin 的 `jadx-script` 自动化改写引擎。

---

## 1. JADX 架构与编译还原流水线

理解 JADX 的内部转换管线，有助于我们在面对**花指令、异常表破坏或高强度混淆**时迅速判断“为什么某处方法反编译报错（`JadxRuntimeException`）”以及如何降级恢复。

```mermaid
flowchart LR
    A["APK / DEX / OAT"] --> B["DexReader 字节码加载"]
    B --> C["InsnDecoder 指令解码"]
    C --> D["CFG 基本块与支配树构建"]
    D --> E["SSA 静态单赋值变换与类型推导"]
    E --> F["RegionMaker 结构化控制流恢复"]
    F --> G["Deobfuscator & jadx-script Pass"]
    G --> H["CodeGen Java 源码输出"]
```

### 核心阶段拆解
1. **指令解码与基本块划分 (`BlockSplitter`)**：将 Dalvik 寄存器指令（如 `invoke-virtual`、`if-eq`、`packed-switch`）切分为基本块（Basic Block），并挂载 `try-catch` 异常边。许多商业混淆器通过插入**重叠异常块（Overlapping Try-Catch）**或虚假跳转专门攻击这一阶段。
2. **SSA 变换与类型推导 (`SSATransform` & `TypeInference`)**：Dalvik 字节码中的寄存器（`v0`, `v1`）是无类型的且可复用（同一寄存器前半段存 `int`，后半段存 `String`）。JADX 通过 Phi 节点拆分为 SSA 变量并双向推导静态类型。
3. **区域结构化 (`RegionMaker`)**：将有向图还原为高级语言的 `if-else`、`for/while`、`synchronized` 与 `switch`。若遇到不可约控制流图（Irreducible CFG），JADX 会回退到标签跳转或降级展示方法。

---

## 2. 安装与大体积 APK 性能调优

现代超级 App 往往包含 **10~30 个 `classesN.dex`**，方法总数超过百万。默认 JVM 堆内存极易在全局搜索时触发 `OutOfMemoryError` 或界面假死。

### 安装方式

```bash
# macOS
brew install jadx

# Ubuntu / Linux (推荐直接拉取官方最新 Release，支持 Java 17/21+)
JADX_VER="1.5.1"
wget https://github.com/skylot/jadx/releases/download/v${JADX_VER}/jadx-${JADX_VER}.zip
unzip jadx-${JADX_VER}.zip -d ~/tools/jadx
export PATH="$HOME/tools/jadx/bin:$PATH"
```

### JVM 大内存与 ZGC 调优

在启动 `jadx-gui` 或批量执行 `jadx` CLI 时，通过 `JAVA_OPTS` 分配充足内存并启用低延迟垃圾回收器 **ZGC**：

```bash
# 针对 16GB/32GB 内存开发机的推荐配置（写入 ~/.zshrc 或 ~/.bashrc）
export JAVA_OPTS="-Xmx12g -XX:+UseZGC -XX:+ZGenerational -Dfile.encoding=UTF-8"
jadx-gui target_app.apk
```

---

## 3. JADX-GUI 逆向实战高频快捷键与技巧

熟练掌握快捷键能将协议与加密定位效率提升数倍：

| 功能动作 | Windows / Linux | macOS | 实战用途 |
|---------|-----------------|-------|----------|
| **全局文本搜索** | `Ctrl + Shift + F` | `Cmd + Shift + F` | 搜索 API 路径（`"/api/v2/sign"`）、Header 名（`"X-Sign"`）、日志关键字 |
| **类/方法符号搜索** | `Ctrl + N` | `Cmd + O` | 快速定位 `Cipher`、`Mac`、`OkHttpClient`、`JNI_OnLoad` 关联类 |
| **查找交叉引用 (Xrefs)** | `X` | `X` | 追踪某个签名函数被谁调用、某个密钥常量在何处被读取 |
| **重命名符号** | `N` | `N` | 将混淆的 `a.b.c.a(String)` 重命名为 `SignUtil.calcHmac(String)` |
| **添加行内注释** | `;` | `;` | 记录参数含义或动态 Hook 抓到的明文样本（自动保存在 `.jadx` 项目文件中） |
| **复制为 Frida 片段** | `F` | `F` | 自动生成带完整重载类型签名的 Frida `Java.use(...)` Hook 代码 |
| **切换 Java / Smali / CFG** | 底部标签切换 / `Tab` | 底部标签切换 / `Tab` | 当 Java 伪代码丢失细节或反编译失败时立即对照原始 Smali 与控制流图 |

### 一键生成 Frida Hook 代码（`F` 键）

面对混淆后的内部类（如 `com.example.sec.a$b`）和复杂重载参数（如 `byte[]`, `java.util.Map`, `int`），手写 Frida `overload(...)` 极易出错。在方法名上按 **`F`** 键，JADX 会直接将精准模板复制到剪贴板：

```javascript
let b = Java.use("com.example.sec.a$b");
b["a"].overload('[B', 'java.util.Map', 'int').implementation = function (bArr, map, i) {
    console.log(`b.a is called: bArr=${bArr}, map=${map}, i=${i}`);
    let result = this["a"](bArr, map, i);
    console.log(`b.a result=${result}`);
    return result;
};
```

> **实战建议**：首次打开大型 APK 后，立即点击 **`File -> Save project`** 保存为 `.jadx` 工程文件。此后你的所有重命名（`N`）、注释（`;`）与书签都会持久化，不会在重启工具后丢失。

---

## 4. 内置反混淆引擎 (Deobfuscator) 深度配置

针对 ProGuard / R8 将类名与成员名全部压缩为 `a`, `b`, `c`（甚至利用大小写混淆 `O0o0O0`、关键字命名 `do`, `if`, `int` 或超长不可见 Unicode 字符）的场景，必须开启 JADX 的反混淆器。

### GUI 配置建议 (`File -> Preferences -> Deobfuscation`)
1. **勾选 `Enable deobfuscation`**：为冲突、非法或过短标识符分配全局唯一可读别名（如 `C0124a`、`f382b`、`m1024c`）。
2. **设置长度阈值**：
   - `Min length`: `3`（长度小于 3 的单字母/双字母符号全部重命名，消除同一个类里十几个 `a()` 重载的视觉灾难）。
   - `Max length`: `64`（截断恶意混淆器生成的数千字符超长标识符，防止撑爆 UI 和文件系统路径）。
3. **勾选 `Use source file name as class name alias`**：许多包虽然混淆了类名，但未在 R8 中剥离 `SourceFile` 调试属性（如 `class a` 顶部保留了 `/* compiled from: TokenSigner.java */`）。开启此项（设为 `If better` 或 `Always`）可直接一秒自动恢复大量真实业务类名！

### CLI 批量反编译与导出供 IDE / Ripgrep 检索

当你需要使用 `rg`（ripgrep）、VS Code 或结合 LLM Agent 对全量反编译代码做跨文件语义检索时，使用命令行导出完整工程：

```bash
jadx \
  --deobf \
  --deobf-min 3 \
  --deobf-max 64 \
  --deobf-use-sourcename \
  --show-bad-code \
  --threads-count 8 \
  --export-gradle \
  -d ./out_target_gradle \
  target_app.apk
```

关键参数解析：
- `--export-gradle`：直接生成可在 **Android Studio / IntelliJ IDEA** 中打开的完整 Gradle 工程结构，享受 IDE 强大的全局数据流分析（Dataflow to/from Here）。
- `--show-bad-code`：即使个别方法结构化失败，也强制输出尽力恢复的伪代码与底层指令注释，而不是直接留空。
- `--fallback` / `--decompilation-mode simple`：针对极端控制流混淆导致默认 `restructure` 模式卡死的方法，切换至不重构高级循环的线性模式。

---

## 5. `jadx-script`：基于 Kotlin 的静态自动化脱混淆实战

从 JADX 1.4+ 起内置了强大的 **`jadx-script`** 插件系统（支持在 GUI 中实时编辑并热重载运行 Kotlin 脚本），地位等同于 IDA 中的 IDAPython！

### 典型场景：批量解密编译期字符串加密

许多商业保护（如 StringFog、 Paranoid 或自研 Gradle ASM 插件）会将代码中的所有明文字符串替换为类似 `StrDecryptor.decrypt(new byte[]{...}, "key")` 的调用。与其用 Frida 动态跑覆盖率，不如直接写一段 `jadx-script` 在反编译 AST 阶段**静态把所有调用点原地替换回明文字符串**！

创建 `decrypt_strings.jadx.kts` 并加载到 JADX 项目中：

```kotlin
import jadx.api.plugins.input.data.annotations.EncodedValue
import jadx.core.dex.instructions.ConstStringNode
import jadx.core.dex.instructions.InvokeNode
import jadx.core.dex.nodes.MethodNode
import java.nio.charset.StandardCharsets
import java.util.Base64

val jadx = getJadxInstance()

// 示例解密逻辑：假设目标 App 使用 Base64 + XOR 0x5A 混淆了所有常量字符串
fun customDecrypt(cipherB64: String): String {
    val raw = Base64.getDecoder().decode(cipherB64)
    for (i in raw.indices) {
        raw[i] = (raw[i].toInt() xor 0x5A).toByte()
    }
    return String(raw, StandardCharsets.UTF_8)
}

// 注册自定义反编译 Pass，替换目标解密方法调用为明文常量
jadx.replace.insns { mth: MethodNode, insn ->
    if (insn is InvokeNode &&
        insn.callMth.declClass.fullName == "com.target.sec.StrGuard" &&
        insn.callMth.name == "dec" &&
        insn.argsCount == 1
    ) {
        // 提取传入的第一个常量字符串参数
        val argInsn = insn.getArg(0).assignInsn
        if (argInsn is ConstStringNode) {
            return@insns try {
                val plain = customDecrypt(argInsn.string)
                log.info { "[Decrypted] ${mth.fullName}: ${argInsn.string} -> $plain" }
                ConstStringNode(plain)
            } catch (e: Exception) {
                null
            }
        }
    }
    null
}
```

保存后在 GUI 中点击 **Run Script**，全工程原本密密麻麻的 `StrGuard.dec("...")` 会瞬间刷新为直观的 API 路径与 JSON 字段名，此时再按 `Ctrl + Shift + F` 即可畅通无阻地全局搜索！

---

## 6. 常见反 JADX 技巧与排障对策

商业壳与混淆器经常针对 JADX 的解析器构造畸形结构，以下是实战高频故障与破解对策：

| 现象 / 报错信息 | 底层成因 | 实战排障对策 |
|----------------|----------|--------------|
| 打开 APK 后核心业务类空缺，仅剩 `StubApp` / `WrapperApplication` | **DEX 整体加壳或类抽取壳**（真实 DEX 在运行时动态加载或指令被置为 `nop`） | 先参考 [应用加固识别](../../01-Recipes/Anti-Detection/app_hardening_identification.md) 与 [Frida 脱壳实战](../../01-Recipes/Unpacking/frida_unpacking_and_so_fixing.md) 从内存中 Dump 真实 DEX，再将所有 `.dex` 一并拖入 JADX（JADX 支持同时合并加载多个散装 DEX！） |
| 方法顶部提示 `Method dump skipped, instructions count: 24500` | 方法字节码过大超过默认反编译上限，或被插入海量垃圾指令膨胀 | 在 Preferences 中调大 `Method instructions limit`，或在方法右键菜单选择 **Decompilation mode -> Simple** |
| 报错 `JadxRuntimeException: Cross block dominator not found` 或 `Try/catch wrap failed` | **异常表花指令（Fake Try-Catch）**与不可约跳转环故意破坏 `RegionMaker` | 1. 勾选 Preferences 中的 `Show inconsistent code`；<br>2. 切换到该方法底部的 **Smali** 标签页直接阅读字节码，或右键选择 **Simple mode** 查看无嵌套的平铺伪代码 |
| 搜索不到明确存在的 URL 或协议关键字 | 1. 字符串在 Native SO 中拼接；<br>2. 字符串被拆为 `char[]` / `byte[]` 或自定义算法加密；<br>3. 存放在 `res/values/strings.xml` 或 `assets/` 配置中 | 1. 搜索搜索框勾选 **Resource** 一并扫描 XML；<br>2. 用上方 `jadx-script` 静态还原字符串，或用 Frida Hook `StringBuilder.toString()` 动态捕获 |
| 遇到 `native` 关键字声明的方法：`private native String sign(byte[] data);` | 核心签名逻辑已下沉至 C/C++ `.so` 动态库 | 1. 在该类中查找 `System.loadLibrary("xxx")` 确定目标 `libxxx.so`；<br>2. 按 `F` 复制 JNI 方法全路径，结合 [IDA Pro](ida_pro_guide.md) 或 [Ghidra](ghidra_guide.md) 分析静态导出符号 `Java_com_...` 或 `JNI_OnLoad` 中的 `RegisterNatives` 表 |

---

## 7. JADX 动态调试 (JDWP) 实战联动

自 JADX 1.4+ 起，GUI 已原生内置基于 **JDWP (Java Debug Wire Protocol)** 的无源码 Smali 单步调试器，无需导出项目到 Android Studio 即可直接在反编译视图下断点：

1. **开启设备全局可调试属性**（无需重打包 APK 破坏签名校验！）：
   - 使用 Magisk `resetprop`：
     ```bash
     adb shell su -c "resetprop ro.debuggable 1 && stop && start"
     ```
2. **以等待调试模式启动目标 App**：
   ```bash
   adb shell am set-debug-app -w com.target.app
   # 手动点击图标或通过 am start 拉起应用，屏幕弹出 "Waiting For Debugger"
   ```
3. **在 JADX-GUI 中附加进程**：
   - 打开目标 APK，切换到目标方法的 **Smali** 视图，在关键行号左侧点击打上红点断点。
   - 点击工具栏的 **Debug（虫子图标）**，在进程列表中选中 `com.target.app` 并点击 Attach。
   - 触发业务操作，JADX 将实时停在断点处，右侧面板可直接检视所有 `v0..vN` / `p0..pN` 寄存器中的对象实例、数组内容与调用栈！

---

## 实战演练场：从零构造并静态+动态还原一个混淆签名模块

为了让读者无需下载任何第三方商业 APK 即可在本地完整走通 **“DEX 编译 → `--deobf` 标识符归一化 → `jadx-script` AST 静态字符串脱密 → `F` 键一键生成 Frida Hook 动态抓参”** 的全链路闭环，我们用 30 秒在本地自制一个高度浓缩真实大厂特征（单字母内部类、复杂方法重载、`native` 边界回退、Base64+XOR 编译期字符串加密）的实战靶标。

### Step 0：30 秒本地自制混淆样本 `classes.dex`

创建工作目录并写入如下自包含源码 `com/demo/sec/MiniSignDemo.java`：

```java
package com.demo.sec;

import java.nio.charset.StandardCharsets;
import java.util.Base64;
import java.util.LinkedHashMap;
import java.util.Map;
import java.util.TreeMap;
import javax.crypto.Mac;
import javax.crypto.spec.SecretKeySpec;

public class MiniSignDemo {

    // 模拟 StringFog / 自研 ASM 插件注入的字符串解密器：Base64 + XOR 0x5A
    public static class StrGuard {
        public static String dec(String cipherB64) {
            byte[] raw = Base64.getDecoder().decode(cipherB64);
            for (int i = 0; i < raw.length; i++) {
                raw[i] = (byte) (raw[i] ^ 0x5A);
            }
            return new String(raw, StandardCharsets.UTF_8);
        }
    }

    // 模拟 ProGuard/R8 压缩后的单字母内部类 + 同名重载方法 + Native 边界
    public static class a {
        // 密文对应明文: "/api/v2/order/checkout"
        private static final String f1a = StrGuard.dec("dTsqM3UsaHU1KD4/KHU5Mj85MTUvLg==");
        // 密文对应明文: "X-Mini-Sign"
        private static final String f2b = StrGuard.dec("AncXMzQzdwkzPTQ=");
        // 密文对应明文: "sk_prod_9f8e7d6c5b4a"
        private static final String f3c = StrGuard.dec("KTEFKig1PgVjPGI/bT5sOW84bjs=");

        // 干扰重载 1：简单字符串版（旧版废弃接口）
        public static String calcSign(String legacyBody) {
            return "LEGACY_" + Integer.toHexString(legacyBody.hashCode());
        }

        // 核心重载 2：真实网关签名入口 (byte[], Map, int)
        public static String calcSign(byte[] payload, Map<String, String> headers, int version) {
            String apiPath = StrGuard.dec("dTsqM3UsaHU1KD4/KHU5Mj85MTUvLg==");
            String secret = StrGuard.dec("KTEFKig1PgVjPGI/bT5sOW84bjs=");

            TreeMap<String, String> sorted = new TreeMap<>(headers);
            StringBuilder canonical = new StringBuilder();
            canonical.append("v=").append(version).append("&path=").append(apiPath);
            for (Map.Entry<String, String> entry : sorted.entrySet()) {
                canonical.append('&').append(entry.getKey()).append('=').append(entry.getValue());
            }
            canonical.append("&body=").append(new String(payload, StandardCharsets.UTF_8));

            byte[] data = canonical.toString().getBytes(StandardCharsets.UTF_8);
            byte[] digest;
            try {
                // 优先尝试调用 Native SO 签名，未加载 SO 时自动回退到标准 HmacSHA256
                digest = nativeSign(data, secret);
            } catch (UnsatisfiedLinkError e) {
                digest = fallbackHmac(data, secret);
            }
            return StrGuard.dec("AncXMzQzdwkzPTQ=") + ": " + toHex(digest);
        }

        // Native 签名边界声明（JADX 中定位 JNI 层的典型路标）
        private static native byte[] nativeSign(byte[] data, String secret);

        private static byte[] fallbackHmac(byte[] data, String secret) {
            try {
                Mac mac = Mac.getInstance("HmacSHA256");
                mac.init(new SecretKeySpec(secret.getBytes(StandardCharsets.UTF_8), "HmacSHA256"));
                return mac.doFinal(data);
            } catch (Exception ex) {
                throw new RuntimeException(ex);
            }
        }

        private static String toHex(byte[] bytes) {
            StringBuilder sb = new StringBuilder(bytes.length * 2);
            for (byte b : bytes) {
                sb.append(String.format("%02x", b & 0xFF));
            }
            return sb.toString();
        }
    }

    public static void main(String[] args) throws InterruptedException {
        Map<String, String> hdrs = new LinkedHashMap<>();
        hdrs.put("uid", "10086");
        hdrs.put("ts", "1766534400");
        byte[] body = "{\"sku\":\"VIP_YEAR\",\"amount\":19900}".getBytes(StandardCharsets.UTF_8);

        String headerLine = a.calcSign(body, hdrs, 2);
        System.out.println("[MiniSignDemo] Generated -> " + headerLine);
    }
}
```

使用系统自带的 `javac` 与 Android SDK Build-Tools 中的 `d8` 编译器，一键生成标准的 `classes.dex`：

```bash
mkdir -p ~/jadx_lab/com/demo/sec && cd ~/jadx_lab
# 将上方代码保存至 com/demo/sec/MiniSignDemo.java 后执行编译：
javac --release 8 com/demo/sec/MiniSignDemo.java

# 查找本机 Android SDK 中的 d8（若已加入 PATH 可直接调用 d8）
D8_BIN=$(find "${ANDROID_HOME:-$HOME/Android/Sdk}/build-tools" -name d8 | sort -V | tail -n 1)
"$D8_BIN" --min-api 26 --output . com/demo/sec/*.class

ls -lh classes.dex
# 预期输出：-rw-r--r-- 1 user user 3.8K Dec 24 00:10 classes.dex
```

---

### Step (a)：使用 `--deobf` 加载 `classes.dex` 并观察反混淆映射

现在假设我们手头只有这一个黑盒 `classes.dex`。如果我们直接不带参数打开，按 `Ctrl + Shift + F` 搜索 `"/api/v2/order/checkout"` 或 `"X-Mini-Sign"` 将**一无所获**，且内部类名为极易混淆的单字母 `a`。

先执行带反混淆参数的 CLI 反编译（或在 `jadx-gui classes.dex` 中开启 `Preferences -> Deobfuscation`，设置 `Min length = 3`）：

```bash
jadx \
  --deobf \
  --deobf-min 3 \
  --deobf-max 64 \
  --deobf-use-sourcename \
  -d ./out_step_a \
  classes.dex
```

查看生成的目录与符号重命名映射文件 `classes.jobf`：

```text
out_step_a/
├── classes.jobf                          # JADX 自动生成的持久化反混淆映射表
└── sources/com/demo/sec/
    └── MiniSignDemo.java                 # 内部类 `a` 已被重命名为全局唯一可读别名 `C0000a`
```

打开 `out_step_a/sources/com/demo/sec/MiniSignDemo.java`，你会看到单字母内部类 `a` 被规范化为 `C0000a`，消除了短名符号冲突；但此时核心常量与 API 路径仍然被 `StrGuard.dec(...)` 包裹。

---

### Step (b)：运行 `jadx-script` 静态还原加密字符串（Before vs. After 对比）

接下来我们在不启动模拟器、不跑任何动态代码的前提下，直接用 `jadx-script` 把所有 `StrGuard.dec("...")` 在反编译 AST 层原地替换为明文常量！

在工作目录创建 `decrypt_mini_sign.jadx.kts`：

```kotlin
import jadx.core.dex.instructions.ConstStringNode
import jadx.core.dex.instructions.InvokeNode
import jadx.core.dex.nodes.MethodNode
import java.nio.charset.StandardCharsets
import java.util.Base64

val jadx = getJadxInstance()

fun decodeXor5A(cipherB64: String): String {
    val raw = Base64.getDecoder().decode(cipherB64)
    for (i in raw.indices) {
        raw[i] = (raw[i].toInt() xor 0x5A).toByte()
    }
    return String(raw, StandardCharsets.UTF_8)
}

jadx.replace.insns { mth: MethodNode, insn ->
    if (insn is InvokeNode &&
        insn.callMth.declClass.fullName == "com.demo.sec.MiniSignDemo\$StrGuard" &&
        insn.callMth.name == "dec" &&
        insn.argsCount == 1
    ) {
        val argInsn = insn.getArg(0).assignInsn
        if (argInsn is ConstStringNode) {
            return@insns try {
                val plain = decodeXor5A(argInsn.string)
                log.info { "[MiniSign-Decrypted] ${mth.name}: ${argInsn.string} -> \"$plain\"" }
                ConstStringNode(plain)
            } catch (e: Exception) {
                null
            }
        }
    }
    null
}
```

通过 CLI 挂载脚本重新导出（或在 `jadx-gui` 左侧树右键 `Scripts -> Add scripts` 载入 `decrypt_mini_sign.jadx.kts` 后点击顶部 **Run**）：

```bash
jadx --deobf --deobf-min 3 -d ./out_step_b decrypt_mini_sign.jadx.kts classes.dex
```

终端会立刻打印出每一处被静态折叠的密文日志，对比 `out_step_a`（还原前）与 `out_step_b`（还原后）的反编译伪代码差异一目了然：

```java
// ==================== 【还原前 Before：out_step_a】 ====================
public static class C0000a {
    private static final String f1a = StrGuard.dec("dTsqM3UsaHU1KD4/KHU5Mj85MTUvLg==");
    private static final String f2b = StrGuard.dec("AncXMzQzdwkzPTQ=");
    private static final String f3c = StrGuard.dec("KTEFKig1PgVjPGI/bT5sOW84bjs=");

    public static String calcSign(byte[] payload, Map<String, String> headers, int version) {
        String apiPath = StrGuard.dec("dTsqM3UsaHU1KD4/KHU5Mj85MTUvLg==");
        String secret = StrGuard.dec("KTEFKig1PgVjPGI/bT5sOW84bjs=");
        // ... 中间拼接逻辑 ...
        return StrGuard.dec("AncXMzQzdwkzPTQ=") + ": " + toHex(digest);
    }
}

// ==================== 【还原后 After：out_step_b】 =====================
public static class C0000a {
    private static final String f1a = "/api/v2/order/checkout";
    private static final String f2b = "X-Mini-Sign";
    private static final String f3c = "sk_prod_9f8e7d6c5b4a";

    public static String calcSign(byte[] payload, Map<String, String> headers, int version) {
        String apiPath = "/api/v2/order/checkout";
        String secret = "sk_prod_9f8e7d6c5b4a";
        // ... 中间拼接逻辑 ...
        return "X-Mini-Sign: " + toHex(digest);
    }
}
```

> **效果立竿见影**：不仅是方法体内的局部变量，连 `<clinit>` 静态字段初始化以及字符串常量折叠（`"X-Mini-Sign" + ": "` 直接被 JADX 二次折叠为 `"X-Mini-Sign: "`）都在一次反编译 Pass 中自动完成！此时按 `Ctrl + Shift + F` 搜索 `checkout` 或 `X-Mini-Sign` 可秒级命中核心签名类。

---

### Step (c)：按 `F` 键一键生成精准重载 Frida Hook 并验证动态输出

在 `jadx-gui` 中把光标停留在第二个重载方法 `calcSign(byte[] payload, Map<String, String> headers, int version)` 上，按下键盘 **`F`** 键。注意 JADX 会自动使用**底层原始字节码类名 `com.demo.sec.MiniSignDemo$a`**（而非仅供视觉阅读的反混淆别名 `C0000a`！）以及精准的 JNI 数组描述符 `'[B'` 生成骨架。

我们将剪贴板中的代码保存为 `hook_minisign.js`，并补上两行 `byte[]` 转 UTF-8 字符串与 `Map` 打印逻辑：

```javascript
// hook_minisign.js —— 由 JADX `F` 键骨架扩展
Java.perform(function () {
    const JString = Java.use("java.lang.String");
    let a = Java.use("com.demo.sec.MiniSignDemo$a");

    a["calcSign"].overload('[B', 'java.util.Map', 'int').implementation = function (bArr, map, i) {
        const bodyUtf8 = JString.$new(bArr, "UTF-8");
        console.log("\n[+] Hit MiniSignDemo$a.calcSign([B, Map, int)!");
        console.log(`    version : ${i}`);
        console.log(`    headers : ${map.toString()}`);
        console.log(`    payload : ${bodyUtf8}`);

        let result = this["calcSign"](bArr, map, i);
        console.log(`    result  => ${result}`);
        return result;
    };
});
```

无需打包 APK！只要连接任意一台开启了 `frida-server` 的 Android 设备或模拟器，直接通过系统自带的 `app_process` 即可挂载并执行这个 `classes.dex`：

```bash
# 1. 推送自制 classes.dex 到设备临时目录
adb push classes.dex /data/local/tmp/

# 2. 使用 Frida Spawn 模式拉起 app_process 运行 MiniSignDemo 并注入脚本
frida -U -f /system/bin/app_process64 -l hook_minisign.js --no-pause \
  -- -- /data/local/tmp com.demo.sec.MiniSignDemo
# （也可在 adb shell 中设置 CLASSPATH=/data/local/tmp/classes.dex 循环运行并通过 frida -U -n app_process64 附加）
```

预期终端输出验证如下：

```text
[+] Hit MiniSignDemo$a.calcSign([B, Map, int)!
    version : 2
    headers : {uid=10086, ts=1766534400}
    payload : {"sku":"VIP_YEAR","amount":19900}
    result  => X-Mini-Sign: 02b635d0982bcdf4b02be3d94985a757affdacd5f1564be6ca178277845165f2

[MiniSignDemo] Generated -> X-Mini-Sign: 02b635d0982bcdf4b02be3d94985a757affdacd5f1564be6ca178277845165f2
```

---

### 读者自检清单 (Verification Checklist)

完成上述演练后，请对照以下清单确认你已彻底掌握 JADX 的核心武库：

- [ ] **编译与加载闭环**：成功使用 `javac` + `d8` 生成 `classes.dex`，并在 `jadx-gui` 中将其另存为 `.jadx` 工程文件。
- [ ] **反混淆符号区分**：开启 `--deobf --deobf-min 3` 后，确认单字母类 `a` 在伪代码中显示为可读别名（如 `C0000a`），同时理解其底层真实 JVM 类名仍为 `com.demo.sec.MiniSignDemo$a`。
- [ ] **AST 静态脱密**：成功运行 `decrypt_mini_sign.jadx.kts`，能在全局文本搜索（`Ctrl + Shift + F`）中直接搜到 `"/api/v2/order/checkout"` 与密钥 `"sk_prod_9f8e7d6c5b4a"`。
- [ ] **重载签名零失误**：使用 `F` 键在两个同名 `calcSign` 方法上分别生成 Frida 代码，观察 `overload('java.lang.String')` 与 `overload('[B', 'java.util.Map', 'int')` 的参数描述符差异。
- [ ] **Native 边界识别**：在反编译代码中定位到 `private static native byte[] nativeSign(byte[], String)`，理解真实 App 中遇到此类声明时为何需要紧接着检索 `System.loadLibrary` 并移交 IDA/Ghidra 分析。

---

## 相关章节

> **💡 思路一句话**：静态看全局结构（JADX 搜索定位 + 交叉引用），动态看运行时数据（`F` 键一键生成 Frida Hook 或开启 Smali 断点），Native 边界移交 IDA/Ghidra —— 这是 Android 逆向最高效的黄金三角。

- **[静态分析深入](../../01-Recipes/Analysis/static_analysis_deep_dive.md)** - 构建完整静态代码审计思维
- **[Frida 使用指南](../Dynamic/frida_guide.md)** - 利用 JADX 生成的代码片段实施运行时插桩
- **[IDA Pro 指南](ida_pro_guide.md)** 与 **[Ghidra 指南](ghidra_guide.md)** - 接力分析 JADX 中定位到的 `native` 方法
- **[JNI 开发原理](../../01-Recipes/Native/jni_development.md)** - 掌握 Java 与 Native 层的类型签名映射规则
