# 运行法线平面内点计数验证

- [Make 流程总览](../../../../../doc/topic/topic-make/tutorial.md)用本主题的连续访问任务串起[构建与验证](../../../../../doc/topic/topic-make/build.md)、[实板采集](../../../../../doc/topic/topic-make/board-benchmark.md)、[报告复算](../../../../../doc/topic/topic-make/report.md)和[绘图](../../../../../doc/topic/topic-make/plot.md)。

## 准备

- 从工作台根目录运行。沿用交叉工具链、QEMU、PCL 支撑安装与依赖配置。本主题用 GNU `patch` 生成 PCL 实现头的构建副本。Make 读取 `PATCH`，默认从 `PATH` 查找 `patch`。[工作台配置](../../../../../README.md#配置与预览)
- `PCL_SOURCE` 指向提供法线平面模板、字段组检查及数学修正的 PCL 源码。主题直接使用该树的 `test/sample_consensus/test_sample_consensus_plane_models.cpp` 和 `test/sac_plane_test.pcd`。PCL 支撑安装提供点云文件读取、控制台和其他链接依赖。测试驱动使用源码头中的样本一致性模型模板。[^topic-make]

测试与计时都保留 `-fno-fast-math`，乘加融合沿用目标编译器默认设置。用 `DRY_RUN=1` 检查两种模式的构建命令，再通过 `perf-asm` 核对实际指令。[乘加融合怎么核对](../../../../../doc/workflow/numerical-differences.md#乘加融合怎么核对)

## 选择计数版本

- `COUNT_VERSION=v0` 只运行 `compiler-auto-vec`。
- 默认补丁构建需要 PCL 源码已有 RVV 法线平面计数。普通侧读取 `PCL_SOURCE`，RVV 侧读副本中的计数头及数学头。历史补丁使用各自的起始源码，见补丁清单。
- `COUNT_VERSION=pcl` 的两个模式直接读取所选 PCL 源码，供复验已接入的实现。需要验证预编译库时，按实际链接与加载来源检查。[编译与加载来源检查](../../../../../doc/env/pcl/compilation.md#编译与加载来源检查)

**日常复验。** 使用工作台配置的 PCL 源码。

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance
make verify TOPIC=sample_consensus/normal-plane/count-within-distance COUNT_VERSION=pcl
```

从固定源码取基线、保存各版补丁和准备接入评审的步骤见补丁流程。[版本补丁清单](../patch/README.md) · [PCL 补丁工作流程](../../../../../doc/workflow/pcl-patch.md)

## 从配置到验证

```bash
make help TOPIC=sample_consensus/normal-plane/count-within-distance
make list-tests TOPIC=sample_consensus/normal-plane/count-within-distance
make check-config TOPIC=sample_consensus/normal-plane/count-within-distance
make build TOPIC=sample_consensus/normal-plane/count-within-distance
make verify TOPIC=sample_consensus/normal-plane/count-within-distance
```

- `list-tests` 列出 PCL 原生测试和工作台用例的编译单元。`check-config` 核对所选版本的源文件、点云数据、补丁、支撑安装和交叉工具。`verify` 检查 QEMU 并执行所选版本的模式。
- `compiler-auto-vec` 关闭 PCL 的显式 RVV 宏，`rvv` 打开该宏。两个模式保留相同的优化级别、RISC-V 目标及浮点编译选项。默认 QEMU 向量寄存器位宽为 256 位。[编译配置](../../../../../doc/config/topic-build.md)
- 完整驱动每种模式运行 31 项，其中 16 项来自 PCL，15 项来自工作台。
- 成功时每个 GoogleTest 摘要显示 31 项通过，Make 最后一行显示 `PASS`。
- 通过数包含临界阈值和非单位法线用例中记录的路径差异。[单项测试](test-command.md) · [成果报告](../../../../../doc/topic/sample_consensus/normal-plane/count-within-distance/report.md)

## 预览与产物

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance DRY_RUN=1
```

- 预览打印准备头文件、编译、链接和 QEMU 的命令。补丁构建在 `build/topic/<TOPIC>/<version>/pcl-overlay/` 下保留 PCL 的模块相对路径。补丁过程见该构建的 `prepare-pcl-overlay.log`。[构建规则和头文件核对](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/Makefile.md)
- 各版本的驱动位于 `build/topic/<TOPIC>/<version>/<mode>/test_normal_plane`。对象旁的 `.o.command` 记录编译命令，`.o.d` 记录头来源。驱动旁的 `.command` 记录链接对象和库。性能程序在版本目录下另分 `perf/<bench>/`。
- QEMU 结果保存在 `log/topic/<TOPIC>/<run_id>/<version>/verify-<mode>-count.log`，单项结果的文件名以 `-selection.log` 结尾。可传入 `RUN_ID` 选择编号，或从 Make 输出查实际路径。失败时先看该日志中的用例断言和 Make 的 `Error N`。

## 验证性能程序

- `BENCH=count-contiguous` 从连续记录中按 `0, 1, …, N-1` 访问，重现报告正文的完整计数曲线。[^fixture]
- `BENCH=count-ordered` 在两倍长度的输入中按递增次序访问奇数索引。`BENCH=count` 用固定种子打乱这组索引，保留末项。三个任务均使用相同的点值、单位法线和平面参数，各自与同输入的普通路径比较。[^fixture]
- `BENCH=nan-tail` 沿用乱序任务的索引顺序，将最后一项的 `normal_x` 置为 NaN，用于单独测量混合输入。[^fixture]
- `perf-check` 在 QEMU 为各规模生成固定的点云、法线、索引和平面参数，核对普通实现及公开入口的结果都等于预期内点数。`perf-asm` 在最终可执行文件中核对 RVV 索引加载、锐角计算和掩码计数。可用 `perf-build` 单独构建。

```bash
make list-benches TOPIC=sample_consensus/normal-plane/count-within-distance
make perf-check TOPIC=sample_consensus/normal-plane/count-within-distance BENCH=count-contiguous
make perf-asm TOPIC=sample_consensus/normal-plane/count-within-distance BENCH=count-contiguous
make perf-check TOPIC=sample_consensus/normal-plane/count-within-distance BENCH=count
make perf-asm TOPIC=sample_consensus/normal-plane/count-within-distance BENCH=count
make perf-check TOPIC=sample_consensus/normal-plane/count-within-distance BENCH=count-ordered
make perf-asm TOPIC=sample_consensus/normal-plane/count-within-distance BENCH=count-ordered
make perf-check TOPIC=sample_consensus/normal-plane/count-within-distance BENCH=nan-tail
make perf-asm TOPIC=sample_consensus/normal-plane/count-within-distance BENCH=nan-tail
```

给定角度后的计数使用下面的独立任务，走相同的构建、验证和采样入口。[预计算角度的对照](#预计算角度的对照)

## 新建板卡采样

- 配好 `BOARD_TARGET`、`BOARD_CPU`、板卡工具和本机 SSH 认证，再用 `check-board` 核对连接。板卡使用当前 PCL 的 common 支撑库和 RISC-V 运行库。[板卡配置](../../../../../doc/config/topic-build.md#板卡采样参数)
- 每轮配对采集普通和所选 RVV 路径。下列命令用 `COUNT_VERSION=pcl` 测量从 PCL 源码实例化的完整计数。比较两种 RVV 加载方式时，另以同输入、同环境和同轮运行两个实现。[累计收益与本轮收益](../../../../../doc/workflow/pcl-patch.md#累计收益与本轮收益)
- 按访问布局依次采样。每个命令用一个运行编号保存构建、反汇编、原始样本、汇总和报告。默认每组 11 档、每档 8 轮，每条样本预热 16 次并计时 128 次。下列命令用 `BOARD_ITERATIONS=32` 复跑报告的计时条件。也可以用 `BOARD_SIZES`、`BOARD_ROUNDS` 和 `BOARD_WARMUP` 覆盖其余条件。[^sampling]

```bash
make check-board TOPIC=sample_consensus/normal-plane/count-within-distance
make board-benchmark TOPIC=sample_consensus/normal-plane/count-within-distance \
  COUNT_VERSION=pcl BENCH=count-contiguous BOARD_ITERATIONS=32
make board-benchmark TOPIC=sample_consensus/normal-plane/count-within-distance \
  COUNT_VERSION=pcl BENCH=count-ordered BOARD_ITERATIONS=32
make board-benchmark TOPIC=sample_consensus/normal-plane/count-within-distance \
  COUNT_VERSION=pcl BENCH=count BOARD_ITERATIONS=32
```

- 末项 NaN 的诊断输入可单独采集。

```bash
make board-benchmark TOPIC=sample_consensus/normal-plane/count-within-distance \
  COUNT_VERSION=pcl BENCH=nan-tail BOARD_ITERATIONS=32
```

- 单独检查隔项递增的大档波动时，保持同样的迭代数。下面使用独立日志目录，避免改变主批的最近运行指针。

```bash
make board-benchmark TOPIC=sample_consensus/normal-plane/count-within-distance \
  COUNT_VERSION=pcl BENCH=count-ordered BOARD_ITERATIONS=32 BOARD_SIZES='17 65536' \
  LOG_ROOT=log/recheck
```

- 要先看规模和部署命令，可在 `board-benchmark` 后加 `DRY_RUN=1`。成功采样后，每条原始记录包含 `inliers` 和 `count_sum`，分别是单次计数与定时调用的累加值。各组数据均按每次调用得到的内点计数核对，性能结果见[报告](../../../../../doc/topic/sample_consensus/normal-plane/count-within-distance/report.md#板卡配对计时)。

## 预计算角度的对照

- `count-precomputed-angle` 使用与 `count` 相同的乱序输入，`count-precomputed-angle-ordered` 使用与 `count-ordered` 相同的递增输入。两侧在计时前为选中的点准备同一组锐角，计时内按索引读取角度、坐标和曲率，计算点距与加权距离，再比较阈值和累加返回值。[^precomputed]
- `perf-check` 先用 17 项核对给定角度和尾项曲率对计数的影响，两个模式都应输出 `given angle and curvature check: 0, 1, 2 inliers`。随后核对常用规模的计数。`perf-asm` 检查计时函数，RVV 模式应包含索引读取、加权运算与掩码计数指令。[^precomputed]

```bash
topic=sample_consensus/normal-plane/count-within-distance
for bench in count-precomputed-angle count-precomputed-angle-ordered; do
  make perf-check TOPIC="$topic" COUNT_VERSION=pcl BENCH="$bench"
  make perf-asm TOPIC="$topic" COUNT_VERSION=pcl BENCH="$bench"
  make board-benchmark TOPIC="$topic" COUNT_VERSION=pcl BENCH="$bench" BOARD_ITERATIONS=32
done
```

每个任务单独生成批次。报告中的 11 档、8 轮、16 次预热和 32 次计时由默认规模、轮数和上面的次数覆盖得到。[^sampling] [对照结果](../../../../../doc/topic/sample_consensus/normal-plane/count-within-distance/report.md#给定角度后的计数)

## 回看样本和重绘

- 省略 `RUN_ID` 时，`BENCH` 和 `COUNT_VERSION` 共同选择对应任务和版本的最近一次采样尝试。`report-detail` 核对样本并输出逐轮统计，`plot` 同时导出单次调用耗时和配对加速比。通过下方的 `bench` 选择已采样的任务，任务名可用 `make list-benches` 查阅。
- 下例用 `PUBLISH_REPORT=0` 只重绘批次内的图，会替换该批次的同名图。要保留原图，可[在副本中重绘](../../../../../doc/topic/topic-make/plot.md#在副本中重绘)。

```bash
topic=sample_consensus/normal-plane/count-within-distance
bench=count-contiguous
version=pcl
run_id=$(make -s print-run-id TOPIC="$topic" BENCH="$bench" COUNT_VERSION="$version")
make report TOPIC="$topic" BENCH="$bench" COUNT_VERSION="$version" RUN_ID="$run_id"
make report-detail TOPIC="$topic" BENCH="$bench" COUNT_VERSION="$version" RUN_ID="$run_id"
make plot TOPIC="$topic" BENCH="$bench" COUNT_VERSION="$version" RUN_ID="$run_id" PUBLISH_REPORT=0
```

- `PUBLISH_REPORT` 默认是 `1`。使用 `COUNT_VERSION=pcl` 或当前默认补丁版本时，省略 `PUBLISH_REPORT=0` 会同时更新报告附件。可先用 [`DRY_RUN=1` 预览位置](../../../../../doc/topic/topic-make/plot.md#重绘会改动哪些文件)。主题的 `perf/report/<BENCH>/` 保存脱敏简报，正文旁的 `doc/topic/<TOPIC>/img/<BENCH>/` 保存论文版 SVG。历史补丁的重绘输出保存在该运行目录。[发布板卡证据](../../../../../doc/output/perf.md#发布板卡证据)

- 默认产物位于 `log/topic/<TOPIC>/<run_id>/board/`。从 `sample.jsonl` 查询逐轮输入和耗时，从 `context.json` 查询版本、源码校验值、设备和编译条件，从 `summary.json` 查询配对统计。在 `plot/paper/` 和 `plot/detail/` 查看两个版式。
- 默认档位在左子图按离散位置显示向量段边界，右子图按实际规模显示趋势，两个子图都显示 16、32 项作为对照。完整逐轮结果可用 `report-detail` 查阅。[^plot]

## 参考资料

[^topic-make]: [主题 Makefile 的输入、编译和运行参数](../Makefile)

[^fixture]: [性能输入和样本输出说明](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/include/bench_normal_plane.hpp.md)

[^precomputed]: [预计算角度的性能程序说明](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_precomputed_angle.cpp.md)

[^sampling]: [板卡采样默认值](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/config/sampling.mk.md)

[^plot]: [总图的显示档位和样式](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/config/plot.toml.md)
