---
title: "环境配置"
date: 2024-04-22
lastmod: 2026-12-22
type: posts
tags: ["入门", "Frida", "Android", "KernelSU", "Magisk", "抓包", "JADX"]
weight: 10
---

# 环境配置指南

工欲善其事，必先利其器。一套配置得当、隐蔽稳定的 Android 逆向工作台可以帮你避开 80% 的“抓不到包、注入即闪退”环境坑。本指南覆盖 PC 端工具链、测试设备与现代 Root 选型、Frida 部署以及 **Android 7–15 系统级 HTTPS 证书挂载**完整方案。

---

## 1. PC 端核心工具链安装清单

建议在 macOS 或 Linux（Ubuntu 22.04/24.04）下搭建主力分析环境（Windows 推荐搭配 WSL2 + Windows 端 GUI）：

| 工具类别 | 工具名称 | 用途说明 | 快速安装命令 (macOS / Linux) |
|---------|---------|---------|----------------------------|
| **设备通信** | **ADB (`platform-tools`)** | 设备连接、Shell、端口转发、传文件 | `brew install android-platform-tools` / `sudo apt install adb` |
| **动态插桩** | **Frida & Objection** | Java / Native 运行时 Hook 与内存漫游 | `pip install frida-tools objection` |
| **DEX 反编译** | **[JADX](../../02-Tools/Static/jadx_guide.md)** | APK / DEX 反编译为 Java 源码首选工具 | `brew install jadx` 或下载 GitHub Release |
| **资源解重包** | **Apktool** | 解码 `AndroidManifest.xml`、Smali 修改与重打包 | `brew install apktool` |
| **Native 逆向** | **[IDA Pro](../../02-Tools/Static/ida_pro_guide.md) / [Ghidra](../../02-Tools/Static/ghidra_guide.md)** | ARM/ARM64 `.so` 动态库反汇编与 F5 伪代码分析 | 官网/GitHub 下载（Ghidra 需 JDK 21+） |
| **网络抓包** | **Mitmproxy / Burp / Wireshark** | HTTP(S) 中间人拦截与底层 TCP/TLS/QUIC 数据包分析 | `pip install mitmproxy` & `brew install --cask wireshark` |
| **离线仿真** | **[Unidbg](../../02-Tools/Dynamic/unidbg_guide.md)** | 在 PC JVM 上直接模拟执行 Android `.so` 签名算法 | Maven / IntelliJ IDEA 克隆官方仓库 |

---

## 2. 测试设备与现代 Root 方案选型

### 真机 vs 模拟器怎么选？

- **纯新手入门练习**：可使用 Android Studio AVD（选择 **Google APIs ARM64/x86_64** 镜像，**不要选 Google Play** 镜像，只有非 Play 镜像才允许 `adb root`！）。
- **真实商业 App 逆向（强烈推荐二手 Pixel 真机）**：现代商业 App 普遍包含 `arm64-v8a` 纯 Native 库以及针对模拟器（QEMU 特征、传感器缺失、x86 Houdini 转译）的强风控检测。推荐入手 **Google Pixel 6 / 7 / 8 系列**（刷写 Android 13 或 Android 14 官方工厂镜像，GKI 2.0 内核对 KernelSU 与 eBPF 支持极度友好）。

### 三大主流 Root 框架对比（2025–2026）

| Root 方案 | 工作层级 | 隐蔽性 | 模块生态 | 适用场景建议 |
|----------|---------|--------|---------|-------------|
| **[KernelSU](../../02-Tools/Dynamic/kernelsu_guide.md)** | **Linux 内核态** (`kprobe`) | ⭐⭐⭐⭐⭐ | 兼容 ZygiskNext & LSPosed | **当前主力首选**（Android 12+ GKI 5.10+ 内核），未授权 App 在内核层完全看不到 `su` |
| **APatch** | **内核镜像直接修补** (`KernelPatch`) | ⭐⭐⭐⭐⭐ | 支持 KPModule + Android 模块 | 非 GKI 老内核（Android 10/11，内核 3.18~4.19）也能获得内核级隐藏能力 |
| **[Magisk](../../04-Reference/Advanced/magisk_lsposed_internals.md)** | 用户态 `init` + Ramdisk 挂载 | ⭐⭐⭐（需配 Shamiko 等） | 最成熟丰富 | 通用性最强，适合无高强度 Root 检测的常规目标 |

---

## 3. 部署 Frida Server（含防检测进阶建议）

PC 端的 `frida` Python 库与手机端的 `frida-server` **小版本号必须严格一致**！

```bash
# 1. 查看本地 Frida 版本与手机 CPU 架构
frida --version
# 假设输出: 16.5.9

adb shell getprop ro.product.cpu.abi
# 真机通常输出: arm64-v8a  -> 对应下载 frida-server-16.5.9-android-arm64.xz
# 模拟器若输出: x86_64     -> 对应下载 frida-server-16.5.9-android-x86_64.xz

# 2. 解压并推送到设备（小技巧：重命名二进制与修改默认监听端口可避开初级扫描！）
xz -d frida-server-16.5.9-android-arm64.xz
adb push frida-server-16.5.9-android-arm64 /data/local/tmp/fs64
adb shell su -c "chmod 755 /data/local/tmp/fs64"

# 3. 后台启动（标准启动）
adb shell su -c "/data/local/tmp/fs64 -D &"

# [可选进阶] 自定义非标准端口启动，避开针对 27042 端口的本地扫描
# adb shell su -c "/data/local/tmp/fs64 -l 0.0.0.0:38899 -D &"
# PC 端转发: adb forward tcp:38899 tcp:38899 && frida -H 127.0.0.1:38899 -ps
```

验证连接：
```bash
frida-ps -Uai
# 成功列出手机上所有已安装应用及正在运行的 PID 即代表通信正常！
```

---

## 4. 系统级 HTTPS 抓包证书配置（适配 Android 7 ~ Android 15！）

从 **Android 7.0 (API 24)** 起，应用默认不再信任用户手动安装的 CA 证书；而从 **Android 14 (API 34)** 起，Google 将系统根证书目录从 `/system/etc/security/cacerts` 迁移进了只读签名的 **Conscrypt APEX 容器（`/apex/com.android.conscrypt/cacerts`）**，导致老旧的 Move Certificates 模块全部失效！

### 第一步：生成 `<Hash>.0` 格式系统证书文件

以 Burp Suite 或 Mitmproxy 导出的 `cacert.der` / `mitmproxy-ca-cert.pem` 为例：

```bash
# 若导出为 DER 格式（如 Burp 的 cacert.der），先转为 PEM
openssl x509 -inform DER -in cacert.der -out cacert.pem

# 计算旧版 OpenSSL Subject Hash（Android 系统证书命名规范）
CERT_HASH=$(openssl x509 -inform PEM -subject_hash_old -in cacert.pem | head -n 1)
cp cacert.pem "${CERT_HASH}.0"
echo "生成系统证书文件: ${CERT_HASH}.0"
```

### 第二步：注入系统证书（按 Android 版本选择）

#### A. Android 7 ~ Android 13
可直接推送至 tmpfs 挂载后的 `/system/etc/security/cacerts/`，或使用开源 Magisk/KernelSU 模块 **AlwaysTrustUserCerts**。

#### B. Android 14 / Android 15+（APEX 命名空间绑定挂载脚本）
将 `${CERT_HASH}.0` 推送到 `/data/local/tmp/` 后，在 Root Shell 下执行以下脚本将其同步挂载进 Conscrypt APEX 与所有运行中 Zygote 子进程的挂载命名空间：

```bash
adb push "${CERT_HASH}.0" /data/local/tmp/

adb shell su -c '
  CERT_FILE=$(ls /data/local/tmp/*.0 | head -n 1)
  TMP_CA=/data/local/tmp/tmp_cacerts
  rm -rf $TMP_CA && mkdir -p -m 700 $TMP_CA
  cp /apex/com.android.conscrypt/cacerts/* $TMP_CA/
  cp $CERT_FILE $TMP_CA/
  chown -R system:system $TMP_CA
  chmod 644 $TMP_CA/*
  chcon -R u:object_r:system_security_cacerts_file:s0 $TMP_CA

  # 挂载到全局及 zygote 命名空间，使后续新启动的所有 App 自动信任该根证书
  mount --bind $TMP_CA /apex/com.android.conscrypt/cacerts
  for pid in $(pidof zygote zygote64); do
    nsenter --mount=/proc/$pid/ns/mnt -- mount --bind $TMP_CA /apex/com.android.conscrypt/cacerts
  done
  echo "[+] Android 14+ APEX 系统根证书挂载完成！"
'
```

> **提示**：对于生产实验机，也可直接在 Magisk / KernelSU 中刷入支持 APEX 注入的 **[Custom Certificate / TrustMeAlready / ConscryptTrustUserCerts]** 模块实现开机自动挂载。若遇到 SSL Pinning 证书绑定，请进一步参阅 **[网络抓包与 SSL Pinning 绕过](../../01-Recipes/Network/network_sniffing.md)**。

---

## 5. 环境就绪自检清单与常见报错排障

运行以下四条命令完成最终验收：

```bash
python3 --version       # >= 3.9
adb devices             # 状态显示为 device（若显示 unauthorized 请在手机屏幕勾选允许 USB 调试）
frida --version         # 与手机端 frida-server 版本一致
frida-ps -U | head -n 5 # 正常打印手机进程列表
```

| 常见报错 | 原因分析 | 快速修复命令 |
|---------|---------|-------------|
| `Failed to enumerate processes: unable to connect to remote frida-server` | `frida-server` 未启动或被杀后台 | `adb shell su -c "/data/local/tmp/fs64 -D &"` |
| `Protocol error` / `unable to communicate with remote frida-server` | PC `frida` 与手机 `frida-server` 版本不一致 | `pip install frida==<对应版本> frida-tools` |
| `Failed to spawn: need Gadget to attach on jailed Android` | `frida-server` 未以 `root` 权限运行！ | 必须通过 `su -c` 启动 `frida-server` |
| 目标 App 一挂载 Frida 立即闪退退出 | 触发了目标的 Frida 反调试检测（如 `maps` / 线程名 / `ptrace`） | 参阅 **[绕过 App 对 Frida 的检测](../../01-Recipes/Anti-Detection/frida_anti_debugging.md)** 或切换 **[eBPF 无痕追踪](../../02-Tools/Dynamic/ebpf_guide.md)** |

---

**环境就绪！** → **[开始 10 分钟快速入门（完成第一次 Hook）](../)**
