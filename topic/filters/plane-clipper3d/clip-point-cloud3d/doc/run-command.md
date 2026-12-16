# 运行平面整云裁剪

本主题比较 `PlaneClipper3D::clipPointCloud3D()` 的普通 C++ 循环与显式 RISC-V 向量扩展（RVV）实现。[单项测试](test-command.md) · [源码教程](../../../../../doc/topic/filters/plane-clipper3d/clip-point-cloud3d/tutorial.md) · [成果报告](../../../../../doc/topic/filters/plane-clipper3d/clip-point-cloud3d/report.md)

## 选择实现和检查配置

- 从工作台根目录运行，并在后续命令中沿用以下设置的 `topic`。
- 用 `make help` 查看默认版本和可用目标。
- 用 `make check-config` 核对 PCL、Eigen、Boost、GoogleTest 与交叉编译工具。[构建配置](../../../../../doc/config/topic-build.md)

```bash
topic=filters/plane-clipper3d/clip-point-cloud3d
make help TOPIC="$topic"
make check-config TOPIC="$topic"
make verify TOPIC="$topic"
```

- 默认比较 PCL Release 普通实现和按坐标位置选择读法的 RVV 实现（`TOPIC_VERSION=v3`）。[补丁清单](../patch/README.md)
- `TOPIC_VERSION=v0` 只构建允许编译器自动向量化的普通模式。
- 先尝试向量入口再判断子集时，指定 `TOPIC_VERSION=v1`，两种模式各运行 9 项。未对齐点型无法实例化，显式子集和派生类用例检查原有差异。[单项说明](test-command.md#子集点布局和虚函数)
- 要复跑同一乘加次序下逐字段读取的对照，请用 `TOPIC_VERSION=v2`。[补丁清单](../patch/README.md)
- 两侧默认使用相同的 `-O3`、`-DNDEBUG`、`-fopenmp` 和 `rv64gcv_zvl256b`。
- 普通基线沿用目标 Release 的编译器默认浮点融合设置。
- 成对性能程序的 RVV 路径需要有符号 32 位下标和运行时类型信息。
- 增加回退检查后的逐字段读取和按布局读取两种实现的 `verify` 在 QEMU（指令集模拟器）中运行，两种模式各应通过 10 项。[各用例预期](test-command.md)
- 只构建普通基线时，`verify` 运行 10 项。
- `TEST_FILTER` 没有选中任何用例时，`verify` 返回非零。
- 逐模式验证日志位于 `log/topic/<TOPIC>/<run_id>/<版本>/verify-<模式>-clip.log`。

## 核对性能程序

- 用以下命令列出可选的测量任务。

```bash
make list-benches TOPIC="$topic"
```

- `BENCH=balanced` 在默认各档保留 50% 的点。

```bash
make perf-check perf-asm TOPIC="$topic" BENCH=balanced
```

- `BENCH=high-retention` 用同一片点云和更低的判定阈值，在默认各档保留 87.5% 的点。

```bash
make perf-check perf-asm TOPIC="$topic" BENCH=high-retention
```

- `perf-check` 核对 1、63、64、65、513、65,536 和 1,048,576 点的完整下标序列。
- 1,048,576 点档分别报告 `retained=524288` 和 `retained=917504`。
- `perf-asm` 核对公开入口及 `PointXYZ` 热点中的两次融合乘加、掩码压紧和写回。两种逐字段实现应有三次跨步加载，按布局读取时应有一次三字段跨步分段加载。
- 两种检查的日志位于 `log/topic/<TOPIC>/<run_id>/<版本>/perf/<BENCH>/`。
- 为构建、验证或板卡采样目标加上 `DRY_RUN=1` 可预览实际命令。

## 采集板卡样本

- 从本机配置读取板卡地址和核心编号。[本机配置字段](../../../../../doc/config/topic-build.md)
- 用 `check-board` 检查板卡连接和绑核条件。
- 等同一板卡上的其他采样完成后，再依次执行两个测量任务。

```bash
make check-board TOPIC="$topic"
make board-benchmark TOPIC="$topic" BENCH=balanced
make board-benchmark TOPIC="$topic" BENCH=high-retention
```

- 默认每个任务在 64 至 1,048,576 点的 9 档各采 8 个配对轮次。[采样配置](../perf/config/sampling.mk)
- 每条样本预热 8 次并计时 32 次。
- 计时覆盖清空输出长度、公开裁剪调用和累计保留数量。
- 性能程序在计时前预留输出容量。
- 性能程序在计时区间外核对完整下标。
- 板卡批次保存到 `log/topic/<TOPIC>/release-series/<版本>/<run_id>/board/`，默认版本为 `v3`。独立目录避免按新编号读到旧版本的同名批次。
- 每批保存 `context.json`、`sample.jsonl`、`summary.json`、`report.txt`、`board.log` 和 `build/`。[样本与汇总格式](../../../../../doc/output/perf.md)

单独复测 128 点档的波动时，用独立日志目录保存补测结果，保留主批的最近运行指针。

```bash
make board-benchmark TOPIC="$topic" BENCH=balanced BOARD_SIZES=128 BOARD_ROUNDS=16 LOG_ROOT=log/recheck
```

## 回看报告与重绘

- 用 `print-run-id` 获取选定版本和任务的最近一次运行编号。
- 把 `bench` 设为 `high-retention` 可回看高保留率任务。
- 已知运行编号时，可直接赋给 `run_id` 以回看同版本同任务的对应批次。

```bash
bench=balanced
run_id=$(make --no-print-directory print-run-id TOPIC="$topic" BENCH="$bench")
make print-run-dir TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
make report-detail TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
make plot TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id" PUBLISH_REPORT=1
```

- `print-run-dir` 显示对应批次的实际目录。
- `report-detail` 和 `plot` 从原始样本复算并核对保存的汇总。
- 图表写入同批的 `board/plot/`。[安装绘图库](../../../../../doc/config/benchmark-plot.md#安装绘图库)
- 默认版本设置 `PUBLISH_REPORT=1` 时同时导出正文 SVG 和脱敏简报。[发布板卡证据](../../../../../doc/output/perf.md#发布板卡证据)
- 设置 `PUBLISH_REPORT=0` 时只向本批目录重绘。

## 复验目标构建

1. 从实际实例化该模板的 Release 编译命令核对优化等级、目标指令集与浮点融合设置。
2. 检查普通判据的最终机器指令，确认先执行 `b*y`，再依次融合加入 `a*x` 和 `c*z`。
3. 按同一 Release 配置编译普通实现与候选实现，并用同组消去输入复验 63、64、65 点的整云调用。
4. 核对普通与 RVV 的完整下标序列，包括显式子集中的顺序及重复项。

- 工作台边界用例按目标 Release 判定设置预期，可用 `TEST_FILTER=PlaneClipper3DCloud.ClassifiesCancellationAtDispatchBoundary` 单独运行。[边界用例](test-command.md#平面与切换边界)
- 实测的 Release 浮点归属和派生类行为见[成果报告](../../../../../doc/topic/filters/plane-clipper3d/clip-point-cloud3d/report.md#平面边界与派生类判据)。
- 运行以下命令可在工作台的浮点设置下核对禁用运行时类型信息的回退。
- 该回退用例在普通和 RVV 两种模式各应通过 1 项。

```bash
make verify TOPIC="$topic" CPPFLAGS=-fno-rtti \
  TEST_FILTER=PlaneClipper3DCloud.UsesDerivedPredicateOnOrdinaryPath
```

## 从已接入的源码复跑

- 将 `PCL_SOURCE` 和 `PCL_INSTALL` 配置为已接入的 PCL 源码和配套安装。使用 `TOPIC_VERSION=pcl` 直接编译裁剪头和原生测试源。
- 两种模式各运行 10 项工作台用例和 1 项[原生平面裁剪测试](test-command.md#原生整云和子集追加)。传入 `TEST_FILTER='*'` 还会运行盒裁剪和 CropBox，用例数达到 13 项。
- `perf-asm` 应在 RVV 侧找到 `vlsseg3e32.v` 和紧凑写回指令。

```bash
topic=filters/plane-clipper3d/clip-point-cloud3d
make verify TOPIC="$topic" TOPIC_VERSION=pcl
for bench in balanced high-retention; do
  make perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=pcl BENCH="$bench"
done
```

默认识别已按坐标间距选择读法的源码（`TOPIC_ADOPTED_PATCH_VERSION=v3`）。复跑补丁时，在构建副本中还原基线后再应用所选版本。[基线补丁的正反向检查](../../../../../doc/workflow/pcl-patch.md#基线补丁的正反向检查)

```bash
make verify TOPIC="$topic" TOPIC_VERSION=v3 TOPIC_ADOPTED_PATCH_VERSION=v3
```
