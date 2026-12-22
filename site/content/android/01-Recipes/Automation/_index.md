---
title: "自动化工程"
date: 2025-02-04
tags: ["自动化", "Android", "代理池", "Docker", "Scrapy"]
weight: 30
---

本节围绕逆向工程的工程化落地，涵盖真机/云手机群控、动态住宅代理池搭建、分布式调度以及容器化部署等内容，旨在将单点的逆向分析成果转化为可规模化稳定运行的生产系统。

## 章节导航

### 自动化与反爬体系
- [工程化：自动化与群控系统](automation_and_device_farming/) - 多设备群控架构设计、连接稳定性与自动化任务编排
- [反爬虫技术全面指南](web_anti_scraping/) - 深入理解跨端主流反爬虫机制及其工程级对抗方法

### 代理池与分布式采集
- [逆向技术：动态住宅 IP 代理池](dial_up_proxy_pools/) - ADSL 拨号与 4G/5G 蜂窝移动代理池的搭建方案
- [代理池设计与 Scrapy 集成](proxy_pool_design/) - 高可用代理池健康评分调度架构及中间件集成
- [Scrapy 快速入门备忘录](scrapy/) - Scrapy 异步爬虫框架核心组件与并发调优速查
- [Scrapy-Redis 分布式爬虫架构](scrapy_redis_distributed/) - 基于 Redis 共享队列的多节点分布式采集与断点续爬

### 部署与虚拟化基础设施
- [容器化部署：Docker 与 Kubernetes 实战](docker_deployment/) - 使用 Docker / K8s 编排逆向签名服务与采集节点
- [虚拟化与容器化技术](virtualization_and_containers/) - Redroid 容器云手机与虚拟化技术在移动端逆向中的应用
