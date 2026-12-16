# 运行整云点到平面最小二乘

- 本主题运行 `TransformationEstimationPointToPlaneLLS::estimateRigidTransformation(source, target, matrix)` 的整云 `float` 重载。
- 两片云按同一下标配对。
- 目标点提供法线。
- 默认实现用单精度计算叉积和法线投影，用双精度累加正规方程并求解。[补丁清单](../patch/README.md)
- 源坐标和目标坐标分别按字段布局选择跨步分段读取或逐字段读取。
- 目标法线按三个注册偏移分别读取。
- 方程出现非有限项或过于接近退化时，公开入口回到普通迭代器重算。

## 验证正确性

- 从工作台根目录执行下列命令。
- `PCL_SOURCE` 提供编译所需的 PCL 模板、测试头和扫描点云。
- 按布局读取坐标的补丁和当前 PCL 直编要求 `PCL_SOURCE` 已提供 `pcl::rvv_load::strided_load3_f32m1`。[公共加载接口](../../../../common/rvv-point-kernel/patch/README.md)
- `PCL_INSTALL` 提供配置头和支撑库。[构建配置](../../../../../doc/config/topic-build.md)
- 扫描用例通过支撑安装读取点云并估计法线。

```bash
topic=registration/point-to-plane-lls/estimate-rigid-transformation
make check-config TOPIC="$topic"
make verify TOPIC="$topic"
```

- 默认先计算投影，再用双精度累加和求解（`TOPIC_VERSION=v4`）。用下面的命令直接验证接入后的 PCL，同时检查默认点型的性能程序和机器码。

```bash
make verify perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=pcl
```

- 默认的 `verify` 在 QEMU（RISC-V 模拟器）中运行普通模式 17 项和 RVV（RISC-V 向量扩展）模式 19 项。
- 末行 `[PASS] verify` 表示所选用例全部通过。
- 用 `make list-tests TOPIC="$topic"` 查看测试源文件。[单项测试](test-command.md)
- 用 `TOPIC_VERSION=v0` 单独验证普通 PCL。
- 复跑单精度分块累加时，使用 `TOPIC_VERSION=v1`。[投影偏差复现](test-command.md#切向位移与投影精度)
- 用 `TOPIC_VERSION=v2` 复验有限性和近退化回退。
- 复验先作坐标差再投影、双精度累加时的误差，使用 `TOPIC_VERSION=v3`。[逐版对照](test-command.md#逐版对照)
- 需要比较双精度建行的误差和代价时，查看[精度对照](../../../../../doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/deferred/row-precision.md)。
- 候选实现头生成在 `build/topic/<TOPIC>/<version>/pcl-overlay/`。
- 普通模式的对象依赖指向 PCL 源码中的实现头。
- 候选模式的对象依赖指向生成的实现头副本。
- 运行日志保存在 `log/topic/<TOPIC>/<run_id>/<version>/`。

## 检查性能程序

- 两种模式均调用同一个整云公开重载。
- 准备点云、预热和核对矩阵均在计时区间外。
- 用 `perf-check` 在 QEMU 检查矩阵结果。
- 用 `perf-asm` 核对最终程序的机器码。

```bash
make list-benches TOPIC="$topic"
make perf-check TOPIC="$topic" BENCH=pointxyz-to-pointnormal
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
- 下例测量成果报告中的 `PointXYZ` 到 `PointNormal`。
- 需要比较其他两种点型组合的耗时时，再为当前默认实现分别指定 `BENCH` 补测。

```bash
bench=pointxyz-to-pointnormal
make check-board TOPIC="$topic"
make board-benchmark TOPIC="$topic" BENCH="$bench"
run_id=$(make --no-print-directory print-run-id TOPIC="$topic" BENCH="$bench")
make print-run-dir TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
```

- 默认规模为 63、64、65、257、1,024、4,096、16,384、65,536、131,073 和 262,144 对点。
- 这些档位覆盖公开入口的分流边界、短尾和较大的连续扫描。
- 每档进行 5 轮配对测量。
- 每条样本预热 3 次。
- 每条样本计时 12 次调用。
- 采集前用 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_WARMUP` 和 `BOARD_ITERATIONS` 覆盖采样计划。
- 采集完成时显示 `[PASS] board`。

## 复算同一批样本

- 用上一步得到的 `run_id` 或指定一个已完成批次的编号。
- `BENCH` 须与该批点型组合一致。
- 离线命令从原始 `sample.jsonl` 复算 `summary.json` 并核对保存的汇总。

```bash
make report-detail TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
make plot TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id" PUBLISH_REPORT=0
```

- `points` 是传入公开入口的点对数。
- `max_abs_matrix_error` 取计时前后两次矩阵检查中的最大绝对误差。[样本格式与配对方法](../../../../../doc/output/perf.md#配对与汇总)
- 默认版本的批次目录为 `log/topic/<TOPIC>/mixed-series/v4/<run_id>/board/`。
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
make report-detail TOPIC="$topic" TOPIC_VERSION=v1 BENCH="$bench" RUN_ID="$legacy_run_id"
make plot TOPIC="$topic" TOPIC_VERSION=v1 BENCH="$bench" RUN_ID="$legacy_run_id"
```

## 隔离副本复验

- 准备已包含公共 `m1` 加载、整云 LLS 仍为普通实现的独立 PCL 副本。
- 在该副本应用所选的实现头补丁。[补丁清单](../patch/README.md)
- 用 `TOPIC_VERSION=pcl` 直接编译复验副本中的实现。
- 用版本补丁重跑时，`TOPIC_ADOPTED_PATCH_VERSION` 要匹配副本中已经应用的版本。
- 对象的 `.o.d` 可定位直接构建读到的实现头。

```bash
pcl_copy=/path/to/isolated-pcl
make verify perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=pcl PCL_SOURCE="$pcl_copy"
make verify TOPIC="$topic" TOPIC_VERSION=v4 TOPIC_ADOPTED_PATCH_VERSION=v4 PCL_SOURCE="$pcl_copy"
```

- 第二条命令先在构建副本恢复普通基线，再应用所选候选补丁。
- 查 `prepare-pcl-overlay.log` 核对反向恢复及重新应用的结果。[基线恢复规则](../../../../../doc/workflow/pcl-patch.md#基线补丁的正反向检查)
