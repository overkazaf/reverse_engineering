<div align="center">

# Reverse Engineering Cookbook

**Scenario-Driven Practical Encyclopedia for Android & Web Reverse Engineering, Deobfuscation, White-Box Cryptanalysis, and Hardware/Browser Attestation**

[![Live Cookbook](https://img.shields.io/badge/Live_Cookbook-overkazaf.github.io-10b981?style=flat-square&logo=hugo&logoColor=white)](https://overkazaf.github.io/reverse_engineering/)
[![Android PDF](https://img.shields.io/badge/PDF-Android_Cookbook_(112_Ch)-2563eb?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://overkazaf.github.io/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf)
[![Web PDF](https://img.shields.io/badge/PDF-Web_Cookbook_(84_Ch)-7c3aed?style=flat-square&logo=adobeacrobatreader&logoColor=white)](https://overkazaf.github.io/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf)
[![Stars](https://img.shields.io/github/stars/overkazaf/reverse_engineering?style=flat-square&color=f59e0b)](https://github.com/overkazaf/reverse_engineering/stargazers)
[![Last Commit](https://img.shields.io/github/last-commit/overkazaf/reverse_engineering?style=flat-square&color=3b82f6)](https://github.com/overkazaf/reverse_engineering/commits/master)
[![License: MIT](https://img.shields.io/badge/License-MIT-0ea5e9?style=flat-square)](./LICENSE)

**English** | [简体中文](./README_CN.md) · [📖 Read Online](https://overkazaf.github.io/reverse_engineering/) · [⚡ Quick Start](./QUICK_START.md) · [📝 Changelog](./CHANGELOG.md)

</div>

---

## 🎯 Executive Overview

**Reverse Engineering Cookbook** (v2.3) is a production-grade, recipe-oriented security engineering knowledge base uniting **194 deep-dive chapters** across **Android Reverse Engineering** and **Web Reverse Engineering**, paired with a full-text searchable Hugo site, dual offline PDF books, **24+ zero-dependency runnable Hands-on Labs**, an **AI/LLM 4-stage binary deobfuscation CTF dojo**, and native risk-control SDK playgrounds.

| Module | Live Portal / Path | Scale | Technical Scope |
| :--- | :--- | :---: | :--- |
| **📱 Android RE Cookbook** | [Live Portal](https://overkazaf.github.io/reverse_engineering/android/) · [`site/content/android/`](./site/content/android/) | **111 Chapters** | Frida, Xposed/LSPosed, Unidbg, eBPF, KernelSU, JADX (`jadx-script`), IDA Pro, Ghidra; DEX/SO unpacking, OLLVM & Native VMP deobfuscation, White-Box AES/SM4 DCA & DFA, Protobuf/gRPC reversing, Play Integrity & TEE/StrongBox Key Attestation, JA3/JA4+, LLM-assisted deobfuscation, Unity IL2CPP / Flutter Dart AOT / React Native Hermes / KMP, S&P/USENIX/CCS/CHES literature |
| **🌐 Web RE Cookbook** | [Live Portal](https://overkazaf.github.io/reverse_engineering/web/) · [`site/content/web/`](./site/content/web/) | **83 Chapters** | Chromium multi-process/OOPIF/CDP internals, V8 4-tier JIT bytecode, WebIDL DOM/BOM lie detection, DevTools/Burp/Wireshark/Babel AST/V8 `d8`, Webpack 5/Vite hijacking & WebSocket JSRPC, OB & JSVMP lifting, WebAssembly reversing, Protobuf/gRPC-Web & streaming APIs, Canvas/WebGL/WebGPU/Audio/WebRTC/TLS fingerprinting, distributed lakehouse pipelines |
| **🧩 AI Deobfuscation CTF Dojo** | [`challenges/llm-deobfuscation/`](./challenges/llm-deobfuscation/) | **4 Stages** | Compiled `.so` & C harness implementing a 4-stage obfuscated `verify_key()` chain (`CFF` → `BCF + MBA` → `IS + CFF + BCF` → `Anti-Agent Honeypot Trap`) benchmarking human + LLM agent boundaries |
| **🛠️ Native & Risk-Control Playgrounds** | [`android_reversing/playground/`](./android_reversing/playground/) | **2 Projects** | CMake/NDK `RegisterNatives` & `ArtMethod` direct-binding lab + blue-team enterprise mobile risk-control SDK prototype |
| **📕 Dual Offline PDF Books (v2.3)** | [Android PDF](https://overkazaf.github.io/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf) · [Web PDF](https://overkazaf.github.io/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf) | **196 PDF Ch.** | Print-formatted standalone volumes compiled directly from `site/content/` via WeasyPrint (`generate_pdf.py`) |

---

## 🧠 Methodology Philosophy: Recipe-Driven Reversing

Conventional reverse-engineering notes decay quickly when written as disconnected tool tutorials or opaque CTF writeups. Every recipe in this cookbook follows a strict **four-stage engineering closed loop**:

1. **Adversarial Scenario & Bottleneck** — Start from the real operational obstacle: an inline-`SVC` anti-Frida check, a 20,000-line flattened dispatcher, a lookup-table White-Box AES keybox, or a CreepJS WebGL/Audio consistency lie detector.
2. **First-Principles Mechanism Teardown** — Dissect the underlying runtime contract (ART `ArtMethod` layouts, ELF `.init_array` relocations, V8 Ignition bytecodes, WebIDL prototype descriptors, ASN.1 Key Attestation extensions, or Protobuf wire varints).
3. **Zero-Friction Hands-on Lab** — Ship self-contained Python 3, Node.js 22, C/CMake, or single-file HTML labs inside the chapter so readers can reproduce a Round-9 DFA key recovery, blind `.proto` schema recovery, or Hermes HBC bytecode patch in under 60 seconds.
4. **Defense Boundaries & Peer-Reviewed Provenance** — Map every offensive technique back to defensive trade-offs and **100% verified peer-reviewed papers** (IEEE S&P, USENIX Security, ACM CCS, IACR CHES, NDSS, EMNLP, ICSE).

---

## 🗺️ Dual-Track Learning Roadmap

```mermaid
flowchart LR
    subgraph ANDROID["Android Reverse Engineering Track (111 Chapters)"]
        direction LR
        A1["1. Foundations (APK, DEX, ART, ELF, ARM64, GKI)"] --> A2["2. Tooling (JADX, IDA, Ghidra, Frida, Unidbg, eBPF, KernelSU)"]
        A2 --> A3["3. Core Recipes (Unpacking, OLLVM/VMP, White-Box DFA, Protobuf, TEE)"]
        A3 --> A4["4. Case Studies & CTF (Super-Apps, DRM, Flutter, IL2CPP, Hermes, LLM Dojo)"]
    end

    subgraph WEB["Web Reverse Engineering Track (83 Chapters)"]
        direction LR
        W1["1. Browser Internals (HTTP2/3, TLS, OOPIF/CDP, V8 JIT, WebIDL, Wasm)"] --> W2["2. Tooling (DevTools, Burp, Wireshark, Babel AST, V8 d8, Playwright)"]
        W2 --> W3["3. Advanced Evasion (Webpack/JSRPC, OB/JSVMP, Wasm, gRPC-Web, WebGL/JA4)"]
        W3 --> W4["4. Production Scale (6 Verticals, Distributed Clusters, Lakehouse ETL)"]
    end
```

---

## 🔥 Frontier Deep-Dive Spotlight (v2.1 – v2.3 Flagship Chapters)

| ID | Track | Flagship Chapter | Core Lab & Technical Highlights |
| :---: | :---: | :--- | :--- |
| **`R44`** | Android | [**White-Box Cryptography (AES/SM4), DCA & Differential Fault Attack (DFA)**](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/whitebox_crypto_and_dfa/) | Chow T-Box/Ty-Box table fusion, Unidbg DCA trace capture, and a pure-Python Round-9 single-byte fault injection lab recovering a 128-bit AES master key |
| **`R43`** | Android | [**Protobuf, gRPC & Proprietary Binary Protocol Reversing**](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/protobuf_and_grpc_reversing/) | Wire-format decoding, HTTP/2 gRPC framing, Frida `DescriptorPool` runtime `.proto` extraction, and zero-dependency schema inference lab |
| **`R42`** | Android | [**Play Integrity API & Hardware Key Attestation (TEE / StrongBox)**](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/play_integrity_and_key_attestation/) | Root-of-trust chain validation, Frida attestation chain dumper, and pure-Python ASN.1 DER `KeyDescription` decoder lab |
| **`R41`** | Android | [**AI / LLM-Assisted Reverse Engineering & Anti-Agent Traps**](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/) | GhidraMCP/IDA MCP workflows, 4D obfuscation resilience matrix, Z3 symbolic synthesis, and Anti-Agent honeypot defenses paired with [`challenges/llm-deobfuscation`](./challenges/llm-deobfuscation/) |
| **`C09`** | Android | [**React Native (Hermes HBC Bytecode) & Kotlin Multiplatform Reversing**](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_react_native_and_kmp/) | Hermes HBC header parser & SHA-1 footer patcher, `hermes-dec` decompilation, C++ JSI hooking, and Kotlin coroutine `invokeSuspend` state-machine reconstruction |
| **`T15`** | Android | [**JADX Static Analysis & `jadx-script` Automation Guide**](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/jadx_guide/) | Deobfuscation pass internals, automated Kotlin `jadx-script` string decryptors, 30-second synthetic obfuscated DEX generator, and JDWP debugging |
| **`X06`** | Android | [**Top Security Papers (S&P/USENIX/CCS/CHES), Channels & Dojos**](https://overkazaf.github.io/reverse_engineering/android/05-appendix/academic_papers_and_channels/) | Annotated reading guide to 27+ verified papers (*angr*, *Syntia*, *VMHunt*, *MBA-Blast*, *DexHunter*, *CHES'16 DCA*, *TrustZone SoK*, *Widevine*, *LLM4Decompile*, *ReSym*) + `ost2.fyi` & `pwn.college` |
| **`R21`** | Web | [**Webpack 5 / Vite Bundler Hijacking, AST Extraction & JSRPC**](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webpack_and_bundler_reversing/) | Parasitic `webpackChunk.push` theft of `__webpack_require__`, automated minimal dependency bundling via AST, and WebSocket JSRPC bridge |
| **`R22`** | Web | [**Web Binary Protocols (Protobuf/gRPC-Web/MsgPack) & Streaming APIs**](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/protobuf_and_grpc_web_reversing/) | Runtime `protobufjs` Root extraction, dual-frame gRPC-Web codecs, and non-destructive SSE / Fetch `ReadableStream` tee-hooking |
| **`R23`** | Web | [**WebGL / WebGPU, AudioContext & Hardware Fingerprint Lie Detection**](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webgl_audio_and_hardware_fingerprinting/) | GPU/audio stack high-entropy signals, Client Hints (`Sec-CH-UA-*`), and a standalone CreepJS/BotD prototype-consistency lie-detector testbed |
| **`X04`** | Web | [**Web Security Papers, Research Channels & Practice Dojos**](https://overkazaf.github.io/reverse_engineering/web/11-resources/academic_papers_and_channels/) | Annotated guide to 20+ verified papers (*Google CASCADE ICSE'26*, *JsDeObsBench*, *ByteDefender CCS'25*, *AmIUnique*, *FP-Stalker*, *The Parrot Is Dead*) + Scrape.Center & CreepJS |

---

## 📚 Complete Syllabus & Live Chapter Index (All 194 Chapters)

Every chapter below links directly to its live rendered page on **[overkazaf.github.io/reverse_engineering](https://overkazaf.github.io/reverse_engineering/)** as well as its Markdown source in [`site/content/`](./site/content/).

### 📱 Part I: Android Reverse Engineering Cookbook (111 Chapters)

- **Section Portal**: [https://overkazaf.github.io/reverse_engineering/android/](https://overkazaf.github.io/reverse_engineering/android/)
- **Offline E-Book**: [Download `android_reverse_engineering_cookbook.pdf` (v2.3)](https://overkazaf.github.io/reverse_engineering/pdf/android_reverse_engineering_cookbook.pdf)

<details open>
<summary><b>00 · Quick Start</b></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **About This Cookbook & Recipe Methodology** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/00-quick-start/intro/) | [`intro.md`](./site/content/android/00-Quick-Start/intro.md) |
| **Android Reverse Engineering Lab & Toolchain Setup** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/00-quick-start/setup/) | [`setup.md`](./site/content/android/00-Quick-Start/setup.md) |

</details>

<details open>
<summary><b>01 · Core Offensive & Defensive Recipes (44 Chapters)</b></summary>

#### [Analysis & Deobfuscation](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Dynamic Analysis Deep Dive: Exploring & Verifying Runtime Behavior** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/dynamic_analysis_deep_dive/) | [`dynamic_analysis_deep_dive.md`](./site/content/android/01-Recipes/Analysis/dynamic_analysis_deep_dive.md) |
| **Stealth Kernel-Level Android Reversing with eBPF (uprobes/kprobes)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/ebpf_android_reversing/) | [`ebpf_android_reversing.md`](./site/content/android/01-Recipes/Analysis/ebpf_android_reversing.md) |
| **Hybrid App JavaScript Obfuscator (OB) Deobfuscation** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/js_obfuscator/) | [`js_obfuscator.md`](./site/content/android/01-Recipes/Analysis/js_obfuscator.md) |
| **Hybrid App JavaScript VMP Reverse Engineering** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/js_vmp/) | [`js_vmp.md`](./site/content/android/01-Recipes/Analysis/js_vmp.md) |
| **[R41] AI / LLM-Assisted Reverse Engineering, Deobfuscation & Anti-Agent Traps** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/llm_assisted_deobfuscation/) | [`llm_assisted_deobfuscation.md`](./site/content/android/01-Recipes/Analysis/llm_assisted_deobfuscation.md) |
| **Native String Encryption & Automated Deobfuscation** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/native_string_obfuscation/) | [`native_string_obfuscation.md`](./site/content/android/01-Recipes/Analysis/native_string_obfuscation.md) |
| **OLLVM Deobfuscation (Control Flow Flattening, Bogus Control Flow & Instruction Substitution)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/ollvm_deobfuscation/) | [`ollvm_deobfuscation.md`](./site/content/android/01-Recipes/Analysis/ollvm_deobfuscation.md) |
| **End-to-End Android App Reverse Engineering Workflow** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/re_workflow/) | [`re_workflow.md`](./site/content/android/01-Recipes/Analysis/re_workflow.md) |
| **Static Analysis Deep Dive: Pinpointing Critical Logic in APKs** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/static_analysis_deep_dive/) | [`static_analysis_deep_dive.md`](./site/content/android/01-Recipes/Analysis/static_analysis_deep_dive.md) |
| **Native Virtual Machine Protection (VMP) Dispatcher & Handler Analysis** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/analysis/vmp_analysis/) | [`vmp_analysis.md`](./site/content/android/01-Recipes/Analysis/vmp_analysis.md) |

#### [Anti-Detection & Hardware Attestation](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Identifying Commercial Android Packers & Hardening Vendors** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/app_hardening_identification/) | [`app_hardening_identification.md`](./site/content/android/01-Recipes/Anti-Detection/app_hardening_identification.md) |
| **Mobile CAPTCHA Analysis: Slider & Point-Selection Behavioral Telemetry** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/captcha_bypassing_techniques/) | [`captcha_bypassing_techniques.md`](./site/content/android/01-Recipes/Anti-Detection/captcha_bypassing_techniques.md) |
| **Android Device Fingerprinting Internals & Spoofing Strategies** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/device_fingerprinting_and_bypass/) | [`device_fingerprinting_and_bypass.md`](./site/content/android/01-Recipes/Anti-Detection/device_fingerprinting_and_bypass.md) |
| **Bypassing Frida Detection & Anti-Instrumentation Checks** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/frida_anti_debugging/) | [`frida_anti_debugging.md`](./site/content/android/01-Recipes/Anti-Detection/frida_anti_debugging.md) |
| **Mobile App Security Architecture & Anti-Bot Risk Control** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/mobile_app_sec_and_anti_bot/) | [`mobile_app_sec_and_anti_bot.md`](./site/content/android/01-Recipes/Anti-Detection/mobile_app_sec_and_anti_bot.md) |
| **[R42] Play Integrity API & Hardware Key Attestation (TEE / StrongBox) Countermeasures** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/play_integrity_and_key_attestation/) | [`play_integrity_and_key_attestation.md`](./site/content/android/01-Recipes/Anti-Detection/play_integrity_and_key_attestation.md) |
| **Bypassing Xposed / LSPosed Detection Mechanisms** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/anti-detection/xposed_anti_debugging/) | [`xposed_anti_debugging.md`](./site/content/android/01-Recipes/Anti-Detection/xposed_anti_debugging.md) |

#### [Unpacking & ELF/SO Reconstruction](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Unpacking Hardened Apps & Reconstructing Dumped ELF/SO Binaries with Frida** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/frida_unpacking_and_so_fixing/) | [`frida_unpacking_and_so_fixing.md`](./site/content/android/01-Recipes/Unpacking/frida_unpacking_and_so_fixing.md) |
| **SO Binary Deobfuscation: Junk Instruction Identification & Automated Patching** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/so_obfuscation_deobfuscation/) | [`so_obfuscation_deobfuscation.md`](./site/content/android/01-Recipes/Unpacking/so_obfuscation_deobfuscation.md) |
| **Defeating SO `.init_array` & Inline String Obfuscation** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/so_string_deobfuscation/) | [`so_string_deobfuscation.md`](./site/content/android/01-Recipes/Unpacking/so_string_deobfuscation.md) |
| **Unpacking Packed Android Applications (DEX Memory Dumping & Repair)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/unpacking/un-packing/) | [`un-packing.md`](./site/content/android/01-Recipes/Unpacking/un-packing.md) |

#### [Network Protocols, TLS Fingerprints & White-Box Crypto](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Cryptographic Algorithm Identification & Runtime Key Extraction** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/crypto_analysis/) | [`crypto_analysis.md`](./site/content/android/01-Recipes/Network/crypto_analysis.md) |
| **JA3 TLS Fingerprinting Internals & Client Impersonation** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/ja3_fingerprinting/) | [`ja3_fingerprinting.md`](./site/content/android/01-Recipes/Network/ja3_fingerprinting.md) |
| **JA4+ TLS / QUIC Fingerprinting Architecture & Evasion** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/ja4_fingerprinting/) | [`ja4_fingerprinting.md`](./site/content/android/01-Recipes/Network/ja4_fingerprinting.md) |
| **Intercepting Android Network Traffic (HTTPS, HTTP/2, QUIC & Certificate Pinning)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/network_sniffing/) | [`network_sniffing.md`](./site/content/android/01-Recipes/Network/network_sniffing.md) |
| **[R43] Protobuf, gRPC & Proprietary Binary Serialization Protocol Reversing** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/protobuf_and_grpc_reversing/) | [`protobuf_and_grpc_reversing.md`](./site/content/android/01-Recipes/Network/protobuf_and_grpc_reversing.md) |
| **Detecting & Bypassing TLS Stack Fingerprinting in Mobile Apps** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/tls_fingerprinting_guide/) | [`tls_fingerprinting_guide.md`](./site/content/android/01-Recipes/Network/tls_fingerprinting_guide.md) |
| **[R44] White-Box Cryptography (AES/SM4) Reversing, Side-Channel (DCA) & Differential Fault Attack (DFA)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/network/whitebox_crypto_and_dfa/) | [`whitebox_crypto_and_dfa.md`](./site/content/android/01-Recipes/Network/whitebox_crypto_and_dfa.md) |

#### [JNI & Native Shared Libraries](https://overkazaf.github.io/reverse_engineering/android/01-recipes/native/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **JNI Architecture, Dynamic Registration (`RegisterNatives`) & Invocation Internals** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/native/jni_development/) | [`jni_development.md`](./site/content/android/01-Recipes/Native/jni_development.md) |
| **NDK Cross-Compilation, Linker Loading & ELF Shared Library Lifecycle** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/native/so_compilation/) | [`so_compilation.md`](./site/content/android/01-Recipes/Native/so_compilation.md) |

#### [Tactical Frida, eBPF & Emulation Scripts](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **ADB & Instrumentation Automation Utility Scripts** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/automation_scripts/) | [`automation_scripts.md`](./site/content/android/01-Recipes/Scripts/automation_scripts.md) |
| **C Stubs for Native Runtime Emulation & Device Fingerprint Generation** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/c_for_emulation/) | [`c_for_emulation.md`](./site/content/android/01-Recipes/Scripts/c_for_emulation.md) |
| **eBPF Tracing Scripts for SSL Plaintext & Syscall Auditing** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/ebpf_scripts/) | [`ebpf_scripts.md`](./site/content/android/01-Recipes/Scripts/ebpf_scripts.md) |
| **Frida Tactical Script Playbook (Java, JNI, SSL, Crypto & Anti-Debug)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/frida_common_scripts/) | [`frida_common_scripts.md`](./site/content/android/01-Recipes/Scripts/frida_common_scripts.md) |
| **Native Layer Hooking Patterns (Inline Hooks, PLT/GOT, `ArtMethod` & Stalker)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/native_hooking/) | [`native_hooking.md`](./site/content/android/01-Recipes/Scripts/native_hooking.md) |
| **Objection Runtime Exploration & Memory Inspection Snippets** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/scripts/objection_snippets/) | [`objection_snippets.md`](./site/content/android/01-Recipes/Scripts/objection_snippets.md) |

#### [Device Farming, Containers & Proxy Infrastructure](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Engineering at Scale: Mobile Automation & Device Farming Architecture** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/automation_and_device_farming/) | [`automation_and_device_farming.md`](./site/content/android/01-Recipes/Automation/automation_and_device_farming.md) |
| **Dynamic Residential & Dial-Up IP Proxy Pool Engineering** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/dial_up_proxy_pools/) | [`dial_up_proxy_pools.md`](./site/content/android/01-Recipes/Automation/dial_up_proxy_pools.md) |
| **Containerized Reversing & Collection Infrastructure (Docker & Kubernetes)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/docker_deployment/) | [`docker_deployment.md`](./site/content/android/01-Recipes/Automation/docker_deployment.md) |
| **High-Availability Proxy Pool Architecture & Scrapy Integration** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/proxy_pool_design/) | [`proxy_pool_design.md`](./site/content/android/01-Recipes/Automation/proxy_pool_design.md) |
| **Scrapy Quick-Reference & Pipeline Cheat Sheet** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/scrapy/) | [`scrapy.md`](./site/content/android/01-Recipes/Automation/scrapy.md) |
| **Distributed Task Scheduling with Scrapy-Redis** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/scrapy_redis_distributed/) | [`scrapy_redis_distributed.md`](./site/content/android/01-Recipes/Automation/scrapy_redis_distributed.md) |
| **Android Virtualization, Redroid & Cloud Container Farms** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/virtualization_and_containers/) | [`virtualization_and_containers.md`](./site/content/android/01-Recipes/Automation/virtualization_and_containers.md) |
| **Cross-Platform Mobile/Web Anti-Scraping Countermeasures** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/01-recipes/automation/web_anti_scraping/) | [`web_anti_scraping.md`](./site/content/android/01-Recipes/Automation/web_anti_scraping.md) |

</details>

<details open>
<summary><b>02 · Static, Dynamic & Kernel Tooling Internals (15 Chapters)</b></summary>

#### [Static Decompilers & Disassemblers](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Ghidra Reverse Engineering, P-Code & Headless Scripting Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/ghidra_guide/) | [`ghidra_guide.md`](./site/content/android/02-Tools/Static/ghidra_guide.md) |
| **IDA Pro Disassembly, Decompiler & IDAPython Guide for ARM/ARM64** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/ida_pro_guide/) | [`ida_pro_guide.md`](./site/content/android/02-Tools/Static/ida_pro_guide.md) |
| **[T15] JADX Static Analysis, Deobfuscation Engine & `jadx-script` Automation Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/jadx_guide/) | [`jadx_guide.md`](./site/content/android/02-Tools/Static/jadx_guide.md) |
| **Radare2 / Rizin Binary Analysis & Patching Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/static/radare2_guide/) | [`radare2_guide.md`](./site/content/android/02-Tools/Static/radare2_guide.md) |

#### [Dynamic Instrumentation, Emulation & Kernel Tracing](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **eBPF on Android: eCapture, bpftrace & BTF Practical Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/ebpf_guide/) | [`ebpf_guide.md`](./site/content/android/02-Tools/Dynamic/ebpf_guide.md) |
| **Linux/Android eBPF Verifier, JIT, Maps & Probe Internals** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/ebpf_internals/) | [`ebpf_internals.md`](./site/content/android/02-Tools/Dynamic/ebpf_internals.md) |
| **Frida Complete CLI & JavaScript/TypeScript Instrumentation API Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/frida_guide/) | [`frida_guide.md`](./site/content/android/02-Tools/Dynamic/frida_guide.md) |
| **Frida Core Architecture: Gum, Interceptor, Stalker & Gadget Internals** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/frida_internals/) | [`frida_internals.md`](./site/content/android/02-Tools/Dynamic/frida_internals.md) |
| **KernelSU Kernel-Based Root & Module Practical Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/kernelsu_guide/) | [`kernelsu_guide.md`](./site/content/android/02-Tools/Dynamic/kernelsu_guide.md) |
| **KernelSU Kernel Hook & OverlayFS/Magic Mount Internals** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/kernelsu_internals/) | [`kernelsu_internals.md`](./site/content/android/02-Tools/Dynamic/kernelsu_internals.md) |
| **Unidbg ARM Emulation Framework Practical Guide (JNI/Syscall Mocking)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/unidbg_guide/) | [`unidbg_guide.md`](./site/content/android/02-Tools/Dynamic/unidbg_guide.md) |
| **Unidbg Internals: Unicorn/Dynarmic Backends, Linker & Virtual Memory** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/unidbg_internals/) | [`unidbg_internals.md`](./site/content/android/02-Tools/Dynamic/unidbg_internals.md) |
| **Xposed / LSPosed Module Development Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/xposed_guide/) | [`xposed_guide.md`](./site/content/android/02-Tools/Dynamic/xposed_guide.md) |
| **Xposed & ART Method Hooking Internals Deep Dive** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/dynamic/xposed_internals/) | [`xposed_internals.md`](./site/content/android/02-Tools/Dynamic/xposed_internals.md) |

#### [Diagnostic Cheat Sheets](https://overkazaf.github.io/reverse_engineering/android/02-tools/cheatsheets/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Complete ADB & Android Shell Diagnostic Command Reference** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/02-tools/cheatsheets/adb_cheatsheet/) | [`adb_cheatsheet.md`](./site/content/android/02-Tools/Cheatsheets/adb_cheatsheet.md) |

</details>

<details open>
<summary><b>03 · Production Architecture & Cross-Platform Case Studies (9 Chapters)</b></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Case Study: Multi-Layered Anti-Debugging, Inline SVC & Integrity Verification** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_anti_analysis_techniques/) | [`case_anti_analysis_techniques.md`](./site/content/android/03-Case-Studies/case_anti_analysis_techniques.md) |
| **Case Study: Flutter Dart AOT Snapshot (`libapp.so`) Reverse Engineering with Blutter/reFlutter** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_flutter_apps/) | [`case_flutter_apps.md`](./site/content/android/03-Case-Studies/case_flutter_apps.md) |
| **Case Study: Android Banking Trojan Unpacking, C2 Protocol & Overlay Triage** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_malware_analysis/) | [`case_malware_analysis.md`](./site/content/android/03-Case-Studies/case_malware_analysis.md) |
| **Case Study: Music Streaming App Audio Encryption & Custom Formats** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_music_apps/) | [`case_music_apps.md`](./site/content/android/03-Case-Studies/case_music_apps.md) |
| **[C09] Case Study: React Native (Hermes HBC Bytecode / JSI) & Kotlin Multiplatform (KMP) Reversing** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_react_native_and_kmp/) | [`case_react_native_and_kmp.md`](./site/content/android/03-Case-Studies/case_react_native_and_kmp.md) |
| **Case Study: Social Media App Telemetry & Anti-Bot Risk Control** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_social_media_and_anti_bot/) | [`case_social_media_and_anti_bot.md`](./site/content/android/03-Case-Studies/case_social_media_and_anti_bot.md) |
| **Case Study: Mainstream Super-App Request Signing & Encryption Architectures** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_study_app_encryption/) | [`case_study_app_encryption.md`](./site/content/android/03-Case-Studies/case_study_app_encryption.md) |
| **Case Study: Unity Game Reverse Engineering (`libil2cpp.so` & `global-metadata.dat`)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_unity_games/) | [`case_unity_games.md`](./site/content/android/03-Case-Studies/case_unity_games.md) |
| **Case Study: Video Streaming Apps & Widevine/Proprietary DRM Pipelines** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/03-case-studies/case_video_apps_and_drm/) | [`case_video_apps_and_drm.md`](./site/content/android/03-Case-Studies/case_video_apps_and_drm.md) |

</details>

<details>
<summary><b>04 · Android System Internals, Obfuscation & Lakehouse Engineering Reference (35 Chapters)</b></summary>

#### [Android & ARM64 Foundations (16)](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Android Four Core Components (Activity, Service, BroadcastReceiver, ContentProvider)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/android_components/) | [`android_components.md`](./site/content/android/04-Reference/Foundations/android_components.md) |
| **Binary `AndroidManifest.xml` (AXML) Structure & Entry-Point Analysis** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/android_manifest/) | [`android_manifest.md`](./site/content/android/04-Reference/Foundations/android_manifest.md) |
| **Android Studio, LLDB & JDWP Debugging Suite** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/android_studio_debug_tools/) | [`android_studio_debug_tools.md`](./site/content/android/04-Reference/Foundations/android_studio_debug_tools.md) |
| **Android 4.4 → 15 Security Evolution & Reverse Engineering Impact** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/android_version_security_evolution/) | [`android_version_security_evolution.md`](./site/content/android/04-Reference/Foundations/android_version_security_evolution.md) |
| **APK Container Format, V1/V2/V3/V4 Signing & Resources (`resources.arsc`)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/apk_structure/) | [`apk_structure.md`](./site/content/android/04-Reference/Foundations/apk_structure.md) |
| **ARM / ARM64 (AArch64) Assembly & Calling Conventions for Android Native RE** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/arm_assembly/) | [`arm_assembly.md`](./site/content/android/04-Reference/Foundations/arm_assembly.md) |
| **Android Runtime (ART) Internals: OAT/VDEX, JIT/AOT & `ArtMethod` Layout** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/art_runtime/) | [`art_runtime.md`](./site/content/android/04-Reference/Foundations/art_runtime.md) |
| **ELF Binary Inspection Toolchain (`readelf`, `objdump`, `nm`, `LIEF`)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/binary_analysis_toolkit/) | [`binary_analysis_toolkit.md`](./site/content/android/04-Reference/Foundations/binary_analysis_toolkit.md) |
| **Android Binder IPC Driver, Parcel Serialization & AIDL Security** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/binder_ipc/) | [`binder_ipc.md`](./site/content/android/04-Reference/Foundations/binder_ipc.md) |
| **Android Boot Image, Ramdisk, MagiskBoot & Generic Kernel Image (GKI 2.0)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/boot_image_and_gki/) | [`boot_image_and_gki.md`](./site/content/android/04-Reference/Foundations/boot_image_and_gki.md) |
| **DEX / MultiDEX Bytecode File Format & Class Verification** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/dex_format/) | [`dex_format.md`](./site/content/android/04-Reference/Foundations/dex_format.md) |
| **Android SELinux Mandatory Access Control & Policy Auditing** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/selinux/) | [`selinux.md`](./site/content/android/04-Reference/Foundations/selinux.md) |
| **Smali Disassembly Syntax, Registers & Bytecode Patching** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/smali_syntax/) | [`smali_syntax.md`](./site/content/android/04-Reference/Foundations/smali_syntax.md) |
| **Android ELF Shared Library (`.so`) Format, Dynamic Linking & Relocations** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/so_elf_format/) | [`so_elf_format.md`](./site/content/android/04-Reference/Foundations/so_elf_format.md) |
| **Time-Based One-Time Password (TOTP / RFC 6238) Cryptographic Internals** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/totp/) | [`totp.md`](./site/content/android/04-Reference/Foundations/totp.md) |
| **Cross-Architecture x86-64 vs ARM64 Assembly Reference** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/foundations/x86_and_arm_assembly_basics/) | [`x86_and_arm_assembly_basics.md`](./site/content/android/04-Reference/Foundations/x86_and_arm_assembly_basics.md) |

#### [AOSP Customization, Sandboxes & Obfuscation Internals (8)](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Designing an Automated Android Dynamic Analysis Sandbox** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/android_sandbox_implementation/) | [`android_sandbox_implementation.md`](./site/content/android/04-Reference/Advanced/android_sandbox_implementation.md) |
| **Building & Customizing AOSP ROMs for Transparent Dynamic Analysis** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/aosp_and_system_customization/) | [`aosp_and_system_customization.md`](./site/content/android/04-Reference/Advanced/aosp_and_system_customization.md) |
| **Deep AOSP Device Fingerprint Customization & Anti-Detection ROMs** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/aosp_device_modification/) | [`aosp_device_modification.md`](./site/content/android/04-Reference/Advanced/aosp_device_modification.md) |
| **Compiler-Level Junk Code & OLLVM Pass Internals** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/junk_code_and_ollvm_obfuscation/) | [`junk_code_and_ollvm_obfuscation.md`](./site/content/android/04-Reference/Advanced/junk_code_and_ollvm_obfuscation.md) |
| **Magisk Zygisk & LSPosed Framework Internals** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/magisk_lsposed_internals/) | [`magisk_lsposed_internals.md`](./site/content/android/04-Reference/Advanced/magisk_lsposed_internals.md) |
| **Constructing a Minimal Android RootFS Analysis Environment** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/minimal_android_rootfs/) | [`minimal_android_rootfs.md`](./site/content/android/04-Reference/Advanced/minimal_android_rootfs.md) |
| **Native SO Anti-Debugging (`ptrace`, `/proc`, Timing, Signals) & Obfuscation** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/so_anti_debugging_and_obfuscation/) | [`so_anti_debugging_and_obfuscation.md`](./site/content/android/04-Reference/Advanced/so_anti_debugging_and_obfuscation.md) |
| **Native SO Runtime Emulation Architecture (QEMU, Unicorn & Exagear)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/advanced/so_runtime_emulation/) | [`so_runtime_emulation.md`](./site/content/android/04-Reference/Advanced/so_runtime_emulation.md) |

#### [Risk-Control SDKs & Distributed Middleware (5)](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **UI Device Farming vs. Protocol/API Reversing: Architectural Trade-Off Matrix** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/automation_vs_api_reverse/) | [`automation_vs_api_reverse.md`](./site/content/android/04-Reference/Engineering/automation_vs_api_reverse.md) |
| **Distributed Reversing & RPC Middleware Stack** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/frameworks_and_middleware/) | [`frameworks_and_middleware.md`](./site/content/android/04-Reference/Engineering/frameworks_and_middleware.md) |
| **High-Throughput Message Queues (Kafka / RabbitMQ) in Distributed Collection** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/message_queues/) | [`message_queues.md`](./site/content/android/04-Reference/Engineering/message_queues.md) |
| **Redis Data Structures, Deduplication & Rate-Limiting Cheat Sheet** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/redis/) | [`redis.md`](./site/content/android/04-Reference/Engineering/redis.md) |
| **Designing & Building an Enterprise Mobile Risk-Control SDK (Blue-Team View)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/risk_control_sdk_build_guide/) | [`risk_control_sdk_build_guide.md`](./site/content/android/04-Reference/Engineering/risk_control_sdk_build_guide.md) |

#### [Lakehouse & Streaming Data Pipelines (6)](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/)

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Modern Lakehouse & Streaming ETL (Apache Iceberg, ClickHouse & DuckDB)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/data_warehousing_and_processing/) | [`data_warehousing_and_processing.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/data_warehousing_and_processing.md) |
| **Apache Flink Stateful Stream Processing** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/flink/) | [`flink.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/flink.md) |
| **Apache HBase Wide-Column NoSQL Storage** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/hbase/) | [`hbase.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/hbase.md) |
| **Apache Hive Distributed Data Warehousing** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/hive/) | [`hive.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/hive.md) |
| **Streaming Data Ingestion Queue Patterns** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/message_queues/) | [`message_queues.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/message_queues.md) |
| **Apache Spark Distributed Batch & Graph Processing** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/04-reference/engineering/data-analysis/spark/) | [`spark.md`](./site/content/android/04-Reference/Engineering/Data-Analysis/spark.md) |

</details>

<details>
<summary><b>05 · Academic Literature (S&P/USENIX/CCS/CHES), Open-Source & CTF Appendix (6 Chapters)</b></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **[X06] Top Security Conference Papers (S&P/USENIX/CCS/CHES), Research Channels & Dojos** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/05-appendix/academic_papers_and_channels/) | [`academic_papers_and_channels.md`](./site/content/android/05-Appendix/academic_papers_and_channels.md) |
| **Android & Binary Reverse Engineering CTF Platforms & Crackmes** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/05-appendix/ctf_platforms/) | [`ctf_platforms.md`](./site/content/android/05-Appendix/ctf_platforms.md) |
| **Curated Open-Source Android Reverse Engineering Ecosystem (2024–2026)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/05-appendix/github_projects/) | [`github_projects.md`](./site/content/android/05-Appendix/github_projects.md) |
| **Android & Binary Reverse Engineering Technical Glossary** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/05-appendix/glossary/) | [`glossary.md`](./site/content/android/05-Appendix/glossary.md) |
| **Books, Blogs & Official AOSP/ARM Reference Documentation** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/05-appendix/learning_resources/) | [`learning_resources.md`](./site/content/android/05-Appendix/learning_resources.md) |
| **Cookbook Recipe ID & Taxonomy System (v2.3)** | [Read Online](https://overkazaf.github.io/reverse_engineering/android/05-appendix/numbering/) | [`numbering.md`](./site/content/android/05-Appendix/numbering.md) |

</details>


---

### 🌐 Part II: Web Reverse Engineering Cookbook (83 Chapters)

- **Section Portal**: [https://overkazaf.github.io/reverse_engineering/web/](https://overkazaf.github.io/reverse_engineering/web/)
- **Offline E-Book**: [Download `web_reverse_engineering_cookbook.pdf` (v2.3)](https://overkazaf.github.io/reverse_engineering/pdf/web_reverse_engineering_cookbook.pdf)

<details open>
<summary><b>00 · Quick Start (3 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/00-quick-start/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Recipe: Analyzing & Automating Basic Web CAPTCHA Flows** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/00-quick-start/bypass_simple_captcha/) | [`bypass_simple_captcha.md`](./site/content/web/00-Quick-Start/bypass_simple_captcha.md) |
| **Recipe: Tracing & Decrypting Signed Web API Parameters** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/00-quick-start/decrypt_api_params/) | [`decrypt_api_params.md`](./site/content/web/00-Quick-Start/decrypt_api_params.md) |
| **Recipe: Writing Your First JavaScript Property/Function Hook** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/00-quick-start/your_first_hook/) | [`your_first_hook.md`](./site/content/web/00-Quick-Start/your_first_hook.md) |

</details>

<details open>
<summary><b>01 · Browser Architecture, V8 JIT, WebIDL & Wasm Foundations (10 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/01-foundations/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Modern Multi-Process Browser Architecture, OOPIF, Network Service & CDP Side-Channels** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/browser_architecture/) | [`browser_architecture.md`](./site/content/web/01-Foundations/browser_architecture.md) |
| **Cookies (`SameSite`/`HttpOnly`/CHIPS), IndexedDB & Browser Storage Lifecycles** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/cookie_and_storage/) | [`cookie_and_storage.md`](./site/content/web/01-Foundations/cookie_and_storage.md) |
| **Same-Origin Policy (SOP), CORS Preflights & Cross-Context Messaging** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/cors_and_same_origin_policy/) | [`cors_and_same_origin_policy.md`](./site/content/web/01-Foundations/cors_and_same_origin_policy.md) |
| **WebIDL Prototype Contracts, DOM/BOM Trees & 7 Node.js Sandbox Lie-Detection Traps** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/dom_and_bom/) | [`dom_and_bom.md`](./site/content/web/01-Foundations/dom_and_bom.md) |
| **HTTP/1.1, HTTP/2, HTTP/3 & HTTPS Protocol Framing** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/http_https_protocol/) | [`http_https_protocol.md`](./site/content/web/01-Foundations/http_https_protocol.md) |
| **JavaScript Closures, Prototypes, Descriptors & Async Event Loop for Reversers** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/javascript_basics/) | [`javascript_basics.md`](./site/content/web/01-Foundations/javascript_basics.md) |
| **V8 Four-Tier JIT Pipeline (Ignition → Sparkplug → Maglev → TurboFan) & Bytecode Internals** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/javascript_execution_mechanism/) | [`javascript_execution_mechanism.md`](./site/content/web/01-Foundations/javascript_execution_mechanism.md) |
| **TLS 1.2 / 1.3 Handshake, Cipher Suites & Session Keys (`SSLKEYLOGFILE`)** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/tls_ssl_handshake/) | [`tls_ssl_handshake.md`](./site/content/web/01-Foundations/tls_ssl_handshake.md) |
| **XHR, Fetch Streams, Beacon & Browser Network Interception Points** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/web_api_and_ajax/) | [`web_api_and_ajax.md`](./site/content/web/01-Foundations/web_api_and_ajax.md) |
| **WebAssembly (Wasm) Binary Format, Stack Machine, Linear Memory & JS FFI** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/01-foundations/webassembly_basics/) | [`webassembly_basics.md`](./site/content/web/01-Foundations/webassembly_basics.md) |

</details>

<details open>
<summary><b>02 · DevTools, MITM Proxies, Babel AST, V8 `d8` & Stealth Browsers (10 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/02-tooling/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Babel AST Parsing, Traversal, Scope Analysis & Code Transformation Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/ast_tools/) | [`ast_tools.md`](./site/content/web/02-Tooling/ast_tools.md) |
| **Chrome DevTools Mastery: Conditional/XHR Breakpoints, Overrides & Initiator Call Stacks** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/browser_devtools/) | [`browser_devtools.md`](./site/content/web/02-Tooling/browser_devtools.md) |
| **Burp Suite Deep-Dive Guide for Web Protocol Reversing & Custom Extensions** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/burp_suite_guide/) | [`burp_suite_guide.md`](./site/content/web/02-Tooling/burp_suite_guide.md) |
| **Charles Proxy HTTPS MITM, Map Local & Breakpoint Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/charles_guide/) | [`charles_guide.md`](./site/content/web/02-Tooling/charles_guide.md) |
| **Fiddler Classic & FiddlerScript Traffic Manipulation Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/fiddler_guide/) | [`fiddler_guide.md`](./site/content/web/02-Tooling/fiddler_guide.md) |
| **Node.js Inspector, VM Sandboxing (`vm2`/`isolated-vm`) & Environment Emulation Debugging** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/nodejs_debugging/) | [`nodejs_debugging.md`](./site/content/web/02-Tooling/nodejs_debugging.md) |
| **Puppeteer & Playwright Stealth Automation, CDP Injection & HAR Tracing** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/puppeteer_playwright/) | [`puppeteer_playwright.md`](./site/content/web/02-Tooling/puppeteer_playwright.md) |
| **Selenium, `nodriver` & Anti-Detection Browser Automation Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/selenium_guide/) | [`selenium_guide.md`](./site/content/web/02-Tooling/selenium_guide.md) |
| **V8 `d8` Shell, Bytecode Disassembly (`--print-bytecode`) & Engine Patching Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/v8_tools/) | [`v8_tools.md`](./site/content/web/02-Tooling/v8_tools.md) |
| **Wireshark & `tshark` Packet-Level TLS/HTTP2/QUIC Reversing Guide** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/02-tooling/wireshark_guide/) | [`wireshark_guide.md`](./site/content/web/02-Tooling/wireshark_guide.md) |

</details>

<details open>
<summary><b>03 · Core Web Reversing & Stealth Hooking Recipes (7 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **REST / GraphQL API Reconstruction & Anti-Replay Token Analysis** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/api_reverse_engineering/) | [`api_reverse_engineering.md`](./site/content/web/03-Basic-Recipes/api_reverse_engineering.md) |
| **Identifying Standard & Modified Web Crypto (AES/RSA/HMAC/SM2/SM4/MD5/SHA)** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/crypto_identification/) | [`crypto_identification.md`](./site/content/web/03-Basic-Recipes/crypto_identification.md) |
| **Defeating Infinite `debugger` Loops, Timing Checks & Console Traps** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/debugging_techniques/) | [`debugging_techniques.md`](./site/content/web/03-Basic-Recipes/debugging_techniques.md) |
| **Tracing Dynamic Tokens, Nonces & Encrypted Request Signatures** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/dynamic_parameter_analysis/) | [`dynamic_parameter_analysis.md`](./site/content/web/03-Basic-Recipes/dynamic_parameter_analysis.md) |
| **Stealth JavaScript Hooking (`Object.defineProperty`, `Proxy` & `Function.prototype.toString` Spoofing)** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/hooking_techniques/) | [`hooking_techniques.md`](./site/content/web/03-Basic-Recipes/hooking_techniques.md) |
| **Standardized Web JavaScript & Protocol Reverse Engineering Workflow** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/re_workflow/) | [`re_workflow.md`](./site/content/web/03-Basic-Recipes/re_workflow.md) |
| **WebSocket Framing, Binary Payload Hooking & Heartbeat State Machines** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/03-basic-recipes/websocket_reversing/) | [`websocket_reversing.md`](./site/content/web/03-Basic-Recipes/websocket_reversing.md) |

</details>

<details open>
<summary><b>04 · Advanced Recipes: Webpack/JSRPC, JSVMP, Wasm, gRPC-Web & Hardware Fingerprints (16 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Multi-Layer Anti-Scraping Defense Systems & Behavioral Telemetry Analysis** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/anti_scraping_deep_dive/) | [`anti_scraping_deep_dive.md`](./site/content/web/04-Advanced-Recipes/anti_scraping_deep_dive.md) |
| **Browser Fingerprinting Architecture, Entropy Analysis & Profile Consistency** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/browser_fingerprinting/) | [`browser_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/browser_fingerprinting.md) |
| **2D Canvas Fingerprinting Mechanics & Noise-Injection Detection** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/canvas_fingerprinting/) | [`canvas_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/canvas_fingerprinting.md) |
| **Advanced Behavioral & Proof-of-Work Challenge Architecture Analysis** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/captcha_bypass/) | [`captcha_bypass.md`](./site/content/web/04-Advanced-Recipes/captcha_bypass.md) |
| **Content Security Policy (CSP) Mechanics & Script Injection Constraints** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/csp_bypass/) | [`csp_bypass.md`](./site/content/web/04-Advanced-Recipes/csp_bypass.md) |
| **Commercial Frontend Hardening & Commercial Anti-Bot JS SDK Architecture (Akamai/PerimeterX/Kasada/瑞数)** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/frontend_hardening/) | [`frontend_hardening.md`](./site/content/web/04-Advanced-Recipes/frontend_hardening.md) |
| **HTTP/2 Multiplexing, HPACK/QPACK & HTTP/3 QUIC Protocol Reversing** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/http2_http3/) | [`http2_http3.md`](./site/content/web/04-Advanced-Recipes/http2_http3.md) |
| **AST-Driven JavaScript Deobfuscation (String Arrays, Control-Flow Unflattening & Constant Folding)** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/javascript_deobfuscation/) | [`javascript_deobfuscation.md`](./site/content/web/04-Advanced-Recipes/javascript_deobfuscation.md) |
| **JavaScript Virtual Machine Protection (JSVMP) Trace Logging, Opcode Lifting & Execution** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/javascript_vm_protection/) | [`javascript_vm_protection.md`](./site/content/web/04-Advanced-Recipes/javascript_vm_protection.md) |
| **[R22] Web Binary Protocols (Protobuf / gRPC-Web / MsgPack) & Streaming (SSE / Fetch `ReadableStream`) Reversing** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/protobuf_and_grpc_web_reversing/) | [`protobuf_and_grpc_web_reversing.md`](./site/content/web/04-Advanced-Recipes/protobuf_and_grpc_web_reversing.md) |
| **PWA & Service Worker Background Interception & Cache Encryption Reversing** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/pwa_service_worker/) | [`pwa_service_worker.md`](./site/content/web/04-Advanced-Recipes/pwa_service_worker.md) |
| **Web TLS / HTTP2 Fingerprinting (JA3/JA4/Akamai H2) & `curl_cffi` / Go `utls` Spoofing** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/tls_fingerprinting/) | [`tls_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/tls_fingerprinting.md) |
| **WebAssembly Static Decompilation (`wasm2c`/Ghidra) & Dynamic Memory Debugging** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webassembly_reversing/) | [`webassembly_reversing.md`](./site/content/web/04-Advanced-Recipes/webassembly_reversing.md) |
| **[R23] WebGL / WebGPU, AudioContext & Client Hints Hardware Fingerprinting & Lie-Detector Evasion** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webgl_audio_and_hardware_fingerprinting/) | [`webgl_audio_and_hardware_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/webgl_audio_and_hardware_fingerprinting.md) |
| **[R21] Webpack 5 / Vite Bundler Reversing, AST Minimal Dependency Extraction & WebSocket JSRPC** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webpack_and_bundler_reversing/) | [`webpack_and_bundler_reversing.md`](./site/content/web/04-Advanced-Recipes/webpack_and_bundler_reversing.md) |
| **WebRTC STUN/ICE IP Leakage & Media Device Fingerprinting Countermeasures** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/04-advanced-recipes/webrtc_fingerprinting/) | [`webrtc_fingerprinting.md`](./site/content/web/04-Advanced-Recipes/webrtc_fingerprinting.md) |

</details>

<details open>
<summary><b>05 · Industry Vertical Case Studies (6 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/05-case-studies/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Case Study: E-Commerce Signature Tokens & Dynamic Risk Telemetry** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_ecommerce/) | [`case_ecommerce.md`](./site/content/web/05-Case-Studies/case_ecommerce.md) |
| **Case Study: FinTech Encrypted Telemetry, Custom Key Exchange & Anti-Replay** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_financial/) | [`case_financial.md`](./site/content/web/05-Case-Studies/case_financial.md) |
| **Case Study: News Aggregator Dynamic Font Obfuscation & Payload Encoding** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_news_aggregator/) | [`case_news_aggregator.md`](./site/content/web/05-Case-Studies/case_news_aggregator.md) |
| **Case Study: Search Engine Behavioral Fingerprinting & Rate-Limit Tokens** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_search_engine/) | [`case_search_engine.md`](./site/content/web/05-Case-Studies/case_search_engine.md) |
| **Case Study: Social Platform Feed Pagination, JSVMP Signatures & Anti-Bot** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_social_media/) | [`case_social_media.md`](./site/content/web/05-Case-Studies/case_social_media.md) |
| **Case Study: Web Video Streaming MSE/EME Manifests & Segment Encryption** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/05-case-studies/case_video_streaming/) | [`case_video_streaming.md`](./site/content/web/05-Case-Studies/case_video_streaming.md) |

</details>

<details>
<summary><b>06 · Distributed Collection, Proxy Pools & Observability Engineering (7 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/06-engineering/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Modular Anti-Bot & Browser Context Pool Framework Design** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/06-engineering/anti_anti_scraping_framework/) | [`anti_anti_scraping_framework.md`](./site/content/web/06-Engineering/anti_anti_scraping_framework.md) |
| **Polyglot Data Storage Architecture (PostgreSQL, ClickHouse, Redis & Object Storage)** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/06-engineering/data_storage_solutions/) | [`data_storage_solutions.md`](./site/content/web/06-Engineering/data_storage_solutions.md) |
| **Distributed Collection Cluster Architecture & Fault-Tolerant Scheduling** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/06-engineering/distributed_scraping/) | [`distributed_scraping.md`](./site/content/web/06-Engineering/distributed_scraping.md) |
| **Containerizing Headless Browsers, JSRPC Workers & Crawlers with Docker** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/06-engineering/docker_deployment/) | [`docker_deployment.md`](./site/content/web/06-Engineering/docker_deployment.md) |
| **Decoupling Reversing Workers & Parsers via Distributed Message Queues** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/06-engineering/message_queue_application/) | [`message_queue_application.md`](./site/content/web/06-Engineering/message_queue_application.md) |
| **Prometheus / Grafana Observability, Signature Drift Detection & Alerting** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/06-engineering/monitoring_and_alerting/) | [`monitoring_and_alerting.md`](./site/content/web/06-Engineering/monitoring_and_alerting.md) |
| **Enterprise Proxy Rotation, Health Scoring &ASN Routing** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/06-engineering/proxy_pool_management/) | [`proxy_pool_management.md`](./site/content/web/06-Engineering/proxy_pool_management.md) |

</details>

<details>
<summary><b>07 · Tactical Hook, AST Deobfuscation & Crypto Detection Scripts (4 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/07-scripts/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Playwright / CDP Stealth Context & JSRPC Bridge Scripts** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/07-scripts/automation_scripts/) | [`automation_scripts.md`](./site/content/web/07-Scripts/automation_scripts.md) |
| **Automated S-Box, Magic Constant & WebCrypto Detection Scripts** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/07-scripts/crypto_detection_scripts/) | [`crypto_detection_scripts.md`](./site/content/web/07-Scripts/crypto_detection_scripts.md) |
| **Reusable Babel AST Deobfuscation Pass Scripts** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/07-scripts/deobfuscation_scripts/) | [`deobfuscation_scripts.md`](./site/content/web/07-Scripts/deobfuscation_scripts.md) |
| **Ready-to-Inject Tampermonkey / CDP Stealth Hook Script Library** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/07-scripts/javascript_hook_scripts/) | [`javascript_hook_scripts.md`](./site/content/web/07-Scripts/javascript_hook_scripts.md) |

</details>

<details>
<summary><b>08 · Crypto Magic Constants, Headers, Regex & Command Cheat Sheets (5 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Web Reversing CLI, cURL, `tshark` & Node/V8 One-Liner Cheat Sheet** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/common_commands/) | [`common_commands.md`](./site/content/web/08-Cheat-Sheets/common_commands.md) |
| **Cryptographic Magic Constants, IVs & Byte-Length Cheat Sheet** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/crypto_signatures/) | [`crypto_signatures.md`](./site/content/web/08-Cheat-Sheets/crypto_signatures.md) |
| **Security, Client-Hints, CORS & Caching HTTP Headers Cheat Sheet** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/http_headers/) | [`http_headers.md`](./site/content/web/08-Cheat-Sheets/http_headers.md) |
| **Token, JWT, Base64, URL & AST Extraction Regex Cheat Sheet** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/regex_patterns/) | [`regex_patterns.md`](./site/content/web/08-Cheat-Sheets/regex_patterns.md) |
| **Chrome DevTools, Burp Suite & VS Code Debugger Shortcuts** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/08-cheat-sheets/tool_shortcuts/) | [`tool_shortcuts.md`](./site/content/web/08-Cheat-Sheets/tool_shortcuts.md) |

</details>

<details>
<summary><b>09 · Production Reversing, Async Crawler & CI/CD Project Scaffolds (5 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/09-templates/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Async Python (`httpx`/`curl_cffi`) Collection Project Template** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/09-templates/basic_scraper/) | [`basic_scraper.md`](./site/content/web/09-Templates/basic_scraper.md) |
| **GitHub Actions Automated Testing & Container Deployment Pipeline** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/09-templates/cicd_pipeline/) | [`cicd_pipeline.md`](./site/content/web/09-Templates/cicd_pipeline.md) |
| **Distributed Worker + Queue + Storage Project Template** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/09-templates/distributed_crawler/) | [`distributed_crawler.md`](./site/content/web/09-Templates/distributed_crawler.md) |
| **Production `Dockerfile` & `docker-compose.yml` Browser/Worker Template** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/09-templates/docker_setup/) | [`docker_setup.md`](./site/content/web/09-Templates/docker_setup.md) |
| **Standard Web Reverse Engineering Workspace & AST/RPC Scaffold** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/09-templates/reverse_project/) | [`reverse_project.md`](./site/content/web/09-Templates/reverse_project.md) |

</details>

<details>
<summary><b>10 · Field Troubleshooting Playbooks (6 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **Diagnosing Silent 403/429 Blocks, TLS Mismatches & Sandbox Detection** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/anti_scraping_issues/) | [`anti_scraping_issues.md`](./site/content/web/10-Troubleshooting/anti_scraping_issues.md) |
| **Resolving Character Encoding, Font Mapping, BigInt Precision & Protobuf Drift** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/data_issues/) | [`data_issues.md`](./site/content/web/10-Troubleshooting/data_issues.md) |
| **Fixing Headless Chrome `/dev/shm` Crashes, Zombie Processes & Fonts in Docker** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/docker_issues/) | [`docker_issues.md`](./site/content/web/10-Troubleshooting/docker_issues.md) |
| **Troubleshooting OOM Crashes, SourceMap Traps & Worker Breakpoints** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/javascript_debugging/) | [`javascript_debugging.md`](./site/content/web/10-Troubleshooting/javascript_debugging.md) |
| **Debugging HTTP/2 Framing, TLS Handshake Failures & Proxy Leaks** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/network_issues/) | [`network_issues.md`](./site/content/web/10-Troubleshooting/network_issues.md) |
| **Fixing Charles/Burp Cert Trust, CDP Port Conflicts & AST Memory Limits** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/10-troubleshooting/tool_issues/) | [`tool_issues.md`](./site/content/web/10-Troubleshooting/tool_issues.md) |

</details>

<details>
<summary><b>11 · Top Academic Papers, Practice Dojos & Open-Source Ecosystem (4 Chapters)</b> — <a href="https://overkazaf.github.io/reverse_engineering/web/11-resources/">Section Index</a></summary>

| Chapter / Recipe | Live Cookbook | Markdown Source |
| :--- | :---: | :---: |
| **[X04] Top Web Security Papers (S&P/CCS/USENIX/ICSE), Learning Channels & Practice Dojos** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/11-resources/academic_papers_and_channels/) | [`academic_papers_and_channels.md`](./site/content/web/11-Resources/academic_papers_and_channels.md) |
| **Frequently Asked Questions on Web Reverse Engineering & Legal Boundaries** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/11-resources/faq/) | [`faq.md`](./site/content/web/11-Resources/faq.md) |
| **Curated Open-Source Web Reversing, AST & Stealth Browser Projects** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/11-resources/github_projects/) | [`github_projects.md`](./site/content/web/11-Resources/github_projects.md) |
| **V8, Chromium, W3C/WHATWG & Cryptography Reference Library** | [Read Online](https://overkazaf.github.io/reverse_engineering/web/11-resources/learning_resources/) | [`learning_resources.md`](./site/content/web/11-Resources/learning_resources.md) |

</details>


---

## ⚡ Quick Start: Local Preview, CTF Dojo & Offline PDFs

### 1. Run the Hugo Documentation Site Locally

Requires **Hugo Extended** (`v0.147.7+` recommended):

```bash
git clone --recursive https://github.com/overkazaf/reverse_engineering.git
cd reverse_engineering/site
hugo server -D
# Open http://localhost:1313/reverse_engineering/
```

### 2. Tackle the 4-Stage AI / LLM Deobfuscation CTF Challenge

Inspect how modern control-flow flattening, Mixed Boolean-Arithmetic (MBA), and anti-agent honeypot traps challenge both human analysts and LLM agents:

```bash
cd challenges/llm-deobfuscation
# Disassemble or load llm_challenge.so into IDA Pro / Ghidra to analyze verify_key()
objdump -d llm_challenge.so > challenge.asm

# Build and run the verification harness against your recovered 20-byte key
gcc -o test_challenge test_challenge.c -L. -lllm_challenge -Wl,-rpath,.
./test_challenge
```

### 3. Rebuild Both Offline PDF E-Books

```bash
pip install mistune weasyprint pillow pyyaml
python3 generate_pdf.py all -w 8
# Outputs:
#   output/android_reverse_engineering_cookbook.pdf
#   output/web_reverse_engineering_cookbook.pdf
```

See **[QUICK_START.md](./QUICK_START.md)** for full environment troubleshooting and Docker/NDK playground instructions.

---

## 🗂️ Repository Architecture

```text
reverse_engineering/
├── site/                               # Primary Hugo documentation site (FixIt theme)
│   ├── hugo.toml                       # Hugo site & search configuration
│   ├── layouts/                        # Custom link-resolution hooks (0 broken links across 16,500+ refs)
│   ├── static/pdf/                     # Published v2.3 Android & Web offline PDF cookbooks
│   └── content/
│       ├── android/                    # Android Reverse Engineering Cookbook (111 leaf chapters)
│       └── web/                        # Web Reverse Engineering Cookbook (83 leaf chapters)
├── challenges/
│   └── llm-deobfuscation/              # 4-stage OLLVM + MBA + Anti-Agent CTF binary & C source
├── android_reversing/                  # Native JNI & Enterprise Risk-Control SDK playgrounds + archives
├── web_reversing/                      # Legacy MkDocs archive & helper scripts
├── scripts/cross-post/                 # Automated Dev.to technical article syndication utility
├── generate_pdf.py                     # Multi-process WeasyPrint PDF book compiler
├── QUICK_START.md                      # Step-by-step local setup & lab execution guide
└── CHANGELOG.md                        # Release history through v2.3
```

---

## 🤝 Human-AI Collaborative Engineering Lineage

This repository is an open engineering artifact co-evolved by a human security researcher and multi-generation frontier AI coding agents under strict verification gates:

| Role | Contributor / Agent | Core Responsibility |
| :--- | :--- | :--- |
| **Chief Architect & Editor** | **`+5` (`overkazaf`)** | Taxonomy design, real-world adversarial threat modeling, CTF challenge design & final technical review |
| **Literature & Domain Survey** | **Gemini Pro 3.0** | Security mechanism evolution timelines & cross-domain reference curation |
| **Hugo Platform & Build Tooling** | **Claude Code Opus 4.5** | Unified Hugo migration, CI/CD pipelines, WeasyPrint PDF engine & challenge harness scaffolding |
| **Deep Chapters, Labs & Citation Audit (v2.1–v2.3)** | **Carbon (Google Antigravity)** | Authored 11 frontier chapters, injected 24+ runnable Hands-on Labs, purged legacy unverified arXiv citations in favor of 100% verified S&P/USENIX/CCS/CHES papers, and verified 16,500+ internal links |

---

## 📜 License & Ethical Research Disclaimer

Released under the **[MIT License](./LICENSE)** (online site content dual-licensed under **CC BY-NC-SA 4.0** where noted).

> **Important Disclaimer**: All articles, instrumentation scripts, and binary challenges in this repository are provided **strictly for authorized security research, academic study, and defensive engineering**. Users must comply with all applicable laws and target terms of service. Neither the author nor contributors assume liability for unauthorized use or misuse.
