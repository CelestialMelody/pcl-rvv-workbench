# 运行法线平面选点验证

在工作台根目录运行。构建需要 RISC-V 交叉工具链、QEMU、GNU `patch`、PCL 支撑安装及 Eigen、Boost、GoogleTest。本机覆盖由 `config/local.mk` 提供。[工作台配置](../../../../../README.md#配置与预览)

测试与计时都保留 `-fno-fast-math`，乘加融合沿用目标编译器默认设置。用 `DRY_RUN=1` 检查两种模式的构建命令，再通过 `perf-asm` 核对实际指令。[乘加融合怎么核对](../../../../../.agents/skills/vecorge-validation/references/numerical-differences.md#找到第一处差异)

## 选择源码

普通模式直接从所选 PCL 源码实例化选点。默认的 RVV 模式先生成补丁头副本，再沿用同一源码中的公共点字段及数学函数。复验已接入的 PCL 时，用 `SELECT_VERSION=pcl` 让两种模式都直接从源码实例化。两侧采用相同的优化等级、目标指令集和浮点编译选项。[补丁构建](../patch/README.md)

补丁依次为 V1 从 d 开始累加并双列压缩、V2 异常点复算、V3 当前直接计算。构建从同一份计数内核已拆分的源码生成副本。默认 V3。三个版本都可执行以下验证。详见[版本与基线](../patch/README.md#历史补丁的起始源码)。

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance SELECT_VERSION=v1
```

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance SELECT_VERSION=v2
```

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance SELECT_VERSION=v3
```

三版补丁的新采样独立存放在 `log/topic/<TOPIC>/versions/<version>/`。直接复验 `pcl` 的路径不变。历史编号下保留原始记录，旧批次用当时的工作台版本回看，避免把旧 V3 识别为当前默认实现。

如需复验另一份已接入的源码，将 `PCL_SOURCE` 指向它所在的目录。复验报告中的两个输入时，验证、采样和重绘都使用同一个源码选择。

```bash
make verify TOPIC=sample_consensus/normal-plane/select-within-distance SELECT_VERSION=pcl
```

## 从配置到验证

```bash
topic=sample_consensus/normal-plane/select-within-distance
make help TOPIC="$topic"
make list-tests TOPIC="$topic"
make check-config TOPIC="$topic"
make verify TOPIC="$topic"
```

- 默认每种模式运行 16 项，包括原生法线平面 RANSAC、重复索引测试和 14 项选点专项用例。
- 传入 `TEST_FILTER='*'` 可运行每种模式的全部 32 项（当前配套 PCL 测试源）。
- QEMU 向量寄存器位宽为 256 位。终端给出构建和用例日志目录，对象旁的 `.o.command` 和 `.o.d` 分别记录编译命令和依赖头。补丁构建的 RVV 侧读取 `pcl-overlay/` 中的头文件副本，直接复验的两侧均读取 PCL 源码。[单项测试](test-command.md) · [构建镜像](../../../../../doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/Makefile.md)

## 核对性能程序

`BENCH=select` 交替放入近点和远点，`BENCH=select-dense` 测试全部内点需要写回的情况。两种输入都采用递增索引和已经单位化的点法线。`perf-check` 比较完整内点序列及残差，RVV 模式的混合残差最大绝对容差为 `1e-4`。`perf-asm` 检查最终程序中的索引加载、掩码压缩、残差宽化和存储。[性能程序](../perf/src/bench_select.cpp)

```bash
topic=sample_consensus/normal-plane/select-within-distance
make perf-check perf-asm TOPIC="$topic" BENCH=select
make perf-check perf-asm TOPIC="$topic" BENCH=select-dense
```

## 新建板卡采样

按本机配置准备板卡 SSH 连接与 CPU 核号。`check-board` 核对物理板型及可用核心。默认各测 11 档，每档 8 个配对轮，每条样本预热 16 次、计时 128 次。可用 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_WARMUP` 和 `BOARD_ITERATIONS` 调整采样。[板卡配置](../../../../../doc/config/topic-build.md#板卡采样参数) · [任务默认值](../perf/config/sampling.mk)

```bash
topic=sample_consensus/normal-plane/select-within-distance
make check-board TOPIC="$topic"
make board-benchmark TOPIC="$topic" SELECT_VERSION=pcl BENCH=select
make board-benchmark TOPIC="$topic" SELECT_VERSION=pcl BENCH=select-dense
```

计时从公开选点入口到双份输出写回，并累加内点数。输入构造、首次建立缓冲区以及前后两次正确性核对都在计时区间外。[成果报告](../../../../../doc/topic/sample_consensus/normal-plane/select-within-distance/report.md)

## 回看与重绘

从 `BENCH=select` 的最近批次读出编号，换成 `select-dense` 可查看全内点输入。运行目录内的 `sample.jsonl`、`context.json` 和 `summary.json` 保存原始样本、采样条件及汇总。报告和重绘都会重新计算原始样本。公布的脱敏简报位于主题的 `perf/report/<BENCH>/`，论文版 SVG 位于正文旁的 `doc/topic/<TOPIC>/img/<BENCH>/`。设为 `PUBLISH_REPORT=0` 时只在运行目录重绘。[样本与发布格式](../../../../../doc/output/perf.md)

```bash
topic=sample_consensus/normal-plane/select-within-distance
bench=select
version=pcl
run_id=$(make -s print-run-id TOPIC="$topic" SELECT_VERSION="$version" BENCH="$bench")
make print-run-dir TOPIC="$topic" SELECT_VERSION="$version" BENCH="$bench" RUN_ID="$run_id"
make report TOPIC="$topic" SELECT_VERSION="$version" BENCH="$bench" RUN_ID="$run_id"
make report-detail TOPIC="$topic" SELECT_VERSION="$version" BENCH="$bench" RUN_ID="$run_id"
make plot TOPIC="$topic" SELECT_VERSION="$version" BENCH="$bench" RUN_ID="$run_id" PUBLISH_REPORT=0
```

## 修改展示配置

- [展示代码](../perf/util/workflow.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../../doc/config/benchmark-plot.md)
