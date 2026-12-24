# 运行点到平面最小二乘

- 默认测量 `TransformationEstimationPointToPlaneLLS::estimateRigidTransformation(source, target, matrix)` 的整云 `float` 重载。三个索引配对入口见[索引配对重载](#索引配对重载)。
- 两片云按同一下标配对。
- 目标点提供法线。
- 默认实现用单精度计算叉积和法线投影，用双精度累加正规方程并求解。[补丁清单](../patch/README.md)
- 源坐标和目标坐标分别按字段布局选择跨步分段读取或逐字段读取。
- 目标法线按三个注册偏移分别读取。
- 整云在方程含非有限项或受保护求解被拒绝时由普通迭代器重算。索引重载遇到有限方程求解被拒绝时直接按原始点号重算。

## 验证正确性

- 从工作台根目录在同一终端依次执行，后续命令沿用这里的 `topic`。
- `PCL_SOURCE` 提供编译所需的 PCL 模板、测试头和扫描点云。
- 按布局读取坐标的补丁和当前 PCL 直编要求 `PCL_SOURCE` 已提供 `pcl::rvv_load::strided_load3_f32m1`。[公共加载接口](../../../../common/rvv-point-kernel/patch/README.md)
- `PCL_INSTALL` 提供配置头和支撑库。[构建配置](../../../../../doc/config/topic-build.md)
- 扫描用例通过支撑安装读取点云并估计法线。
- 上述测试依赖和下文的用例数以当前 PCL 源码树为准。测试源 `test/registration/test_point_to_plane_lls.cpp` 同时由 PCL 的 `test_registration_api` 和工作台驱动编译。使用尚未登记该文件的旧源码树时，工作台自行验证长度不符的行为，默认通过数各少三项。

```bash
topic=registration/point-to-plane-lls/estimate-rigid-transformation
```

```bash
make check-config TOPIC="$topic"
```

```bash
make verify TOPIC="$topic"
```

- 默认先计算投影，再用双精度累加和求解（`TOPIC_VERSION=v6`）。用下面的命令直接验证接入后的 PCL，同时检查默认点型的性能程序和机器码。

```bash
make verify perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=pcl
```

- 默认的 `verify` 在 QEMU（RISC-V 模拟器）中运行普通模式 24 项和 RVV（RISC-V 向量扩展）模式 28 项。两种模式均复用 PCL 注册模块的四项索引公开行为测试。[原生测试与单项命令](test-command.md#原生索引回归)
- 末行 `[PASS] verify` 表示所选用例全部通过。
- 用 `make list-tests TOPIC="$topic"` 查看测试源文件。[单项测试](test-command.md)
- 用 `TOPIC_VERSION=v0` 单独验证普通 PCL。
- 复跑单精度分块累加时，使用 `TOPIC_VERSION=v1`。[投影偏差复现](test-command.md#切向位移与投影精度)
- 用 `TOPIC_VERSION=v2` 复验有限性和近退化回退。
- 复验先作坐标差再投影、双精度累加时的误差，使用 `TOPIC_VERSION=v3`。[逐版对照](test-command.md#逐版对照)
- 需要比较双精度建行的误差和代价时，查看[精度对照](../../../../../doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/deferred/row-precision.md)。
- 候选实现头生成在 `build/topic/<TOPIC>/<version>/pcl-overlay/`。
- 普通模式的对象依赖指向 PCL 源码中的实现头。按组重读点云的实现（`TOPIC_VERSION=v4`）作为整云对照，预期普通 / 向量为 24 / 26 项。
- 候选模式的对象依赖指向生成的实现头副本。
- 运行日志保存在 `log/topic/<TOPIC>/<run_id>/<version>/`。

## 检查性能程序

- 默认三个点型任务的两种模式均调用同一个整云公开重载。
- 准备点云、预热和核对矩阵均在计时区间外。
- 用 `perf-check` 在 QEMU 检查矩阵结果。
- 用 `perf-asm` 核对最终程序的机器码。

```bash
make list-benches TOPIC="$topic"
```

```bash
make perf-check TOPIC="$topic" BENCH=pointxyz-to-pointnormal
```

```bash
make perf-asm TOPIC="$topic" BENCH=pointxyz-to-pointnormal
```

| `BENCH` | 源点型 | 目标点型 |
| --- | --- | --- |
| `pointxyz-to-pointnormal`（默认） | `PointXYZ` | `PointNormal` |
| `point-normal` | `PointNormal` | `PointNormal` |
| `pointxyz-to-pointxyzinormal` | `PointXYZ` | `PointXYZINormal` |

- `perf-check` 为每种模式输出七档规模的矩阵最大绝对误差。
- 每档矩阵误差的上限为 `1e-5`。
- `perf-asm` 报告公开调用、普通迭代器和候选方程的反汇编。
- 在向量侧检查跨步分段加载、逐字段加载、有限值比较、掩码计数、扩宽融合乘减和双精度归约。
- 查对象的 `.o.command` 确认编译宏。
- 查对象的 `.o.d` 确认头文件来源。

## 在板卡上计时

- 用 `check-board` 核对已配置的板卡和绑定核心。
- 同一设备上依次采集各任务。
- 下例复验默认版本的 `PointNormal` 整云输入。历史 `PointXYZ` 到 `PointNormal` 的整云测量按 `TOPIC_VERSION=v4` 回看。
- 需要比较其他两种点型组合的耗时时，再为当前默认实现分别指定 `BENCH` 补测。

```bash
bench=point-normal
```

```bash
make check-board TOPIC="$topic"
```

```bash
make board-benchmark TOPIC="$topic" BENCH="$bench" \
  CXXFLAGS='-O3 -DNDEBUG -fPIC -fno-strict-aliasing -std=c++17' \
  BOARD_SIZES='63 64 65 257 1024 4096 8192 16384 65536' \
  BOARD_ROUNDS=6 BOARD_ITERATIONS=6 BOARD_WARMUP=2
```

```bash
run_id=$(make --no-print-directory print-run-id TOPIC="$topic" BENCH="$bench")
```

```bash
make print-run-dir TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
```

- 上例沿用此前整云报告的九档、六轮配置。未提供覆盖时默认规模为 63、64、65、257、1,024、4,096、16,384、65,536、131,073 和 262,144 对点。
- 这些档位覆盖公开入口的分流边界、短尾和较大的连续扫描。
- 默认采样为每档 5 轮，每条样本预热 3 次、计时 12 次。上例显式设为 6 轮、预热 2 次、计时 6 次。
- 采集前用 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_WARMUP` 和 `BOARD_ITERATIONS` 覆盖采样计划。
- 采集完成时显示 `[PASS] board`。

## 复算同一批样本

- 用上一步得到的 `run_id` 或指定一个已完成批次的编号。
- `BENCH` 须与该批点型组合一致。
- 离线命令从原始 `sample.jsonl` 复算 `summary.json` 并核对保存的汇总。

```bash
make report-detail TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
```

```bash
make plot TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id" PUBLISH_REPORT=0
```

- `points` 是传入公开入口的点对数。
- `max_abs_matrix_error` 取计时前后两次矩阵检查中的最大绝对误差。新的样本同时记录配对方式、访问顺序、几何、两云大小、点型、记录字节数、有效点对数及重复点号数。[样本格式与配对方法](../../../../../doc/output/perf.md#配对与汇总)
- 默认版本的批次目录为 `log/topic/<TOPIC>/mixed-series/v6/<run_id>/board/`。
- 加入求解检查、扩宽累加和先投影的三种实现（`v2` 至 `v4`）在 `mixed-series/<version>/` 下各自保存板卡批次，避免取到同名旧版的记录。
- 论文版图保存在批次目录的 `plot/paper/`。
- 详版图保存在批次目录的 `plot/detail/`。
- 复核该批表和图后，可用下列命令导出脱敏简报及正文 SVG（可缩放矢量图）。

```bash
make plot TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id" PUBLISH_REPORT=1
```

- 脱敏简报写入本主题的 `perf/report/<BENCH>/summary.txt`。
- 正文图写入 `doc/topic/<TOPIC>/img/<BENCH>/`。
- 回看单精度分块累加的批次时指定 `TOPIC_VERSION=v1`。
- `BENCH` 和 `RUN_ID` 用于定位对应的首轮批次。
- 单精度分块累加实现的 `plot` 将两种图版写到原批次目录。

```bash
legacy_run_id=$(make --no-print-directory print-run-id TOPIC="$topic" TOPIC_VERSION=v1 BENCH="$bench")
```

```bash
make report-detail TOPIC="$topic" TOPIC_VERSION=v1 BENCH="$bench" RUN_ID="$legacy_run_id"
```

```bash
make plot TOPIC="$topic" TOPIC_VERSION=v1 BENCH="$bench" RUN_ID="$legacy_run_id"
```

## 隔离副本复验

- 准备已包含公共 `m1` 加载、LLS 仍为普通实现的独立 PCL 副本。
- 在该副本应用直接按索引重算的完整实现头补丁。[补丁清单](../patch/README.md)
- 用 `TOPIC_VERSION=pcl` 直接编译复验副本中的实现。
- 用版本补丁重跑时，`TOPIC_ADOPTED_PATCH_VERSION` 要匹配副本中已经应用的版本。
- 对象的 `.o.d` 可定位直接构建读到的实现头。

```bash
pcl_copy=/path/to/isolated-pcl
```

```bash
make verify perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=pcl PCL_SOURCE="$pcl_copy"
```

```bash
make verify TOPIC="$topic" TOPIC_VERSION=v4 TOPIC_ADOPTED_PATCH_VERSION=v6 PCL_SOURCE="$pcl_copy"
```

- 第二条命令先在构建副本恢复普通基线，再应用所选候选补丁。
- 查 `prepare-pcl-overlay.log` 核对反向恢复及重新应用的结果。[基线恢复规则](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md#基线补丁的正反向检查)


## 索引配对重载

- `TOPIC_VERSION=v6` 从普通基线复现整云计算与本轮三个索引配对入口。默认实现会在有限方程求解被拒绝时直接按索引重算。选择历史版本时，Make 先在副本撤下已接入的补丁，再应用指定版本。对使用索引迭代器回退的源码树，设置 `TOPIC_ADOPTED_PATCH_VERSION=v5`。
- 对应表用 `index_query` 与 `index_match` 读取原云。源侧索引使用一列点号与目标云连续记录。双侧索引使用两列点号。三个入口均以点对原顺序建行和累加。
- 向量代码使用 32 位点号及偏移、符合加载约束的浮点注册字段和 `float` 输出矩阵。点对数达到 64 后尝试向量路径。具体回退行为见[补丁清单](../patch/README.md)及[单项测试](test-command.md#索引配对重载)。
- 在同一终端先设置 `topic` 和 `release`，再按 PCL Release 的浮点设置检查配置、正确性、性能输出及指令。

```bash
topic=registration/point-to-plane-lls/estimate-rigid-transformation
```

```bash
release='-O3 -DNDEBUG -fPIC -fno-strict-aliasing -std=c++17'
```

```bash
make check-config TOPIC="$topic" TOPIC_VERSION=v6
```

```bash
make verify TOPIC="$topic" TOPIC_VERSION=v6 CXXFLAGS="$release"
```

```bash
make perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=v6 \
  BENCH=corrs-random CXXFLAGS="$release"
```

- 默认实现的普通模式通过 24 项，向量模式通过 28 项。对应表、源索引、双索引各有取对、方程、矩阵及回退验收。普通模式和仅整云向量化时的索引测试检验公开行为。
- `TOPIC_VERSION=pcl` 直接读取已接入的 PCL 实现头，预期通过数和默认实现一致。`TOPIC_VERSION=v5` 保留迭代器重算对照，预期普通 24 项、向量 27 项。使用 `TOPIC_VERSION=v4` 可复现三个索引重载均走迭代器的旧实现。
- 新增的性能任务使用 `PointNormal → PointNormal`。每个配对方式可以独立选择五种负载。

| 配对入口 | 连续点号 | 局部打乱 | 随机点号 | 近退化回退 |
| --- | --- | --- | --- | --- |
| 对应表 | `corrs-contiguous` | `corrs-local` | `corrs-random` | `corrs-near-degenerate` |
| 源侧索引 | `source-indices-contiguous` | `source-indices-local` | `source-indices-random` | `source-indices-near-degenerate` |
| 双侧索引 | `both-indices-contiguous` | `both-indices-local` | `both-indices-random` | `both-indices-near-degenerate` |

- 将近退化任务名追加 `-random`，如 `corrs-near-degenerate-random`、`source-indices-near-degenerate-random` 或 `both-indices-near-degenerate-random`，可测量随机取点时的重算代价。
- 对于 N 个点对，索引源云分配 `N + floor(N/4) + 23` 点。两侧索引的目标云分配 `N + floor(N/2) + 41` 点，源侧索引时目标云恰有 N 点。两列点号分别从 11 和 17 开始，局部顺序在每组 32 个点号内独立打乱，随机顺序打乱整列。目标连续的源侧索引只打乱源侧。
- 同一规模下第 16 对及其倍数复用上一对几何，第 32 对及其倍数复用上一源点号。对应表与双侧索引中的每第 16 对复用上一目标点号。有效比例为 100%，样本报告两侧实际大小、重复数及点型。近退化负载以接近相关的有限方程列触发求解保护。
- `perf-check` 核对七档完整调用的已知平移。`perf-asm` 对支持索引配对的向量实现检查索引分段读取、索引列或对应记录读取、连续行缓冲区及原双精度扩宽乘加与归约。通过 `TOPIC_VERSION=pcl` 直接构建时，按已接入的版本检查。
- 在板卡上使用独立 `RUN_ID`，在计时开始前确认核心空闲。下例比较允许自动向量化的普通实现和直接按索引重算的实现，使用随机对应表及近退化输入。准备云和点号、预热以及矩阵校验在计时外，公开调用内的配对转换、临时分配、取点、建行、正规方程求解和回退均计时。

```bash
make check-board TOPIC="$topic"
```

```bash
make board-benchmark TOPIC="$topic" TOPIC_VERSION=v6 BENCH=corrs-near-degenerate-random \
  CXXFLAGS="$release" BOARD_ROUNDS=6 BOARD_ITERATIONS=8 BOARD_WARMUP=2 \
  BOARD_SIZES='63 64 65 257 1024 4096 8192 16384' \
  RUN_ID=lls-v6-near-random
```

```bash
make report-detail TOPIC="$topic" TOPIC_VERSION=v6 BENCH=corrs-near-degenerate-random \
  RUN_ID=lls-v6-near-random
```

- 将 `BENCH` 改为上表中的其他任务即可分别采集。近退化任务可用 `BOARD_SIZES="65 1024 16384"` 定点测量完整回退。原整云复查使用 `point-normal` 和 `pointxyz-to-pointnormal`。
- 两个向量版本之间的增量收益需要同轮交错采集普通、迭代器重算和直接索引重算三个程序。近退化随机对应表图使用上述普通与直接重算的双程序批次。此前的正常负载图选择 `TOPIC_VERSION=v5`，用 `point-normal`、`corrs-random`、`source-indices-random` 和 `both-indices-random` 分别运行，按[离线步骤](#复算同一批样本)查看图表。对应表任务采用固定匹配表回放，计时范围是估计器公开调用。

## 修改展示配置

- [展示代码](../perf/util/workflow.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../../doc/config/benchmark-plot.md)
