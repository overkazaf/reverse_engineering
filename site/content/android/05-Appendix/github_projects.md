---
title: "逆向工程 GitHub 开源项目"
date: 2024-12-31
lastmod: 2026-12-24
type: posts
tags: ["Frida", "Unidbg", "eBPF", "KernelSU", "Ghidra", "DEX", "白盒密码", "MCP", "资源"]
weight: 10
---

# 逆向工程 GitHub 开源项目

本列表（编号 **X01**）系统收集和分类了 Android 逆向工程、二进制分析、内核追踪、白盒密码破密以及 AI 辅助逆向领域的优秀开源项目，方便日常查阅与工具链选型。

---

### 1. 动态分析、eBPF 追踪与二进制插桩工具

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [frida/frida](https://github.com/frida/frida) | 16k+ | 跨平台动态插桩旗舰框架，支持 Android、iOS、Linux、Windows、macOS 与 QNX。 |
| [gojue/ecapture](https://github.com/gojue/ecapture) | 14k+ | 基于 eBPF uprobe 的免 CA 证书 SSL/TLS 明文流量捕获工具，完美通杀 Android OpenSSL / BoringSSL。 |
| [SeeFlowerX/stackplz](https://github.com/SeeFlowerX/stackplz) | 2k+ | 专为 Android ARM64 打造的 eBPF 内核级无痕堆栈、寄存器、系统调用与硬件断点追踪利器。 |
| [lief-project/LIEF](https://github.com/lief-project/LIEF) | 4.5k+ | 用于解析、修改、重打包和抽象 ELF、PE、Mach-O、DEX/OAT 格式的跨语言核心库。 |
| [qbdi/QBDI](https://github.com/qbdi/QBDI) | 1k+ | Quarkslab 出品的基于 LLVM 的跨平台动态二进制插桩框架，常用于 Android SO 指令与内存轨迹录制。 |
| [jmpews/dobby](https://github.com/jmpews/dobby) | 2k+ | 轻量级、多平台、多架构（ARM/ARM64/x86-64）的 Inline Hook 框架。 |
| [iqiyi/xHook](https://github.com/iqiyi/xHook) | 1.8k+ | 爱奇艺开源的 Android `aarch64`/`arm`/`x86` 平台 ELF PLT/GOT Hook 库。 |
| [aslody/whale](https://github.com/aslody/whale) | 900+ | 跨平台 Hook 框架（支持 Android ART 与 Native Inline Hook）。 |
| [DynamoRIO/dynamorio](https://github.com/DynamoRIO/dynamorio) | 2k+ | 跨平台动态二进制插桩与代码缓存优化框架。 |
| [intel/pin](https://www.intel.com/content/www/us/en/developer/articles/tool/pin-a-dynamic-binary-instrumentation-tool.html) | N/A | Intel 官方出品的动态二进制插桩（DBI）分析平台。 |
| [googleprojectzero/winafl](https://github.com/googleprojectzero/winafl) | 2.2k+ | Google Project Zero 维护的 Windows 二进制覆盖率引导模糊测试分支。 |
| [processhacker/processhacker](https://github.com/processhacker/processhacker) | 3.5k+ | 多用途系统资源监控、内存审查与恶意软件调试工具（现演进为 System Informer）。 |
| [eronnen/procmon-parser](https://github.com/eronnen/procmon-parser) | 200+ | Sysinternals Process Monitor (Procmon) 日志结构化解析器。 |
| [microsoft/Detours](https://github.com/microsoft/Detours) | 2.5k+ | 微软官方出品的经典 API Hooking 工具库。 |
| [easyhook/EasyHook](https://github.com/EasyHook/EasyHook) | 1.9k+ | 支持托管与非托管代码的 Windows API Hooking 库。 |
| [facebook/fishhook](https://github.com/facebook/fishhook) | 4k+ | 在 iOS/macOS 上动态重绑定 Mach-O 二进制符号的极简库。 |
| [tmate-io/tmate](https://github.com/tmate-io/tmate) | 3.7k+ | 基于 tmux 的即时远程终端协同调试共享工具。 |

---

### 2. 反汇编器、反编译器与二进制仿真引擎

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [NationalSecurityAgency/ghidra](https://github.com/NationalSecurityAgency/ghidra) | 53k+ | NSA 开源的企业级软件逆向工程套件，内置多架构 Sleigh 反编译器与脚本生态。 |
| [avast/retdec](https://github.com/avast/retdec) | 8.5k+ | Avast 开源的基于 LLVM 的可重定向机器码反编译器。 |
| [rizinorg/rizin](https://github.com/rizinorg/rizin) | 4k+ | 由社区主导重构的现代化开源逆向工程框架（radare2 现代化分支，内置 `rz-ghidra` 支持）。 |
| [zhkl0228/unidbg](https://github.com/zhkl0228/unidbg) | 6k+ | 基于 Unicorn/Dynarmic 的 Android Native SO 与 iOS Mach-O 离线模拟执行、JNI 补环境与算法黑盒调用神器。 |
| [unicorn-engine/unicorn](https://github.com/unicorn-engine/unicorn) | 7.8k+ | 基于 QEMU 裁剪的轻量级多架构 CPU 指令模拟器引擎。 |
| [qilingframework/qiling](https://github.com/qilingframework/qiling) | 5.2k+ | 构建于 Unicorn 之上的高级二进制仿真沙箱框架，原生模拟 OS 系统调用、动态链接器与文件加载。 |
| [aquynh/capstone](https://github.com/aquynh/capstone) | 7.7k+ | 工业界标准的轻量级多架构反汇编引擎框架。 |
| [keystone-engine/keystone](https://github.com/keystone-engine/keystone) | 4.1k+ | 与 Capstone 配套的轻量级多架构汇编器引擎。 |
| [lifting-bits/mcsema](https://github.com/lifting-bits/mcsema) | 1.8k+ | Trail of Bits 出品，将 x86/x64 与 aarch64 机器码提升（Lift）至 LLVM IR。 |
| [yegord/snowman](https://github.com/yegord/snowman) | 1.9k+ | 支持 ARM、x86 与 x86-64 的独立 C++ 反编译器。 |
| [avast/retdec-idaplugin](https://github.com/avast/retdec-idaplugin) | 500+ | RetDec 反编译器的 IDA Pro 集成插件。 |
| [airbus-seclab/bincat](https://github.com/airbus-seclab/bincat) | 1k+ | 支持值域分析、污点传播与类型推断的二进制静态分析辅助插件。 |

---

### 3. 调试器与增强前端

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [x64dbg/x64dbg](https://github.com/x64dbg/x64dbg) | 45k+ | Windows 平台最主流的开源 x64/x32 二进制调试器。 |
| [rizinorg/cutter](https://github.com/rizinorg/cutter) | 16k+ | 基于 Rizin 驱动的现代化跨平台图形逆向分析与调试工作台。 |
| [pwndbg/pwndbg](https://github.com/pwndbg/pwndbg) | 7.8k+ | 面向二进制逆向与漏洞利用的现代化 GDB / LLDB 增强调试插件。 |
| [hugsy/gef](https://github.com/hugsy/gef) | 6.8k+ | GDB Enhanced Features，对 ARM/ARM64 Android Native 远程调试极其友好。 |
| [longld/peda](https://github.com/longld/peda) | 5.8k+ | 经典的 Python Exploit Development Assistance for GDB。 |
| [voltron/voltron](https://github.com/snare/voltron) | 5.4k+ | 支持 GDB、LLDB、WinDbg 的可扩展分屏终端调试器 UI 工具包。 |
| [gdb/gdb](https://www.gnu.org/software/gdb/) | N/A | GNU 官方调试器，配合 `gdbserver` 支持多架构嵌入式与 Android 进程附加。 |
| [microsoft/WinDbg-Samples](https://github.com/microsoft/WinDbg-Samples) | 500+ | WinDbg JavaScript / C++ 调试扩展与数据模型官方脚本示例集。 |
| [pdbpp/pdbpp](https://github.com/pdbpp/pdbpp) | 1.5k+ | Python 交互式调试器 `pdb` 的语法高亮与自动补全增强版。 |
| [x64dbg/x64dbgpy](https://github.com/x64dbg/x64dbgpy) | 350+ | x64dbg 自动化 Python 脚本控制插件。 |

---

### 4. 静态分析、符号执行与白盒密码分析

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [angr/angr](https://github.com/angr/angr) | 8k+ | 顶级开源二进制程序分析框架（IEEE S&P '16），支持 CFG 恢复、值集分析与符号执行。 |
| [JonathanSalwan/triton](https://github.com/JonathanSalwan/triton) | 3.2k+ | 动态二进制分析（DBA）库，内置动态污点引擎、AST 符号表示与 SMT 求解接口。 |
| [trailofbits/manticore](https://github.com/trailofbits/manticore) | 2.1k+ | 支持原生 ELF 二进制与智能合约的符号执行与污点分析框架。 |
| [SideChannelMarvels/Deadpool](https://github.com/SideChannelMarvels/Deadpool) | 850+ | CHES '16 最佳论文配套白盒密码攻击靶场与二进制内存轨迹（DCA Trace）采集框架。 |
| [SideChannelMarvels/Daredevil](https://github.com/SideChannelMarvels/Daredevil) | 500+ | 高性能高阶相关性功耗分析（CPA）与白盒软件差分计算分析（DCA）密钥爆破引擎。 |
| [SideChannelMarvels/JeanGrey](https://github.com/SideChannelMarvels/JeanGrey) | 350+ | 针对白盒 AES / DES 实现的自动化差分故障分析（DFA）密钥恢复工具。 |
| [Marin-m/pbtk](https://github.com/Marin-m/pbtk) | 1.9k+ | Protobuf 逆向工程工具包，支持从混淆 APK / C++ SO 中自动反推还原可读 `.proto` 定义并测试接口。 |
| [Gallopsled/pwntools](https://github.com/Gallopsled/pwntools) | 11.8k+ | 二进制安全研究、汇编封装与漏洞利用快速开发标准库。 |
| [google/binexport](https://github.com/google/binexport) | 600+ | 将 IDA Pro、Ghidra、Binary Ninja 反汇编图结构化导出至 BinDiff / BinNavi。 |
| [google/binnavi](https://github.com/google/binnavi) | 2.8k+ | Google 开源的图形化控制流与二进制代码逆向协作平台。 |
| [erocarrera/pefile](https://github.com/erocarrera/pefile) | 1.5k+ | 解析与操作 Windows PE 文件结构的标准 Python 库。 |
| [eliben/pyelftools](https://github.com/eliben/pyelftools) | 1.3k+ | 纯 Python 实现的 Android/Linux ELF 文件与 DWARF 调试符号解析库。 |
| [lvc/vtable-dumper](https://github.com/lvc/vtable-dumper) | 260+ | 从 ELF / PE 共享库中快速导出 C++ 虚函数表（vtable）布局的实用工具。 |

---

### 5. Android 平台、内核级 Root 与跨端框架逆向

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [skylot/jadx](https://github.com/skylot/jadx) | 42k+ | Android 逆向主力反编译器，将 DEX / APK / OAT 直接反编译为高可读性 Java 代码并支持脚本扩展。 |
| [iBotPeaches/Apktool](https://github.com/iBotPeaches/Apktool) | 20k+ | APK 资源文件（`resources.arsc` / AXML）解码、Smali 反汇编与重打包行业标准工具。 |
| [topjohnwu/Magisk](https://github.com/topjohnwu/Magisk) | 48k+ | 经典 Android Systemless 无修改系统分区 Root 与模块化挂载套件。 |
| [tiann/KernelSU](https://github.com/tiann/KernelSU) | 11k+ | 基于 Linux 内核 GKI 模式的现代 Android Root 方案，在内核态精细管控 `su` 授权以规避用户态特征扫描。 |
| [bmax121/APatch](https://github.com/bmax121/APatch) | 5.5k+ | 基于 `KernelPatch` 直接修补 `boot.img` 内核镜像的新一代内核级 Root 方案，支持 KPM 内核补丁模块。 |
| [Dr-TSNG/ZygiskNext](https://github.com/Dr-TSNG/ZygiskNext) | 3.5k+ | 独立实现的高隐蔽性 Zygisk 模块加载框架，无缝衔接 KernelSU / APatch 与 LSPosed 生态。 |
| [LSPosed/LSPosed](https://github.com/LSPosed/LSPosed) | 18k+ | 基于 Zygisk 的现代化 ART Hook 框架（Xposed 标准继任者），支持按目标应用作用域精准隔离注入。 |
| [worawit/blutter](https://github.com/worawit/blutter) | 2.1k+ | 针对 Flutter Android 应用（`libapp.so` ARM64）的逆向神器，通过匹配编译 Dart AOT 运行时完整恢复类、函数符号与对象池。 |
| [P1sec/hermes-dec](https://github.com/P1sec/hermes-dec) | 1.1k+ | 面向 React Native 应用 Hermes VM 字节码（`index.android.bundle` HBC 格式）的高精度反汇编与反编译工具。 |
| [MobSF/Mobile-Security-Framework-MobSF](https://github.com/MobSF/Mobile-Security-Framework-MobSF) | 18k+ | 一站式移动应用（Android/iOS）自动化静态审计、恶意代码分析与动态安全评估平台。 |
| [Genymobile/scrcpy](https://github.com/Genymobile/scrcpy) | 115k+ | 超低延迟、免端侧安装 App 的高性能 Android 投屏与键鼠控制工具。 |
| [sensepost/objection](https://github.com/sensepost/objection) | 8.6k+ | 基于 Frida 构建的免写脚本运行时移动内存漫游、Keystore 审查与 SSL Pinning 绕过终端。 |
| [r0ysue/r0capture](https://github.com/r0ysue/r0capture) | 4.5k+ | 基于 Frida 的 Android 应用层全协议通杀抓包与客户端证书导出脚本。 |
| [shroudedcode/apk-mitm](https://github.com/shroudedcode/apk-mitm) | 3.6k+ | 自动化修补 APK 网络安全配置（`network_security_config.xml`）以注入用户抓包证书的 CLI 工具。 |
| [pxb1988/dex2jar](https://github.com/pxb1988/dex2jar) | 12.3k+ | `.dex` 与 Java `.class` 格式互转工具集。 |
| [JesusFreke/smali](https://github.com/JesusFreke/smali) | 4.5k+ | Dalvik 字节码官方级 `smali` / `baksmali` 汇编器与反汇编器。 |
| [rednaga/APKiD](https://github.com/rednaga/APKiD) | 1.5k+ | 类似 PE 查壳工具的 APK 指纹识别器，用于精准判定主流商业加固壳、编译器与混淆器特征。 |
| [CalebFenton/simplify](https://github.com/CalebFenton/simplify) | 3.3k+ | 基于虚拟执行的通用 Dalvik 字节码控制流与字符串加密反混淆器。 |
| [Fuzion24/JustTrustMe](https://github.com/Fuzion24/JustTrustMe) | 2.3k+ | 经典的禁用常见 HTTP 框架 SSL 证书校验的 Xposed 模块参考实现。 |
| [ac-pm/Inspeckage](https://github.com/ac-pm/Inspeckage) | 1.9k+ | 带 Web 面板的 Android 应用运行时行为与 API Hook 动态监控模块。 |
| [wrbug/dumpdex](https://github.com/wrbug/dumpdex) | 2k+ | 面向早期加固壳的轻量级 Android 内存脱壳模块。 |
| [strazzere/android-unpacker](https://github.com/strazzere/android-unpacker) | 900+ | DEF CON 22 演示的早期 Android 原生层内存脱壳原型。 |
| [asLody/AndHook](https://github.com/asLody/AndHook) | 650+ | 同时支持 Java 层与 Native 层的轻量级 Android Hook 库。 |
| [turing-technician/fasthook](https://github.com/turing-technician/fasthook) | 450+ | 基于入口替换与 Inline 模式的 Android ART Hook 实现参考。 |

---

### 6. 脱壳、OLLVM / MBA 反混淆与游戏逆向

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [Perfare/Il2CppDumper](https://github.com/Perfare/Il2CppDumper) | 7.5k+ | Unity `libil2cpp.so` 逆向必备工具，结合 `global-metadata.dat` 还原完整 C# 类名、方法偏移与 IDA/Ghidra 导入脚本。 |
| [hluwa/frida-dexdump](https://github.com/hluwa/frida-dexdump) | 3.3k+ | 基于 Frida 暴力扫描进程内存特征快速导出隐藏 DEX 文件的通用脱壳工具。 |
| [softsec-unh/MBA-Blast](https://github.com/softsec-unh/MBA-Blast) | 350+ | USENIX Security '21 论文官方开源实现，基于 1-bit 真值代数同构毫秒级化简线性混合布尔算术（MBA）混淆。 |
| [RUB-SysSec/syntia](https://github.com/RUB-SysSec/syntia) | 650+ | USENIX Security '17 论文官方实现，利用蒙特卡洛树搜索（MCTS）程序合成自动恢复 VMProtect / 高强混淆块语义。 |
| [fireeye/flare-floss](https://github.com/mandiant/flare-floss) | 3.3k+ | Mandiant FLARE 团队出品，利用静态仿真自动提取二进制文件中栈字符串、紧凑字符串与加密混淆字符串。 |
| [de4dot/de4dot](https://github.com/de4dot/de4dot) | 6.8k+ | 经典的 .NET 程序集反混淆与脱壳框架。 |
| [ioncodes/dnpatch](https://github.com/ioncodes/dnpatch) | 500+ | 辅助自动化修补 .NET 程序集字节码的工具库。 |

---

### 7. AI / LLM 辅助逆向与 MCP 智能体桥接 (2024–2026)

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [LaurieWired/GhidraMCP](https://github.com/LaurieWired/GhidraMCP) | 5k+ | 面向 Ghidra 的 Model Context Protocol (MCP) 服务端，允许大模型智能体自主执行反编译、交叉引用追踪、批量重命名与结构体建模。 |
| [mrexodia/ida-pro-mcp](https://github.com/mrexodia/ida-pro-mcp) | 4k+ | 由 x64dbg 作者维护的 IDA Pro MCP 桥接服务，打通 Hex-Rays 伪代码、反汇编、类型系统与 AI 编程助手的闭环协同。 |
| [albertan017/LLM4Decompile](https://github.com/albertan017/LLM4Decompile) | 4.8k+ | EMNLP '24 开源二进制反编译专用代码大模型系列（1.3B–22B），支持汇编端到端反编译与 Ghidra 伪代码语义精修。 |
| [lt-asset/resym](https://github.com/lt-asset/resym) | 300+ | ACM CCS '24 官方开源仓库，结合微调大模型与 Prolog 内存约束求解器精准恢复无符号（Stripped）二进制的变量名与复杂结构体定义。 |

---

### 8. 多平台与通用网络 / 二进制工具

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [mitmproxy/mitmproxy](https://github.com/mitmproxy/mitmproxy) | 37k+ | 支持 Python 脚本编程拦截、修改与重放 HTTPS / HTTP2 / HTTP3 / WebSocket 流量的交互式中间人代理。 |
| [horsicq/Detect-It-Easy](https://github.com/horsicq/Detect-It-Easy) | 6.5k+ | 跨平台可执行文件类型、编译器特征、壳与熵值图形化分析利器（DIE）。 |
| [upx/upx](https://github.com/upx/upx) | 14k+ | 最经典的可执行文件与 Android SO 压缩壳工具，也是学习 ELF 内存自解压脱壳的最佳源码样本。 |
| [google/santa](https://github.com/google/santa) | 3.3k+ | macOS 平台二进制执行监控与黑白名单审计系统。 |
| [DidierStevens/DidierStevensSuite](https://github.com/DidierStevens/DidierStevensSuite) | 1.5k+ | 取证与恶意文件分析百宝箱，支持搜索经过 XOR/ROL/ROT/SHIFT 编码的载荷。 |
| [trailofbits/osquery-extensions](https://github.com/trailofbits/osquery-extensions) | 350+ | Trail of Bits 开源的主机安全遥测与取证 osquery 扩展集。 |
| [checkra1n/pongoOS](https://github.com/checkra1n/pongoOS) | 1.3k+ | 构建于 Apple SecureROM 漏洞之上的 Pre-boot 执行环境。 |

---

### 9. Hex 十六进制与二进制结构编辑器

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [WerWolv/ImHex](https://github.com/WerWolv/ImHex) | 45k+ | 专为逆向工程师设计的现代十六进制编辑器，内置类 C 模式语言（Pattern Language）高亮解析 DEX/ELF/自定义协议格式。 |
| [gdabah/distorm](https://github.com/gdabah/distorm) | 600+ | 高性能 x86/AMD64 指令流解码反汇编库。 |

---

### 10. 固件与嵌入式系统逆向

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [ReFirmLabs/binwalk](https://github.com/ReFirmLabs/binwalk) | 11.5k+ | 固件镜像文件系统识别、熵值扫描与递归提取标准工具（v3 已采用 Rust 高性能重写）。 |
| [craigz28/firmwalker](https://github.com/craigz28/firmwalker) | 1.1k+ | 在解包后的固件根文件系统中自动检索私钥、硬编码凭据与敏感配置文件的扫描脚本。 |
| [attify/firmware-analysis-toolkit](https://github.com/attify/firmware-analysis-toolkit) | 1.6k+ | 基于 Firmadyne 封装的固件一键 QEMU 仿真运行与安全测试工具包。 |
| [0xff7/IoTSecurity101](https://github.com/0xff7/IoTSecurity101) | 700+ | 物联网硬件接口（UART/SPI/JTAG）与固件逆向入门清单。 |

---

### 11. Apple 平台 (iOS / macOS) 逆向参考

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [facebook/chisel](https://github.com/facebook/chisel) | 8.5k+ | Meta 开源的辅助调试 iOS UI 与运行时对象的 LLDB 增强命令集。 |
| [alonemonkey/MonkeyDev](https://github.com/alonemonkey/MonkeyDev) | 4.7k+ | 经典非越狱 iOS 重签名调试与 Tweak 插件集成开发脚手架。 |
| [KJCracks/Clutch](https://github.com/KJCracks/Clutch) | 2.9k+ | 高速 iOS Mach-O 加密二进制内存砸壳工具。 |
| [nygard/class-dump](https://github.com/nygard/class-dump) | 2.7k+ | 从 Mach-O 文件的 Objective-C Runtime 元数据还原头文件声明。 |
| [nabla-c0d3/ssl-kill-switch2](https://github.com/nabla-c0d3/ssl-kill-switch2) | 1.7k+ | iOS / macOS 黑盒禁用系统底层 SSL Pinning 证书校验的经典 Tweak。 |
| [ptoomey3/Keychain-Dumper](https://github.com/ptoomey3/Keychain-Dumper) | 1.2k+ | 越狱环境下审计并导出 iOS Keychain 可访问凭据项的测试工具。 |
| [limneos/classdump-dyld](https://github.com/limneos/classdump-dyld) | 500+ | 无需手动解包 `dyld_shared_cache` 即可直接在内存中导出系统框架头文件。 |

---

### 12. 权威测试标准、论文集与插件索引

| 项目 | Star 数量 | 描述 |
| --- | --- | --- |
| [OWASP/owasp-mastg](https://github.com/OWASP/owasp-mastg) | 12k+ | **OWASP 移动应用安全测试指南（MASTG）** 官方仓库，涵盖 Android/iOS 逆向评估、反篡改、硬件密钥存储与隐私合规完整标准。 |
| [onethawt/idaplugins-list](https://github.com/onethawt/idaplugins-list) | 2.3k+ | 长期维护的 IDA Pro 高质量开源插件分类索引。 |
| [firmianay/security-paper](https://github.com/firmianay/security-paper) | 1.8k+ | 系统安全与二进制攻防领域经典论文阅读导航（更多最新核验论文详见本书 **[X06: 顶会论文、技术频道与研究站点精读全景](./academic_papers_and_channels.md)**）。 |
| [enaqx/awesome-pentest](https://github.com/enaqx/awesome-pentest) | 21k+ | 精选渗透测试与红队评估开源工具合集。 |
| [carpedm20/awesome-hacking](https://github.com/carpedm20/awesome-hacking) | 10k+ | 涵盖逆向、漏洞利用与密码分析的综合安全资源索引。 |
| [michalmalik/osx-re-101](https://github.com/michalmalik/osx-re-101) | 1.5k+ | macOS / iOS 二进制逆向工程资料汇总。 |
| [Siguza/ios-resources](https://github.com/Siguza/ios-resources) | 900+ | iOS 内核与底层安全研究参考资料索引。 |
