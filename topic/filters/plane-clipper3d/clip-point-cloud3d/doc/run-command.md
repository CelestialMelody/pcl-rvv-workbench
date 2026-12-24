# 运行平面点云裁剪

本主题比较 `PlaneClipper3D::clipPointCloud3D()` 的普通 C++ 实现与显式 RISC-V 向量扩展（RVV）实现。默认版本与已接入 PCL 的整云、显式索引子集实现一致。[单项测试](test-command.md) · [源码教程](../../../../../doc/topic/filters/plane-clipper3d/clip-point-cloud3d/tutorial.md) · [成果报告](../../../../../doc/topic/filters/plane-clipper3d/clip-point-cloud3d/report.md)

## 选择实现和检查配置

- 从工作台根目录运行。用 `make help` 查看版本及目标，用 `make check-config` 核对源码、安装、依赖与交叉编译工具。[构建配置](../../../../../doc/config/topic-build.md)
- 按下表选择要复跑的具体裁剪行为，默认使用已接入的整云和显式索引分流实现。从补丁重放时，两种模式均读取选定的类声明和实现头。[补丁清单](../patch/README.md)

| 实现行为 | `TOPIC_VERSION` | 默认测试数（普通 / RVV） |
| --- | --- | ---: |
| 恢复原始普通循环，允许编译器自动向量化 | `v0` | 11 / — |
| 原研究实现，逐字段整云加载并提前尝试向量分流 | `v1` | 10 / 10 |
| 逐字段整云加载，校正回退检查与乘加次序 | `v2` | 11 / 11 |
| 整云按字段布局读取，显式子集走普通循环 | `v3` | 11 / 11 |
| 整云与显式索引向量分流、独立 Standard 回退 | `v4`（默认） | 15 / 15 |
| 直接编译已接入的 PCL 源码 | `pcl` | 15 / 15 |

```bash
topic=filters/plane-clipper3d/clip-point-cloud3d
make help TOPIC="$topic"
make check-config TOPIC="$topic"
make verify TOPIC="$topic"
```

- 当前整云与显式索引分流的默认验证包含 12 项工作台用例和 3 项原生平面裁剪用例，两侧各 15 项。`TEST_FILTER='*'` 时各通过 17 项。[单项预期](test-command.md)
- 两侧默认使用相同的 `-O3`、`-DNDEBUG`、`-fopenmp` 和 `rv64gcv_zvl256b`，普通侧沿用编译器默认浮点融合设置。
- 比较 V3 和 V4 时都从已接入 V4 的当前 PCL 出发。`TOPIC_VERSION` 选择要运行的版本，`TOPIC_ADOPTED_PATCH_VERSION` 保持默认值 `v4`，用来识别源树已有的实现。[从已接入的源码复跑](#从已接入的源码复跑)
- `TEST_FILTER` 没有选中任何用例时，`verify` 返回非零。
- 逐模式验证日志位于 `log/topic/<TOPIC>/<run_id>/<版本>/verify-<模式>-clip.log`。

## 核对性能程序

- 用 `make list-benches` 查看两个整云任务与 12 个显式索引子集任务。
- `BENCH=balanced` 在默认各档保留 50% 的整云点，`BENCH=high-retention` 保留 87.5%。
- 整云 `perf-check` 核对 1、63、64、65、513、65,536 和 1,048,576 点的完整下标序列。百万点档分别追加 524,288 和 917,504 项。
- `perf-asm` 核对公开入口、Standard 普通成员和最终 ELF 中的向量热点。逐字段读取的整云实现使用三次跨步加载，按布局读取的 PointXYZ 整云使用三字段跨步分段加载。显式索引分流实现还检查子集索引读取、索引分段加载、两次融合乘加和压紧写回。

```bash
make list-benches TOPIC="$topic"
for bench in balanced high-retention; do
  make perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=v4 BENCH="$bench"
done
```

- 复跑同一乘加次序下的逐字段整云读法时指定 `TOPIC_VERSION=v2`，复跑按坐标布局分段读法时指定 `TOPIC_VERSION=v3`。
- 性能检查的日志位于 `log/topic/<TOPIC>/<run_id>/<版本>/perf/<BENCH>/`。
- 为构建、验证或板卡采样目标加上 `DRY_RUN=1` 可预览实际命令。

## 显式索引子集

### 正确性与热点

- `clipPointCloud3DStandard` 集中普通整云、显式索引和输入输出别名的处理，公开入口选择整云或显式子集的 RVV 助手。
- 子集达到 64 个访问项时才尝试索引加载，并检查点型、索引位宽、动态类型、字节偏移和输出容量。
- 普通与 RVV 两种性能构建均读取同一版本的头。普通侧关闭 `__RVV10__` 后调用 `clipPointCloud3DStandard`。

```bash
make verify TOPIC="$topic" TOPIC_VERSION=v4 TEST_FILTER='*'
make verify TOPIC="$topic" TOPIC_VERSION=v4 CPPFLAGS=-fno-rtti \
  TEST_FILTER='PlaneClipper3DCloud.UsesDerivedPredicateOnOrdinaryPath:PlaneClipper3DCloud.ClipsExplicitSubsetBatches:PlaneClipper3DCloud.AppendsAliasedSubset'
```

- 全选每种模式 17 项，无 RTTI 专项每种模式 3 项。[子集与别名测试](test-command.md#显式索引跨批)

### 子集访问负载

所有子集任务共用 1,048,576 点的 `PointXYZ` 原云，`points` 记录实际访问项数。四种访问顺序使用确定性的点号生成规则。

| `BENCH` 中的访问方式 | 输入索引 |
| --- | --- |
| `contiguous` | 从点号 131,072 开始的连续区间 |
| `strided` | 从点号 1 开始，步长为 4 |
| `random` | 20 位域上的确定性置换，访问点号互不重复 |
| `repeated` | 后半段重复前半段的置换访问 |

- 后缀 `low`、`balanced` 和 `high` 对应名义保留率 12.5%、50% 和 87.5%。实际保留数由索引和阈值共同确定。
- 每次调用恢复输出前缀 `{7, 1, 64}`，并在计时前预留 `访问数 + 3` 个下标的容量。
- 计时包括恢复前缀、公开裁剪调用与累计追加数量。点云、索引生成及完整下标验证在计时区间外。
- 子集 `perf-check` 在 QEMU 核对 1、63、64、65、513、65,536 和 262,144 项访问的完整输出。

```bash
bench=subset-random-balanced
for version in pcl v4; do
  make perf-check perf-asm TOPIC="$topic" TOPIC_VERSION="$version" BENCH="$bench"
done
```

## 采集板卡样本

- 从本机配置读取板卡目标和核心编号，用 `make check-board` 核对可用 RVV 核心。[本机配置字段](../../../../../doc/config/topic-build.md)
- 等同一板卡的其他采样结束后再运行。共享板卡的本机阶段可用同一采样锁执行下列命令。
- 整云默认从 64 至 1,048,576 点采 9 档，子集默认从 63、64、65 项到 262,144 项采 9 档，每档 8 轮配对。每条样本预热 8 次并计时 32 次。[采样配置](../perf/config/sampling.mk)

```bash
make check-board TOPIC="$topic" TOPIC_VERSION=v4
make board-benchmark TOPIC="$topic" TOPIC_VERSION=v4 BENCH=balanced
make board-benchmark TOPIC="$topic" TOPIC_VERSION=v4 BENCH=high-retention
make board-benchmark TOPIC="$topic" TOPIC_VERSION=v4 BENCH=subset-random-balanced
```

- 整云计时包括清空输出长度、公开函数调用和累计追加量。子集在同一计时边界恢复已有前缀。
- 子集样本额外记录 `cloud_points`（原云点数）、`visited`（实际访问项数）、`retained`（实际追加数量）、`prefix_size`（前缀长度）及 `capacity`（输出容量）。普通与 RVV 两侧逐条核对完整输出和容量。
- 对整云与显式索引分流实现进行补丁重放或直接源码测量时，配对加速比取同轮普通 Standard 耗时除以 RVV 耗时。样本的 `total_ns / iterations` 给出每次完整调用耗时。
- 板卡批次保存到 `log/topic/<TOPIC>/release-series/<版本>/<run_id>/board/`，默认版本为 `v4`。可设置 `BUILD_ROOT`、`LOG_ROOT` 和 `RUN_ID` 单独保留每轮验证。
- 每批保存 `context.json`、`sample.jsonl`、`summary.json`、`report.txt`、`board.log` 和 `build/`。[样本与汇总格式](../../../../../doc/output/perf.md)

单独复测近邻档时使用独立日志根保存该批结果。

```bash
make board-benchmark TOPIC="$topic" TOPIC_VERSION=v4 BENCH=subset-random-balanced \
  BOARD_SIZES='63 64 65' BOARD_ROUNDS=12 BOARD_ITERATIONS=128 LOG_ROOT=log/recheck
```

## 回看报告与重绘

- 用 `print-run-id` 获取选定版本和任务的最近一次运行编号，或指定已有 `RUN_ID`。
- `report-detail` 和 `plot` 从该批原始样本复算并核对保存的汇总。`print-run-dir` 显示运行目录。
- `PUBLISH_REPORT=1` 可在当前默认版本导出正式正文 SVG 和脱敏简报。设置为 0 时只向本批目录重绘。
- 整云按布局读取、显式子集走普通循环阶段的历史图表和简报分别保存在 `img/v3/` 和 `perf/report/v3/`。当前分流实现的正式图表使用对应任务目录。[报告](../../../../../doc/topic/filters/plane-clipper3d/clip-point-cloud3d/report.md)

```bash
bench=balanced
run_id=$(make --no-print-directory print-run-id TOPIC="$topic" TOPIC_VERSION=v4 BENCH="$bench")
make print-run-dir TOPIC="$topic" TOPIC_VERSION=v4 BENCH="$bench" RUN_ID="$run_id"
make report-detail TOPIC="$topic" TOPIC_VERSION=v4 BENCH="$bench" RUN_ID="$run_id"
make plot TOPIC="$topic" TOPIC_VERSION=v4 BENCH="$bench" RUN_ID="$run_id" PUBLISH_REPORT=1
```

图表写入同批的 `board/plot/`。[安装绘图库](../../../../../doc/config/benchmark-plot.md#安装绘图库) · [发布板卡证据](../../../../../doc/output/perf.md#发布板卡证据)

## 复验目标构建

1. 从实例化模板的 Release 编译命令核对优化等级、指令集及浮点融合设置。
2. 检查普通判据的最终机器指令，确认先计算 `b*y`，再依次融合加入 `a*x` 和 `c*z`。
3. 用消去输入核对 63、64、65 点整云及 63、64、65、129 项显式索引的完整结果。
4. 通过派生对象、未对齐和不兼容坐标点型、输入输出别名及无 RTTI 构建检查普通回退。

- 浮点边界可用 `TEST_FILTER=PlaneClipper3DCloud.ClassifiesCancellationAtDispatchBoundary` 单独运行。[边界用例](test-command.md#平面与切换边界)
- 无 RTTI 可用 `CPPFLAGS=-fno-rtti` 与 `TEST_FILTER=PlaneClipper3DCloud.UsesDerivedPredicateOnOrdinaryPath` 单独运行，两种模式各通过 1 项。

## 从已接入的源码复跑

使用包含当前点字段头、裁剪 V4 和配套原生测试的 PCL 源码及匹配的 Release 安装。先在[工作台配置](../../../../../doc/config/topic-build.md)中核对 `PCL_SOURCE` 和 `PCL_INSTALL`。在工作台根目录的同一终端执行。

### 比较整云和显式子集

现行 V3 补丁用 `pcl::rvv::XYZMembers` 访问坐标。早期整云源码使用旧字段接口，不能用现行 V3 补丁反向还原。下面两次构建各自在副本中撤下 V4，再应用所选版本。无需切换 PCL 提交或改写源树。[补丁清单](../patch/README.md) · [正反向检查](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md#基线补丁的正反向检查)

```bash
topic=filters/plane-clipper3d/clip-point-cloud3d
```

V3 对整云按布局读点，显式子集走普通循环。普通与 RVV 各通过 11 项。

```bash
make verify TOPIC="$topic" TOPIC_VERSION=v3
```

V4 增加显式子集向量分流。普通与 RVV 各通过 15 项，包含 3 项 PCL 的平面裁剪测试。

```bash
make verify TOPIC="$topic" TOPIC_VERSION=v4
```

若准备副本时报告 `source matches neither side of the patch`，先核对输入是否为当前 V4 的声明和实现头，再查[源文件与副本](../../../../../doc/mirror/topic/filters/plane-clipper3d/clip-point-cloud3d/Makefile.md#构建模式)。仅改版本号无法适配旧头。

### 直接验证当前实现

`TOPIC_VERSION=pcl` 直接编译声明、实现头与原生测试源。下列命令使用上节的 `topic`。默认每种模式 15 项，全选额外执行 BoxClipper3D 和 CropBox，每种模式 17 项。[原生测试](test-command.md#原生整云和子集追加)

```bash
make check-config TOPIC="$topic" TOPIC_VERSION=pcl
```

```bash
make verify TOPIC="$topic" TOPIC_VERSION=pcl
```

```bash
make verify TOPIC="$topic" TOPIC_VERSION=pcl TEST_FILTER='*'
```

```bash
for bench in balanced high-retention subset-random-balanced; do
  make perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=pcl BENCH="$bench"
done
```

当前 PCL 的原生 `filters_clipper` 是实际 CMake Release 测试目标。可从配置好的构建目录运行 `ctest --test-dir <PCL构建目录>/test/filters -R '^filters_clipper$' --no-tests=error` 核对全部 5 个原生用例。

## 修改展示配置

- [展示代码](../perf/util/workflow.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../../doc/config/benchmark-plot.md)
