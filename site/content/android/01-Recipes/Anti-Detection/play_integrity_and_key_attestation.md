---
title: "Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗"
date: 2026-12-22
type: posts
tags: ["Android", "Play Integrity", "Key Attestation", "TEE", "Root检测", "反检测", "KernelSU"]
weight: 25
---

# Play Integrity 与硬件密钥证明 (Key Attestation) 深度对抗

> **📚 前置知识**
>
> 阅读本配方前，建议先掌握以下系统底层知识：
>
> - **[Android 版本安全演进全景](../../04-Reference/Foundations/android_version_security_evolution.md)** - 理解 Verified Boot (AVB) 与硬件安全模块演进
> - **[Boot Image 与 GKI](../../04-Reference/Foundations/boot_image_and_gki.md)** 与 **[KernelSU 内部原理](../../02-Tools/Dynamic/kernelsu_internals.md)** - 理解解锁 Bootloader 与内核态 Root 机制

在早期的 Android 逆向对抗中，隐藏 Root 只需要重命名 `su` 二进制、Hook `File.exists()` 或开启 MagiskHide（Mount Namespace 卸载挂载点）。然而自 Google 正式废弃 **SafetyNet Attestation** 并全面强制推行 **Play Integrity API** 与 **Android Hardware Key Attestation（硬件密钥证明）** 以来，海外金融银行、政务应用、头部手游以及国内高强度风控大厂均已将信任锚点从“用户态文件系统”下沉到了 **TEE（可信执行环境，如 ARM TrustZone）与独立安全芯片（StrongBox，如 Google Titan M2）**。

本章将从底层密码学信任链出发，彻底讲透现代 Android 设备完整性校验的运作机制、ASN.1 证书链取证分析方法，以及当前攻防双方的核心技术博弈。

---

## 1. 从 SafetyNet 到 Play Integrity API 的演进

Google Play Integrity API 通过 Google Play 服务（GMS `com.google.android.gms`）采集设备信号并结合云端风控与硬件密钥证明，向业务方后端签发加密的完整性裁决书（Integrity Verdict JWT），核心分为三个递进等级：

| 完整性等级字段 | 英文标识 | 判定门槛与底层依据 | 典型强制应用类型 |
|---------------|---------|-------------------|-----------------|
| **基础完整性** | `MEETS_BASIC_INTEGRITY` | 软件层环境检查：无明显模拟器特征、无公开暴露的 Root/Hook 痕迹，允许解锁 Bootloader 或自编译系统 | 普通社交、资讯、泛娱乐应用 |
| **设备完整性** | `MEETS_DEVICE_INTEGRITY` | 通过 Google 认证的真机环境；在 **Android 13+ 新规范**下，默认要求提供由 **TEE 硬件签发且 Bootloader 处于锁定（Locked）状态** 的密钥证明（旧机型存在软件降级窗口） | 跨境电商、主流手游、移动支付、流媒体高画质 DRM |
| **强完整性** | `MEETS_STRONG_INTEGRITY` | 强制要求 **硬件级（TEE 或 StrongBox）Key Attestation**，证实 Bootloader 已锁定、Verified Boot 状态为 `GREEN`（官方原厂签名镜像），且最近一年内的安全补丁级别达标 | 银行核心交易、数字货币钱包、企业零信任终端、政务身份 App |

---

## 2. 核心基石：Android Hardware Key Attestation 原理

为什么哪怕你用 KernelSU 甚至自己编译内核抹掉了用户态一切 Root 痕迹，银行 App 甚至**不依赖 Google Play 服务**也能一眼识破你的手机解了 BL 锁（Bootloader Unlocked）？答案就是 **Android Keystore Key Attestation**！

### 硬件信任链工作流程

```mermaid
sequenceDiagram
    participant Server as 业务风控后端
    participant App as 客户端 App
    participant KS as Android Keystore (keystore2)
    participant TEE as TEE / KeyMint (TrustZone / StrongBox)

    Server->>App: 1. 下发随机防重放质询值 Challenge (Nonce)
    App->>KS: 2. KeyGenParameterSpec.Builder.setAttestationChallenge(nonce)
    KS->>TEE: 3. IPC 请求生成密钥对并附带硬件环境度量
    Note over TEE: 读取熔丝/Bootloader 通过 SMC 传入的<br/>deviceLocked + verifiedBootState + OS PatchLevel<br/>使用出厂烧录在芯片内的私钥签发 X.509 证书
    TEE-->>App: 4. 返回 X.509 证书链 [Leaf, Intermediate..., Google Hardware Root CA]
    App->>Server: 5. 上传完整证书链
    Note over Server: 6. 校验根证书是否为 Google 官方硬件根<br/>校验 Nonce 一致性 & CRL 吊销列表<br/>解析 Leaf 证书 OID 1.3.6.1.4.1.11129.2.1.17
```

**关键致命点**：
手机开机启动的第一阶段，**Bootloader** 在移交控制权给 Linux 内核**之前**，就已经通过安全监控调用（SMC）将当前是否解锁（`deviceLocked`）、启动镜像哈希（`verifiedBootHash`）以及校验状态（`GREEN` / `YELLOW` / `ORANGE`）写入了 **TrustZone (TEE)** 隔离内存并锁死。此后即便 Linux 内核拥有最高 `root` 权限，也无法篡改 TEE 内部寄存器状态，更拿不到芯片出厂熔断保护的硬件证明私钥！

---

## 3. X.509 密钥证明扩展结构深度解剖

当客户端调用 `KeyStore.getCertificateChain("alias")` 时，返回的数组第 0 张证书（叶子证书 Leaf Certificate）中包含了一个专门的 ASN.1 扩展字段，其 **OID 为 `1.3.6.1.4.1.11129.2.1.17`**。

### 核心 ASN.1 结构（`KeyDescription`）

```text
KeyDescription ::= SEQUENCE {
    attestationVersion         INTEGER,           -- 证明版本 (如 KeyMint 1.0/2.0/3.0 -> 100/200/300)
    attestationSecurityLevel   SecurityLevel,     -- Software(0) / TrustedEnvironment(1) / StrongBox(2)
    keyMintVersion             INTEGER,
    keyMintSecurityLevel       SecurityLevel,
    attestationChallenge       OCTET STRING,      -- 服务端下发的防重放 Nonce！
    uniqueId                   OCTET STRING,
    softwareEnforced           AuthorizationList, -- keystore2 软件层记录的属性（可被系统层篡改）
    hardwareEnforced           AuthorizationList  -- TEE/StrongBox 硬件强制背书的属性（不可伪造！）
}
```

而在 `hardwareEnforced` 的 `[704] rootOfTrust` 字段中，赤裸裸地记录着设备的死穴：

```text
RootOfTrust ::= SEQUENCE {
    verifiedBootKey            OCTET STRING,      -- OEM 公钥哈希
    deviceLocked               BOOLEAN,           -- false = 已解锁 Bootloader！(风控直接拉黑)
    verifiedBootState          VerifiedBootState, -- Verified(0/GREEN), SelfSigned(1/YELLOW), Unverified(2/ORANGE)
    verifiedBootHash           OCTET STRING       -- VBMeta 分区完整哈希
}
```

### 实战脚本：在目标 App 中使用 Frida 捕获并审计 Key Attestation 调用

在逆向分析某金融或海外大厂 App 时，第一步是判断它**是否启用了本地或服务端 Key Attestation**：

```javascript
// hook_key_attestation.js — 监控 App 是否发起硬件密钥证明
Java.perform(function () {
    const Builder = Java.use("android.security.keystore.KeyGenParameterSpec$Builder");

    Builder.setAttestationChallenge.implementation = function (challenge) {
        const hex = Array.from(new Uint8Array(Java.array('byte', challenge)))
            .map(b => ('0' + (b & 0xFF).toString(16)).slice(-2))
            .join('');
        console.log("\n[!] 捕获到 Key Attestation 质询调用!");
        console.log("    Challenge (Hex): " + hex);
        console.log("    调用栈:\n" + Java.use("android.util.Log")
            .getStackTraceString(Java.use("java.lang.Throwable").$new()));
        return this.setAttestationChallenge(challenge);
    };

    const KeyStore = Java.use("java.security.KeyStore");
    KeyStore.getCertificateChain.implementation = function (alias) {
        const chain = this.getCertificateChain(alias);
        if (chain !== null && chain.length > 1) {
            console.log(`[+] KeyStore.getCertificateChain("${alias}") -> 证书链长度: ${chain.length}`);
            const X509Cert = Java.use("java.security.cert.X509Certificate");
            const leaf = Java.cast(chain[0], X509Cert);
            const extBytes = leaf.getExtensionValue("1.3.6.1.4.1.11129.2.1.17");
            if (extBytes !== null) {
                console.log("    [!] 确认包含 Android Key Attestation 扩展 (OID 1.3.6.1.4.1.11129.2.1.17)!");
            }
        }
        return chain;
    };
});
```

### 使用 Python 解析导出的证明证书

如果你从抓包报文或内存 Dump 中拿到了客户端上传的 PEM/DER 证书，可用 Python `asn1crypto` / `cryptography` 快速核验其中的 `RootOfTrust` 状态：

```python
from cryptography import x509
from cryptography.hazmat.primitives import serialization

ATTESTATION_OID = x509.ObjectIdentifier("1.3.6.1.4.1.11129.2.1.17")

def inspect_attestation_cert(pem_data: bytes):
    cert = x509.load_pem_x509_certificate(pem_data)
    print(f"Subject: {cert.subject}")
    print(f"Issuer : {cert.issuer}")
    try:
        ext = cert.extensions.get_extension_for_oid(ATTESTATION_OID)
        raw_asn1 = ext.value.value
        print(f"[+] 发现 Key Attestation 扩展，原始 DER 长度: {len(raw_asn1)} bytes")
        # 可结合 pyasn1 按上方 KeyDescription Schema 解码 attestationSecurityLevel 与 RootOfTrust
    except x509.ExtensionNotFound:
        print("[-] 该证书不包含硬件证明扩展")
```

---

## 4. 攻防博弈全景：如何对抗与如何检测？

围绕 Play Integrity 与 Key Attestation，Android 攻防社区演化出了清晰的四层技术路线：

### 路线一：本地校验绕过（客户端自验型 App）
部分 App **并未将证书链发回业务后端**，而是在本地 Java/SO 层直接解析 `1.3.6.1.4.1.11129.2.1.17` 检查 `deviceLocked == true`。
- **突破方法**：使用 Frida / LSPosed Hook `X509Certificate.getExtensionValue()` 或目标 Native ASN.1 解析函数，直接篡改解析后的布尔结构体返回值。
- **局限性**：一旦证书链在**服务端**结合随机 `Challenge` 与 Google Root CA 公钥做密码学验签，客户端单方面修改证书任何 1 比特都会导致服务端数字签名校验直接失败！

### 路线二：协议降级欺骗（PlayIntegrityFix / PIF 原理）
针对 **Google Play Integrity (`MEETS_DEVICE_INTEGRITY`)**：早期或特定旧款出厂设备（或特定系统指纹组合）由于历史硬件兼容性问题，GMS 在调用硬件证明遇到特定异常（如 `ProviderException`）并匹配特定老机型 `Build.FINGERPRINT` 时，会回退到软件信号评估。
- **工作原理**：仅针对 GMS 的不稳定验证进程（`com.google.android.gms.unstable`）注入 Zygisk 模块，伪造特定受信任机型的 `Build.*` 属性与系统特征，并拦截硬件 Keystore 调用强制触发软件回退路径。
- **防御演进**：Google 已在 2025 年起对 Android 13+ 全面收紧软件回退通道，导致纯指纹伪造（PIF）最高仅能满足旧规范或 `BASIC`，无法通过要求硬件背书的新版 `DEVICE` 与 `STRONG` 判定。

### 路线三：系统服务层证书链签发接管（TrickyStore / `keystore2` 劫持原理）
为什么用户态服务 `keystore2`（`/system/bin/keystore2`）成为现代对抗的核心焦点？
- **架构位置**：所有普通 App（包括 GMS）都无权直接与 TrustZone 通信，必须通过 Binder IPC 请求系统守护进程 `keystore2` 代为调用 KeyMint HAL。
- **技术原理**：在系统级截获 `keystore2` 的 Binder 密钥生成与证书签发流程——若存在未进入 Google 官方 CRL（证书吊销列表：`https://android.googleapis.com/attestation/status`）的有效硬件密钥盒（Keybox）或软件模拟签发栈，在软件层使用对应私钥按请求中的真实 `attestationChallenge` 动态签发 `deviceLocked = true`、`verifiedBootState = Verified(0)` 的 X.509 叶子证书链并返回给调用方。
- **风控反制手段**：
  1. **实时同步 Google 官方 CRL 吊销列表**：Google 持续追踪并批量拉黑泄漏的厂商 Keybox 序列号。
  2. **交叉核验机型属性与证书属性一致性**：检查证书 `AuthorizationList` 中的 `[710..717]`（硬件证明的 `Brand`、`Device`、`Product`、`Model`、`OSVersion`、`PatchLevel`）是否与客户端上报的设备指纹完全吻合——若客户端自称 Pixel 9 (Android 15)，证书硬件扩展却显示某旧款电视盒子型号，风控立即判定为环境伪造！
  3. **结合 TEE 损坏设备黑名单与行为风控**：统计同一中级证书（Intermediate CA）在全网关联的设备账号密度，识别共享证书异常聚集。

### 路线四：隐藏 Root 与注入痕迹的基础配套（Zygisk / KernelSU + Shamiko / Zygisk Assistant）
即便硬件证明过关，如果用户态暴露了挂载点或 Zygisk 内存痕迹，`BASIC_INTEGRITY` 依然会失败。现代标准基线环境配置需满足：
1. **内核态 Root 优先**：优先选用 **KernelSU / APatch**（默认仅对白名单 App 暴露 `su`，对普通 UID 进程在内核态直接不可见），搭配 SUSFS 隐藏挂载表（`/proc/self/mountinfo`）。
2. **Zygote 内存清理**：若使用 Zygisk，务必配合卸载隐藏模块彻底清理目标 App 进程中的 Zygisk 共享库映射、匿名可执行内存页与 `LD_PRELOAD`/属性残留。
3. **关闭显式调试开关**：对高敏风控 App 隐藏开发者选项（`Settings.Global.ADB_ENABLED`、`DEVELOPMENT_SETTINGS_ENABLED`）与无障碍服务列表。

---

## 5. 防御与逆向排查速查清单

当目标 App 报“环境异常 / 设备不受信任 / Play Integrity 校验失败”时，按以下漏斗逐层定位：

```text
[第 1 层：用户态常规环境检测]
  ├─ 检查 su / Magisk / Busybox 文件路径、/proc/self/mounts (OverlayFS / tmpfs)
  ├─ 检查 Settings.Global (adb_enabled) 与包列表 (LSPosed Manager / Termux 等)
  └─ 定位手段：Frida / eBPF 追踪 openat、access、__system_property_get

[第 2 层：进程内存与注入检测]
  ├─ 检查 /proc/self/maps 匿名 r-xp 内存段、libc Inline Hook 校验和、线程名 (gmain/gdbus)
  └─ 定位手段：切换至无注入的 eBPF (uprobe) 或内核态断点观察系统调用

[第 3 层：Key Attestation 硬件证明]
  ├─ 监控 KeyGenParameterSpec$Builder.setAttestationChallenge 或 keystore2 Binder 调用
  ├─ 判断是「客户端本地验签」还是「上传证书链至业务服务端验签」
  └─ 检查证书 OID 1.3.6.1.4.1.11129.2.1.17 中的 deviceLocked 与机型字段一致性

[第 4 层：Google Play Integrity 云端裁决]
  ├─ 监控 com.google.android.play.core.integrity.IntegrityManager 调用
  └─ 使用 Play Integrity API Checker 先确认基础环境达到 BASIC / DEVICE / STRONG 哪一级
```

---

## 6. 策略总结与关联章节

> **💡 思路一句话**：对付现代完整性风控，核心是分清**“谁在做验签裁决”**——本地自验可直接在调用点 Hook 欺骗返回值；服务端验签与 Play Integrity 则取决于 `keystore2` 签发链的有效性、CRL 未吊销状态以及证书内硬件型号属性与设备指纹的严格自洽。

- **[设备指纹技术深度解析与绕过策略](./device_fingerprinting_and_bypass.md)** - 确保软硬件指纹与证明属性前后一致
- **[绕过 App 对 Frida 的检测](./frida_anti_debugging.md)** 与 **[绕过 App 对 Xposed 的检测](./xposed_anti_debugging.md)** - 扫清用户态注入暴露点
- **[KernelSU 内部原理](../../02-Tools/Dynamic/kernelsu_internals.md)** 与 **[Magisk 与 LSPosed 内部原理](../../04-Reference/Advanced/magisk_lsposed_internals.md)** - 深入理解现代 Root 框架的隔离边界
