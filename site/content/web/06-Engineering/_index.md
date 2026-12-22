---
title: "工程实践 - Engineering"
date: 2025-07-20
tags: ["Web", "分布式爬虫", "代理池", "消息队列", "Docker", "监控"]
weight: 60
---

单点算法破解只是起点，稳定、低成本、可观测的规模化运行才是工程价值的体现。本章系统讲解大规模采集与逆向 RPC 服务的分布式架构设计、代理池治理、存储与队列选型、容器化编排及生产级监控告警体系。

## 章节导航

### 分布式调度与反反爬架构
- [分布式爬虫系统架构](distributed_scraping/) - Master-Worker 调度模型、URL 去重分片、容错恢复与弹性扩缩容
- [通用反反爬对抗框架设计](anti_anti_scraping_framework/) - 插件化指纹轮换、签名 RPC 网关池、自适应退避与熔断降级
- [高可用代理池管理](proxy_pool_management/) - 多源代理接入、异步测速评分、按域名冷却调度与失败自动剔除

### 存储与异步中间件
- [数据存储方案选型](data_storage_solutions/) - MySQL、MongoDB、PostgreSQL、Redis 与 Elasticsearch 混合存储实践
- [消息队列在采集系统中的应用](message_queue_application/) - 利用 RabbitMQ / Kafka 实现任务解耦、优先级调度与流量削峰

### 容器化运维与可观测性
- [Docker 容器化部署](docker_deployment/) - 无头浏览器镜像体积优化、多服务 `docker-compose` 编排与资源隔离
- [监控与告警体系](monitoring_and_alerting/) - Prometheus 指标埋点、Grafana 可视化大盘与成功率暴跌自动告警
