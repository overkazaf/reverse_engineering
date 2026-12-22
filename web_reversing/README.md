# Web 逆向工程烹饪食谱 (Web RE Cookbook)

> **重要说明**：本项目最新在线文档已统一迁移并持续维护于仓库主站目录 **[`../site/content/web/`](../site/content/web/)**（由 Hugo 驱动），在线阅读地址：**[https://overkazaf.github.io/reverse_engineering/web/](https://overkazaf.github.io/reverse_engineering/web/)**。

欢迎来到 **Web 逆向工程烹饪食谱**！这是一个采用**场景驱动（配方式）**组织的 Web 逆向与反爬虫对抗知识库。

---

## 内容概览

本手册共分为 **12 大模块（78 篇文档）**，系统覆盖从浏览器底层到大规模工程落地的完整链路：

```text
site/content/web/               # 当前活跃主站目录 (与本目录 docs/ 结构对应)
├── 00-Quick-Start/             # 快速入门：第一个 JS Hook、API 参数解密、简单验证码突破
├── 01-Foundations/             # 基础原理：HTTP/HTTPS、TLS 握手、浏览器架构、JS 执行机制、DOM/BOM、Wasm 基础
├── 02-Tooling/                 # 工具指南：DevTools、Burp Suite、Charles、Fiddler、Wireshark、Playwright、Selenium、AST、Node 调试、V8 工具
├── 03-Basic-Recipes/           # 基础配方：标准化流程、调试与反反调试、Hook/Proxy 劫持、API 逆向、加密识别、动态参数、WebSocket
├── 04-Advanced-Recipes/        # 进阶配方：OB 反混淆、JSVMP、Wasm 逆向、反爬深度剖析、浏览器/Canvas/WebRTC/TLS 指纹、验证码、CSP、HTTP2/3、PWA
├── 05-Case-Studies/            # 案例研究：电商、社交媒体、金融高风控、视频流媒体 DRM、新闻聚合、搜索引擎
├── 06-Engineering/             # 工程实践：分布式爬虫、代理池管理、多模存储、消息队列、Docker 部署、监控告警、反反爬框架
├── 07-Scripts/                 # 脚本集合：JS Hook 脚本、Babel AST 反混淆脚本、浏览器自动化脚本、加密算法自动识别脚本
├── 08-Cheat-Sheets/            # 速查手册：常用命令、加密常量特征、工具快捷键、正则表达式、HTTP Headers
├── 09-Templates/               # 项目模板：基础爬虫、逆向分析项目脚手架、Docker 配置、CI/CD 流水线、分布式爬虫模板
├── 10-Troubleshooting/         # 故障排查：网络异常、反爬封禁、JS 调试难点、工具配置、数据乱码、Docker 部署问题
└── 11-Resources/               # 资源附录：精选 GitHub 开源项目、学习资料汇总、常见问题 FAQ
```

---

## 快速开始

### 1. 使用 Hugo 预览最新主站（推荐）

```bash
# 在仓库根目录执行
git submodule update --init --recursive
cd site
hugo server -D
# 访问 http://localhost:1313/reverse_engineering/web/
```

### 2. 离线 PDF 阅读与重新生成

- **直接下载 PDF**：[`../site/static/pdf/web_reverse_engineering_cookbook.pdf`](../site/static/pdf/web_reverse_engineering_cookbook.pdf)
- **重新构建 PDF**（仓库根目录执行）：
  ```bash
  python generate_pdf.py web
  ```

### 3. 历史 MkDocs 本地运行（归档兼容）

本目录下的 `docs/` 与 `mkdocs.yml` 为早期迁移至 Hugo 前的归档版本；日常编辑与新增内容请统一提交至 [`../site/content/web/`](../site/content/web/)。

---

## 许可证与免责声明

本项目遵循 **[MIT License](../LICENSE)**，所有技术内容仅供合法授权的安全研究、学术交流与防御建设参考，请勿用于任何未授权测试或非法采集用途。
