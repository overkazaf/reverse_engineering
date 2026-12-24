---
title: "数据仓库与计算引擎"
date: 2025-08-17
lastmod: 2026-12-24
type: posts
tags: ["大数据", "工程实践", "湖仓一体", "OLAP", "风控数仓", "ETL"]
weight: 10
---

# 数据仓库与计算引擎

> **📌 章节编号：`E05` · 最后更新：2026-12-24 (UTC+8)**
>
> 当通过大规模逆向采集集群或端侧风控探针捕获海量数据后（例如日增数十亿条 API 报文、商品价格快照与 **[JA4+ TLS 指纹](../../../01-Recipes/Network/ja4_fingerprinting.md)** 遥测日志），如何低成本落盘、容忍接口改版、实现亿级主键幂等去重并支撑亚秒级多维分析，决定了整个数据工程平台的上限。建议结合同系列专题阅读：**[消息队列](./message_queues.md)**、**[Apache Flink](./flink.md)**、**[Apache Spark](./spark.md)**、**[Hive](./hive.md)** 与 **[HBase](./hbase.md)**。

---

## 1. 逆向采集与风控遥测数据的四层数仓架构 (ODS -> DWD -> DWS -> ADS)

在工业级采集与反爬风控平台中，切忌将抓包原始报文直接写入业务报表库。标准工程实践采用**四层解耦数仓建模**，隔离上游接口改版抖动并保障数据可回溯性：

```mermaid
flowchart LR
    subgraph Ingest["采集与接入层"]
        P1["逆向采集集群 (JSON/Protobuf)"] --> MQ["Kafka / Pulsar 分区流"]
        P2["端侧风控 SDK / 网关探针"] --> MQ
    end

    subgraph Warehouse["现代四层湖仓流水线"]
        MQ -->|"Append-Only 无损落盘"| ODS["ODS 贴源操作层\n(原始报文 + 采集元数据)"]
        ODS -->|"Schema对齐 / 幂等Upsert去重"| DWD["DWD 明细数据层\n(列式压缩标准事实表)"]
        DWD -->|"滑动窗口 / 设备与子网预聚合"| DWS["DWS 汇总宽表层\n(分钟/小时级特征指标)"]
        DWS -->|"低延迟点查与多维OLAP"| ADS["ADS 应用服务层\n(实时风控封禁 / BI情报大盘)"]
    end
```

各层的核心工程职责与设计红线如下：

1. **ODS（Operational Data Store，贴源操作数据层）**：
   - **不可变原始落盘（Immutable Append-Only）**：将消息队列消费到的原始 JSON 字符串或二进制 Protobuf Base64/Bytes 连同采集信封元数据（`ingest_ts`、代理出口 IP、目标 App 版本号、HTTP 状态码）原样落盘。
   - **设计铁律**：ODS 层**严禁原地覆写或丢弃未识别字段**。一旦下游解析规则写错或目标 App 悄然上线新加密字段，ODS 是唯一支持“时光倒流”重放洗数的后悔药。
2. **DWD（Data Warehouse Detail，明细事实层）**：
   - **Schema 漂移容错归一化**：将不同版本 App 异构报文提取为统一的强类型核心列（如 `event_id`、`device_id`、`ja4_fp`、`route`），同时保留一个半结构化扩展列（`ext_json` / `MAP<STRING, STRING>`）兜底存放实验性字段。
   - **主键幂等去重**：由于采集端超时重试与 Kafka `At-Least-Once` 投递语义，ODS 普遍存在 `5%~20%` 的重复报文。DWD 层依据业务唯一键（如 `item_id + snapshot_hour` 或 `event_id`）配合时间戳执行 `Last-Write-Wins` 幂等合并，并转换为高压缩比列式格式（Parquet + ZSTD）。
3. **DWS（Data Warehouse Summary，轻度汇总层）**：
   - 围绕高频分析实体（**设备指纹 `device_id`**、**代理 `/24` 子网**、**商品 SKU**、**账号 UID**）按固定时间粒度（1 分钟、1 小时、1 天）预聚合请求频次、去重设备数（`UV` / HyperLogLog）、指纹熵值与报错率，消除下游重复扫描百亿行明细的算力浪费。
4. **ADS（Application Data Service，应用数据服务层）**：
   - 直接面向实时风控策略引擎输出高危子网/设备封禁名单，或面向商业情报系统提供毫秒级多维钻取接口。

---

## 2. 存储与计算引擎演进：从传统 Lambda 到流批一体湖仓与列式 OLAP

### 2.1 经典大数据基石：Hive vs. HBase

数据仓库与在线业务数据库（OLTP）不同，其核心目标是吞吐海量结构化与半结构化分析查询（OLAP）。在 Hadoop 生态体系中，**[Hive](./hive.md)** 与 **[HBase](./hbase.md)** 分别代表了离线批量数仓与实时随机 KV 存储的两极：

- **Hive（离线数据仓库基础架构）**：
  - **核心思想**：允许使用标准 **SQL（HiveQL）** 查询存储在 HDFS 或对象存储（S3/OSS）上的 PB 级数据集（CSV、Parquet、ORC），将 SQL 编译为 MapReduce、Tez 或 Spark 分布式任务执行。
  - **元数据（Metastore）**：记录“库表列结构”与底层分布式文件路径之间的映射关系，本质上是“给分布式文件系统套上结构化 SQL 外壳”，至今仍是湖仓生态（Iceberg/Trino/Spark）通用的目录元数据标准之一。
  - **适用场景**：TB/PB 级非实时历史数据离线 ETL 清洗、全量特征回溯与日度 BI 报表。
- **HBase（分布式面向列族 NoSQL 数据库）**：
  - **核心特点**：构建于 HDFS 之上、源自 Google Bigtable 架构；专为**数十亿行 × 数百万稀疏列**设计，按列族（Column Family）物理聚簇存储，无模式（Schemaless）动态扩列，提供**毫秒级随机点查与单行写入**能力。
  - **适用场景**：海量设备指纹画像库随机点查、爬虫 URL 状态表在线读写、实时采集流的高吞吐 KV 落地层。

| 特性 | Hive | HBase |
| :--- | :--- | :--- |
| **系统定位** | 离线数据仓库 (SQL on Hadoop/Object Store) | 分布式 NoSQL 数据库 (面向列族 KV/宽表) |
| **核心用途** | 大规模批量全表/分区扫描分析 (OLAP) | 海量数据低延迟按 RowKey 随机读写 (OLTP/KV) |
| **查询延迟** | 高（分钟级至十秒级） | 极低（单键点查毫秒级，但跨维度全表聚合极慢） |
| **数据模型** | 强结构化二维表（分区目录映射） | 半结构化 / 无模式稀疏多版本映射表 |
| **交互接口** | 标准 SQL (HiveQL) | Java API, Shell, Thrift / gRPC |

### 2.2 分布式计算双雄：Spark vs. Flink

存储层负责安放数据，分布式计算引擎则负责驱动大规模内存与流式转换：

- **[Apache Spark](./spark.md)（统一批处理与机器学习计算引擎）**：
  - **RDD 与血缘容错（Lineage）**：以弹性分布式数据集（RDD）为底座，分区丢失时可沿转换血缘自动重算；上层 **DataFrame & Spark SQL** 借助 Catalyst 优化器与 Tungsten 堆外内存管理自动生成高效执行计划，并集成 Spark Streaming（微批处理）、MLlib 机器学习与 GraphX 图计算。
  - **适用场景**：TB 级历史采集数据批量清洗重算、复杂多表 Shuffle Join 以及离线风控图谱/模型训练。
- **[Apache Flink](./flink.md)（真正事件驱动的流计算引擎）**：
  - **流为核心（True Streaming）**：秉持“一切皆是流，批是流的特例”设计哲学，逐条事件（Per-event）触发计算；内置高性能 **RocksDB 增量检查点状态后端**、Event-Time 水位线（Watermark）乱序处理及滚动/滑动/会话窗口与 CEP 复杂事件处理。
  - **适用场景**：毫秒级实时反爬风控规则判定、Kafka -> 湖仓的流式实时清洗入湖、实时监控告警大盘。

| 特性 | Spark | Flink |
| :--- | :--- | :--- |
| **核心计算模型** | 批处理优先（流为微批次 Micro-batch） | 原生流处理优先（逐条事件驱动 Per-event） |
| **端到端延迟** | 秒级至分钟级 | 毫秒级至亚秒级 |
| **状态与窗口能力** | 基础时间窗口，状态体量受微批调度制约 | TB 级 RocksDB 本地状态 + 任意时间/计数/会话窗口 |
| **生态优势** | 离线 ETL、交互式分析与 AI/ML 生态最成熟 | 实时流计算、CDC 同步与实时风控领域的事实标准 |

### 2.3 2025–2026 现代湖仓一体与实时列式 OLAP 选型矩阵

传统的 **Lambda 架构**（离线用 `Hive + Spark` 跑 T+1 批处理，实时用 `HBase + Flink` 跑在线链路）在逆向工程与风控实战中暴露出两大痛点：**两套代码口径不一致**，且 **HBase 面对非 RowKey 前缀的多维自由组合过滤（例如“查过去 10 分钟某 JA4 指纹在所有 ASN 下的请求分布”）性能极差**。

现代数据架构已全面演进为**“流批一体湖仓表格式（Apache Iceberg / Apache Paimon）+ 实时向量化列式 OLAP（ClickHouse / StarRocks）+ 单机嵌入式分析（DuckDB）”**的组合：

| 存储/分析引擎 | 架构类别 | 单节点写入吞吐 | 主键点查延迟 | 多维聚合 OLAP 延迟 | Upsert 更新/去重机制 | 压缩比 (相对原始 JSON) | 逆向采集与风控典型定位 |
| :--- | :--- | :---: | :---: | :---: | :--- | :---: | :--- |
| **Hive (Parquet)** | 传统离线数仓 | 高（批量写） | 不支持 | 10s – 分钟级 | 分区级全量覆写（代价极高） | 12x – 20x | 冷数据归档与超大规模 T+1 批处理 |
| **HBase** | 分布式列族 KV | 极高（LSM-Tree） | **1 – 5 ms** | 差（需全表扫） | 原生按 `RowKey + Timestamp` 覆写 | 3x – 6x | 百亿级设备 ID 历史画像在线点查 |
| **Apache Iceberg** | 开放数据湖表格式 | 高（微批/分钟级） | 秒级 | 秒级（配 Trino/Spark） | Copy-on-Write 或 Merge-on-Read 删除文件 | 15x – 22x | 对象存储（S3/OSS）上的 PB 级开放特征湖 |
| **Apache Paimon** | **流式湖仓表格式** | **极高（LSM 桶）** | 百毫秒级 | 秒级 | **原生 LSM 主键合并引擎 & Changelog 流** | 12x – 18x | Flink 流式秒级去重入湖，替代双写 Lambda |
| **ClickHouse / StarRocks** | **实时列式 MPP OLAP** | **数十万行/秒/节点** | 10 – 50 ms | **亚秒级 (50–500 ms)** | `ReplacingMergeTree` 异步合并 / StarRocks Delete Vector 实时主键更新 | **15x – 25x** | 实时风控遥测多维检索、百亿抓包日志交互式钻取 |
| **DuckDB** | **嵌入式进程内 OLAP** | 十万行/秒（本地） | 毫秒级 | **毫秒至百毫秒级** | 本地 ACID 事务 `INSERT ON CONFLICT` | 12x – 20x | 逆向研究员单机零运维直查本地数十 GB `.parquet`/`.jsonl` 样本包 |

> [!TIP]
> **逆向团队轻量化实战配方**：在日增千万条以内的中等规模采集项目中，无需一上来部署沉重的 Hadoop 集群；使用 **单节点 ClickHouse（或本地 Parquet 文件 + DuckDB）** 即可在普通 NVMe 服务器上轻松支撑百亿行遥测日志的秒级 `GROUP BY ja4_fp, subnet_24` 聚合排查！

---

## 3. 海量采集流水线三大工程难题与解法

### 3.1 难题一：亿级 URL / 设备 ID 幂等去重

当爬虫集群在 1000 个并发 Worker 上持续抓取商品或评论流，或风控网关汇总多机房上报时，如何低成本拦截或合并十亿级重复实体？按延迟与精确度要求分为三级武器库：

1. **内存精确位图去重（`RoaringBitmap` 64-bit）**：
   若目标实体 ID 为连续或半连续 64 位整数（如自增帖子 ID、用户 UID，或经全局字典映射后的设备序号），切勿将字符串直接塞入 Redis `SET`（1 亿个 32 字节字符串在 Redis 中开销超过 8 GB，而 BloomFilter 存在误判且不支持删除）。使用 **64 位分段压缩位图 `Roaring64NavigableMap`**，1 亿个密集/半稀疏整数仅占 **15 MB – 120 MB 内存**，且交并差集（如计算“昨日活跃且今日仍用同一代理 IP 的设备集”）完全由 CPU SIMD 指令在毫秒内完成。
2. **流计算窗口精确去重（Flink KeyedState + RocksDB + TTL）**：
   在数据进入 DWD 层之前，按 `keyBy(event_id)` 路由至 Flink 算子本地的 **RocksDB 嵌入式状态后端**（内存放热块，落盘走本地 SSD），并配置 `StateTtlConfig`（例如保留 24 小时自动后台压缩清理过期键），即可用极小内存代价过滤掉绝大部分网络抖动引起的短周期重复投递。
3. **存储引擎落盘去重（ClickHouse `ReplacingMergeTree` vs. StarRocks 主键删除向量）**：
   - 在 ClickHouse 中建表指定 `ENGINE = ReplacingMergeTree(ingest_ts)`，写入时零锁追加极速落盘，后台 Merge 线程异步按排序键折叠重复行并保留最大 `ingest_ts` 版本；配合 `LowCardinality` 字典编码与 `ZSTD(3)` 压缩，单台 NVMe 节点即可轻松承载百亿级风控遥测明细：

```sql
-- ClickHouse 生产级 DWD 风控与采集明细表 (支持异步幂等去重 + 动态 JSON 扩展列)
CREATE TABLE dwd_risk_telemetry (
    dt          Date DEFAULT toDate(event_ts),
    event_id    String,
    event_ts    DateTime64(3, 'UTC'),
    ingest_ts   UInt64,
    app_ver     LowCardinality(String),
    route       LowCardinality(String),
    ja4_fp      LowCardinality(String),
    subnet_24   String,
    device_id   String,
    ext         JSON(max_dynamic_paths = 64)
)
ENGINE = ReplacingMergeTree(ingest_ts)
PARTITION BY toYYYYMM(dt)
-- 排序键决定列式压缩聚簇局部性与去重主键粒度 (注意去重基于完整 ORDER BY 键)
ORDER BY (dt, event_id)
SETTINGS index_granularity = 8192;

-- 查询阶段强一致幂等去重与多维子网聚簇统计
SELECT
    subnet_24,
    ja4_fp,
    count()                  AS total_reqs,
    uniqExact(device_id)     AS rotated_devices,
    avg(ext.risk_score::Float64) AS avg_risk
FROM dwd_risk_telemetry FINAL
WHERE dt = today() AND route = '/api/v2/item/detail'
GROUP BY subnet_24, ja4_fp
HAVING total_reqs >= 500 AND rotated_devices >= 100
ORDER BY total_reqs DESC;
```

   - 若需要落盘即严格唯一且避免查询期 `FINAL` 归并开销，可选用 **StarRocks Primary Key 模型**或 **Apache Paimon 主键表**——写入时通过内存/本地主键索引为旧版本标记轻量级 **Delete Vector（删除位图）**，读取时直接跳过失效行，无需昂贵的 `Merge-on-Read` 多路归并排序。

### 3.2 难题二：接口改版导致的 Schema Evolution（动态列演进）

逆向采集最痛苦的日常是**目标 App 静默热更或灰度发版**：今天 JSON 里的设备号叫 `device_id`，明天 4.2 版本改成嵌套对象 `tls_fp.ja4` 并新增 `attestation.risk_score`，线上同时存在新老 5 个版本的报文混流。若数仓采用僵硬的死板建表，要么解析报错断流，要么修改表结构锁表数小时。现代工程解法采用**“核心列 ID 演进 + 半结构化动态子列冷热分离”**：

- **基于唯一 Column ID 的无痛元数据演进（Iceberg / Paimon）**：传统 Hive Parquet 按“列名或位置”匹配数据，重命名列会导致历史文件读取为空。Iceberg 与 Paimon 为每一列分配全局递增整数 `field-id`，执行字段改名或扩列仅修改毫秒级元数据快照，**零重写历史 TB 级 Parquet 文件**：

```sql
-- Flink SQL + Apache Paimon 流批一体主键湖仓表 (自动 LSM 去重 + ZSTD 压缩)
CREATE TABLE paimon_dwd_telemetry (
    dt          STRING,
    event_id    STRING,
    event_ts    BIGINT,
    ingest_ts   BIGINT,
    device_id   STRING,
    ja4_fp      STRING,
    route       STRING,
    ext_json    STRING,
    PRIMARY KEY (dt, event_id) NOT ENFORCED
) PARTITIONED BY (dt) WITH (
    'bucket' = '16',
    'merge-engine' = 'deduplicate',
    'sequence.field' = 'ingest_ts',           -- 严格按最新采集时间戳幂等覆盖乱序重试包
    'changelog-producer' = 'lookup',          -- 直接向下游 DWS 流式产出净变更流
    'deletion-vectors.enabled' = 'true',      -- 开启删除向量加速 OLAP 直读
    'file.format' = 'parquet',
    'file.compression' = 'zstd',
    'file.compression.zstd-level' = '3'
);

-- 目标 App 4.2 版本新增字段或改名时：基于底层 Field-ID 演进，零重写历史 Parquet
ALTER TABLE paimon_dwd_telemetry RENAME device_id TO did;
ALTER TABLE paimon_dwd_telemetry ADD (play_integrity_verdict STRING, risk_score INT);
```

- **半结构化 JSON 动态子列自动提升（ClickHouse `JSON` 类型 / StarRocks Variant）**：DWD 建表时将稳定高频过滤字段（`event_ts`, `subnet_24`, `ja4_fp`, `route`）固化为顶层原生列，同时定义一个动态 `ext JSON` 列接收所有未预知扩展字段。引擎底层会自动把高频出现的 JSON 路径（如 `ext.attestation.risk_score`）拆分为独立列式子存储，既拥有无模式写入的弹性，又保留列式扫描的速度。

### 3.3 难题三：小文件爆炸合并（Compaction）与 Parquet / ZSTD 列式压缩调优

流式采集每 1 分钟触发一次刷盘，若按天 + 业务线拆分为 50 个分区，一天就会制造 `1440 × 50 = 72,000` 个几百 KB 的碎文件（**Small Files Problem**），直接拖垮对象存储 `LIST` 请求与元数据节点内存，并使列式压缩彻底失效。

**生产级列式存储与 Compaction 调优黄金参数**：
1. **异步分层 Compaction**：流写入阶段允许分钟级小文件快速提交可见，同时开启独立后台 Compaction 进程（如 Paimon Dedicated Compaction Job 或 Iceberg `rewrite_data_files`），将碎文件合并为 **256 MB – 512 MB** 的标准 Parquet 文件，内部 **Row Group 设为 128 MB**。
2. **聚簇排序键（Sort Order / Z-Order）放大字典与游程编码（RLE）**：写入 Parquet 或 ClickHouse 前，务必按**低基数高频过滤列 -> 高基数列**排序（例如 `ORDER BY (app_ver, route, ja4_fp, subnet_24, event_ts)`）。排序后成千上万行相同的 `ja4_fp` 与 `route` 物理紧邻，Parquet 字典编码（Dictionary Encoding）+ 游程编码（Run-Length Encoding）能将原本 36 字节的指纹字符串压缩至平均每行不足 2 比特！
3. **压缩算法果断选 `ZSTD (Level 3~6)`**：相比老旧的 `Snappy`（解压快但压缩比低）与 `GZIP`（压缩比尚可但 CPU 极慢），**Zstandard (`ZSTD`, Level 3)** 在同等 CPU 开销下比 Snappy 再省 `35%~45%` 磁盘与网络 I/O 带宽。在逆向工程师单机整理数万个抓包碎 `.jsonl` 文件时，也可用一条 **DuckDB** 命令瞬间完成排序合并压实：

```sql
-- DuckDB 单机零拷贝合并数万个碎 JSONL 抓包文件为聚簇排序的 ZSTD Parquet
COPY (
    SELECT *
    FROM read_json_auto('captures/2026-12-24/*.jsonl', union_by_name = true)
    QUALIFY row_number() OVER (PARTITION BY event_id ORDER BY ingest_ts DESC) = 1
    ORDER BY app_ver, route, ja4_fp, event_ts
) TO 'dwd_captures_20261224.parquet' (
    FORMAT PARQUET,
    COMPRESSION ZSTD,
    COMPRESSION_LEVEL 3,
    ROW_GROUP_SIZE 100000
);
```

---

## 4. 实战演练场 (Hands-on Lab)：零依赖本地实现 ODS->DWD->ADS 列式风控与采集流式 ETL 沙箱

下面提供一个**零外部依赖**（仅使用 Python 3 标准库 `sqlite3` 窗口分析引擎、`zlib` 块压缩与 `json`）的端到端工程沙箱 `lakehouse_etl_lab.py`。它浓缩复现了本章全部四大核心机制：
1. **行存 JSONL vs 列式转置块（Columnar Block）压缩率量化实测**；
2. **App `v4.1.0` 与 `v4.2.0` 混合 Schema 漂移兼容抽取 + `ext_json` 动态兜底**；
3. **消息队列 `17%+` 重复投递下的 `ON CONFLICT` 时间戳幂等 Upsert 去重**；
4. **SQL 滑动窗口函数（Window Function）实时揪出伪造海量随机设备 ID、但暴露相同 Go/uTLS `JA4` 指纹的高频采集代理子网**。

### 完整可运行代码 (`lakehouse_etl_lab.py`)

```python
#!/usr/bin/env python3
"""
lakehouse_etl_lab.py - Zero-dependency ODS -> DWD -> ADS Lakehouse & Risk OLAP Sandbox.
"""
import json
import random
import sqlite3
import zlib

COLUMNS = ("event_id", "event_ts", "ingest_ts", "app_ver", "subnet_24", "device_id", "ja4_fp", "route", "ext_json")


def generate_ods_stream(seed: int = 20261224) -> list[tuple[int, str]]:
    rng = random.Random(seed)
    ja4_pool = [
        "t13d1516h2_8daaf6152771_02713d6af862",  # OkHttp 4.12 / BoringSSL
        "t13d1715h2_5b57614c22b0_3d5424432f57",  # Cronet / Chromium
        "t13d1517h2_8daaf6152771_e5627efa2ab1",  # Android Conscrypt TLS
    ]
    routes = ["/api/v2/feed", "/api/v2/item/detail", "/api/v2/search", "/api/v2/comment"]
    ods: list[tuple[int, str]] = []
    base_ts = 1766563200

    for i in range(2400):
        ts = base_ts + rng.randint(0, 599)
        ip = f"114.24.{rng.randint(10, 45)}.{rng.randint(2, 250)}"
        dev, ja4, route = f"dev_{rng.randint(1, 600):04d}", rng.choice(ja4_pool), rng.choice(routes)
        if rng.random() < 0.55:  # Legacy App v4.1 flat schema
            doc = {"event_id": f"ev_norm_{i:05d}", "app_ver": "4.1.0", "event_ts": ts,
                   "client_ip": ip, "device_id": dev, "ja4": ja4, "route": route}
        else:  # Drifted App v4.2 nested schema
            doc = {"event_id": f"ev_norm_{i:05d}", "app_ver": "4.2.0", "event_ts": ts,
                   "client_ip": ip, "did": dev, "route": route, "tls_fp": {"ja4": ja4, "alpn": "h2"},
                   "attestation": {"verdict": "MEETS_DEVICE_INTEGRITY", "risk_score": rng.randint(5, 25)}}
        raw = json.dumps(doc, separators=(",", ":"))
        ods.append((ts + 1, raw))
        if rng.random() < 0.18:  # ~18% MQ At-Least-Once duplicate retry
            ods.append((ts + 4, raw))

    bot_ja4 = "t13d190900_9dc949149365_97f8aa674fd9"  # Custom Go/uTLS scraper fingerprint
    for idx, (subnet, burst) in enumerate([("203.0.113", 420), ("198.51.100", 260)]):
        for b in range(burst):
            ts = base_ts + 180 + rng.randint(0, 119)
            doc = {"event_id": f"ev_bot_{idx}_{b:04d}", "app_ver": "4.2.0", "event_ts": ts,
                   "client_ip": f"{subnet}.{rng.randint(2, 254)}",
                   "did": f"spoof_{idx}_{rng.randint(1, 180):04d}", "route": "/api/v2/item/detail",
                   "tls_fp": {"ja4": bot_ja4, "alpn": "h2"},
                   "attestation": {"verdict": "NONE", "risk_score": 92}}
            raw = json.dumps(doc, separators=(",", ":"))
            ods.append((ts + 1, raw))
            if b % 5 == 0:
                ods.append((ts + 5, raw))
    rng.shuffle(ods)
    return ods


def normalize_record(ingest_ts: int, raw_json: str) -> tuple:
    d = json.loads(raw_json)
    subnet_24 = ".".join(d["client_ip"].split(".")[:3]) + ".0/24"
    device_id = d.get("did") or d.get("device_id") or "unknown"
    ja4_fp = (d.get("tls_fp") or {}).get("ja4") or d.get("ja4") or "unknown"
    ext_json = json.dumps(d.get("attestation", {}), separators=(",", ":"))
    return (d["event_id"], int(d["event_ts"]), ingest_ts, d.get("app_ver", "unknown"),
            subnet_24, device_id, ja4_fp, d.get("route", "/"), ext_json)


def run_pipeline() -> None:
    ods_stream = generate_ods_stream()
    conn = sqlite3.connect(":memory:")
    conn.execute("PRAGMA journal_mode=WAL;")
    conn.executescript("""
        CREATE TABLE ods_raw (seq INTEGER PRIMARY KEY AUTOINCREMENT, ingest_ts INT, payload TEXT);
        CREATE TABLE dwd_telemetry (
            event_id TEXT PRIMARY KEY, event_ts INT, ingest_ts INT, app_ver TEXT,
            subnet_24 TEXT, device_id TEXT, ja4_fp TEXT, route TEXT, ext_json TEXT
        );
    """)
    conn.executemany("INSERT INTO ods_raw(ingest_ts, payload) VALUES (?, ?)", ods_stream)
    conn.executemany("""
        INSERT INTO dwd_telemetry VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
        ON CONFLICT(event_id) DO UPDATE SET ingest_ts=excluded.ingest_ts, ext_json=excluded.ext_json
        WHERE excluded.ingest_ts >= dwd_telemetry.ingest_ts;
    """, [normalize_record(ts, raw) for ts, raw in ods_stream])

    rows = conn.execute("SELECT * FROM dwd_telemetry").fetchall()
    row_jsonl = "\n".join(json.dumps(dict(zip(COLUMNS, r)), separators=(",", ":")) for r in rows).encode()
    row_zlib = len(zlib.compress(row_jsonl, level=6))
    col_zlib = sum(len(zlib.compress("\n".join(map(str, col)).encode(), level=6)) for col in zip(*rows))

    print("=== [1. Storage Layout Benchmark: Row JSONL vs Columnar Blocks] ===")
    print(f"Raw Row JSONL       : {len(row_jsonl):8,d} B ({len(rows):,d} deduplicated events)")
    print(f"Row-Oriented ZLIB   : {row_zlib:8,d} B (compression ratio: {len(row_jsonl)/row_zlib:5.2f}x)")
    print(f"Columnar Block ZLIB : {col_zlib:8,d} B (compression ratio: {len(row_jsonl)/col_zlib:5.2f}x)")

    ods_n, dwd_n = len(ods_stream), len(rows)
    v41, v42 = conn.execute("SELECT SUM(app_ver='4.1.0'), SUM(app_ver='4.2.0') FROM dwd_telemetry").fetchone()
    print("\n=== [2. ODS -> DWD Upsert Deduplication & Schema Drift Summary] ===")
    print(f"ODS Landed: {ods_n:,d} -> DWD Unique: {dwd_n:,d} (deduped {ods_n-dwd_n:,d} retries, {(ods_n-dwd_n)/ods_n*100:.1f}%)")
    print(f"Unified Schema Versions: v4.1.0={v41:,d} rows | v4.2.0={v42:,d} rows")

    ads_query = """
    WITH min_bucket AS (
        SELECT subnet_24, (event_ts / 60) AS m, COUNT(*) AS reqs,
               COUNT(DISTINCT device_id) AS devs, COUNT(DISTINCT ja4_fp) AS ja4_cnt, MAX(ja4_fp) AS top_ja4
        FROM dwd_telemetry GROUP BY subnet_24, (event_ts / 60)
    ),
    win AS (
        SELECT subnet_24, devs, ja4_cnt, top_ja4,
               SUM(reqs) OVER (PARTITION BY subnet_24 ORDER BY m ROWS BETWEEN 1 PRECEDING AND CURRENT ROW) AS r2m
        FROM min_bucket
    )
    SELECT subnet_24, MAX(r2m) AS peak_2m, SUM(devs), MIN(ja4_cnt), top_ja4
    FROM win GROUP BY subnet_24 HAVING peak_2m >= 80 ORDER BY peak_2m DESC;
    """
    print("\n=== [3. ADS Windowed OLAP Scraper / Device-Farm Anomaly Alerts] ===")
    for sub, peak, devs, j_div, ja4 in conn.execute(ads_query):
        print(f"[ALERT] {sub:<15} | Peak2mReqs={peak:3d} | RotatedDevs={devs:3d} | JA4Types={j_div} | {ja4}")


if __name__ == "__main__":
    run_pipeline()
```

### 实测验证输出与结果解读

直接运行 `python3 lakehouse_etl_lab.py`，输出如下：

```text
=== [1. Storage Layout Benchmark: Row JSONL vs Columnar Blocks] ===
Raw Row JSONL       :  813,086 B (3,080 deduplicated events)
Row-Oriented ZLIB   :   56,506 B (compression ratio: 14.39x)
Columnar Block ZLIB :   38,437 B (compression ratio: 21.15x)

=== [2. ODS -> DWD Upsert Deduplication & Schema Drift Summary] ===
ODS Landed: 3,717 -> DWD Unique: 3,080 (deduped 637 retries, 17.1%)
Unified Schema Versions: v4.1.0=1,305 rows | v4.2.0=1,775 rows

=== [3. ADS Windowed OLAP Scraper / Device-Farm Anomaly Alerts] ===
[ALERT] 203.0.113.0/24  | Peak2mReqs=420 | RotatedDevs=255 | JA4Types=1 | t13d190900_9dc949149365_97f8aa674fd9
[ALERT] 198.51.100.0/24 | Peak2mReqs=260 | RotatedDevs=184 | JA4Types=1 | t13d190900_9dc949149365_97f8aa674fd9
```

**工程复盘启示**：
1. **列存物理红利**：仅将同一批数据按列转置并消除每行重复的 JSON Key，压缩比便从行存压缩的 `14.39x` 跃升至 **`21.15x`**（体积再缩减 32%），且分析查询仅需解压 `subnet_24`、`device_id`、`ja4_fp` 三列，I/O 扫描量降低 70% 以上。
2. **风控对抗双视角**：观察 ADS 层告警可见，虽然爬虫端在 2 分钟内轮换伪造了 `255` 个不同的 `device_id` 企图绕过单设备限流，但在 DWD/ADS 滑动窗口下，其 `/24` 代理网段的突发吞吐（`Peak2mReqs=420`）与单一固定的底层 TLS 指纹（`JA4Types=1`，区别于真实用户群多版本客户端混合分布的指纹熵）立刻使其原形毕露。

---

## 5. 架构选型总结

- **离线海量归档与复杂机器学习特征工程**：首选 **Apache Spark + Apache Iceberg (Parquet/ZSTD)**，兼顾开放生态与最低对象存储成本。
- **亚秒级实时反爬风控与流式去重入湖**：首选 **Apache Flink + Apache Paimon**（流批一体湖仓）或 **Flink + ClickHouse / StarRocks**（极致多维交互式 OLAP）。
- **百亿级单键在线画像点查**：保留 **HBase**（或现代分布式 KV 如 RocksDB/TiKV 生态），专职服务毫秒级确定性 `RowKey` 查询。
- **单机逆向样本分析与百 GB 级抓包日志探索**：直接使用 **DuckDB + Parquet**，零服务器运维即可享受向量化列式 SQL 引擎的极致吞吐。
