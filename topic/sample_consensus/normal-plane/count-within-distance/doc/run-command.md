# 运行法线平面内点计数验证

- [Make 流程总览](../../../../../doc/topic/topic-make/tutorial.md)用本主题的连续访问任务串起[构建与验证](../../../../../doc/topic/topic-make/build.md)、[实板采集](../../../../../doc/topic/topic-make/board-benchmark.md)、[报告复算](../../../../../doc/topic/topic-make/report.md)和[绘图](../../../../../doc/topic/topic-make/plot.md)。

## 准备

- 从工作台根目录运行。沿用交叉工具链、QEMU、PCL 支撑安装与依赖配置。本主题用 GNU `patch` 生成 PCL 实现头的构建副本。Make 读取 `PATCH`，默认从 `PATH` 查找 `patch`。[工作台配置](../../../../../README.md#配置与预览)
- `PCL_SOURCE` 指向提供法线平面模板、字段组检查及数学修正的 PCL 源码。主题直接使用该树的 `test/sample_consensus/test_sample_consensus_plane_models.cpp` 和 `test/sac_plane_test.pcd`。PCL 支撑安装提供点云文件读取、控制台和其他链接依赖。测试驱动使用源码头中的样本一致性模型模板。[^topic-make]

测试与计时都保留 `-fno-fast-math`，乘加融合沿用目标编译器默认设置。用 `DRY_RUN=1` 检查两种模式的构建命令，再通过 `perf-asm` 核对实际指令。[乘加融合怎么核对](../../../../../.agents/skills/vecorge-validation/references/numerical-differences.md#找到第一处差异)

## 选择计数版本

- `COUNT_VERSION=v0` 只运行 `compiler-auto-vec`。
- 默认 `COUNT_VERSION=v4` 从当前 PCL 重放已接入的计数内核。普通侧读取源树，RVV 侧优先读取生成的计数头和数学头。
- `COUNT_VERSION=pcl` 的两种模式直接读取所选 PCL 源码。[检查编译与加载来源](../../../../../doc/env/pcl/compilation.md#编译与加载来源检查)
- V1、V2、V3 有不同的模型起点。请先按[复跑历史计数](#复跑历史计数)准备副本。三个版本都使用当前公共点字段头。

**日常复验。** 使用已接入当前字段接口、法线平面计数 V4 和选点 V3 的 PCL 源码及配套的 Release 安装。以下两条命令分别验证默认补丁和直接源码。

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance
```

```bash
make verify TOPIC=sample_consensus/normal-plane/count-within-distance COUNT_VERSION=pcl
```

从固定源码取基线、保存各版补丁和准备接入评审的步骤见补丁流程。[版本补丁清单](../patch/README.md) · [PCL 补丁工作流程](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)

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
- 当前 V4 和 `pcl` 的完整驱动在普通与 RVV 模式下各运行 33 项，其中 PCL 原生测试 18 项，工作台测试 15 项。每个 GoogleTest 摘要显示 33 项通过，Make 最后一行显示 `PASS`。
- [原报告](../../../../../doc/topic/sample_consensus/normal-plane/count-within-distance/report.md#上游点云与异常法线)的 31 项对应当时的 16 项原生测试和 15 项工作台测试。当前原生测试还包含普通平面的双精度阈值和重复索引用例。
- 通过数包含临界阈值和非单位法线用例中记录的路径差异。[单项测试](test-command.md) · [成果报告](../../../../../doc/topic/sample_consensus/normal-plane/count-within-distance/report.md)

## 复跑历史计数

先在当前源码上通过[日常复验](#选择计数版本)。历史重放只在临时目录改动模型头与数学头。保留当前 `common/include/pcl/rvv_point_traits.h` 和读写头，原生用例和点云沿用当前 `test/`。直接检出早期整棵树会缺少 `XYZFields`、`NormalFields` 等接口，即使补丁能应用，RVV 编译也会失败。[版本与头文件来源](../patch/README.md#历史补丁构建)

### 准备独立目录

从工作台根目录在同一个 Bash 终端逐条运行。下例使用环境变量 `PCL_SOURCE` 或默认的同级 PCL。若源码位置另由 `config/local.mk` 指定，请将 `pcl_src` 设为该工作树的绝对路径。`PCL_INSTALL` 沿用日常复验配置。V1 还需要能查到首次接入计数之前的 Git 历史。每次重做从新的空目录开始。

```bash
topic=sample_consensus/normal-plane/count-within-distance
```

```bash
pcl_src=$(realpath "${PCL_SOURCE:-../pcl-repos/pcl}")
```

```bash
replay=$(mktemp -d)
```

```bash
printf '%s\n' "$replay"
```

```bash
paths=(BUILD_ROOT="$replay/build" LOG_ROOT="$replay/log")
```

### 还原 V2 和 V3 的共同起点

这两版需要已有向量计数、尚未拆分计数内核的模型。先复制当前源码的相关目录，再依次撤下选点 V3 和计数 V4。二者修改同一对法线平面头。计数 V4 的反向操作还会从数学头移除接受标量平面方向的锐角重载，保留双向量形式和非有限值处理。

```bash
mkdir "$replay/base"
```

```bash
cp -R "$pcl_src/common" "$pcl_src/sample_consensus" "$pcl_src/test" "$replay/base/"
```

下面两条命令用 `GIT_CEILING_DIRECTORIES` 限制 Git 向上查找仓库，避免临时目录在另一个仓库内部时误用其根目录。

```bash
GIT_CEILING_DIRECTORIES="$replay" git -C "$replay/base" apply --reverse \
  "$PWD"/topic/sample_consensus/normal-plane/select-within-distance/patch/v3/*.patch
```

```bash
GIT_CEILING_DIRECTORIES="$replay" git -C "$replay/base" apply --reverse \
  "$PWD/topic/$topic"/patch/v4/*.patch
```

两次反向应用都须成功。失败时核对当前源码的选点与计数版本，不要在部分还原的目录上继续。保留 `base` 不动，Make 会在各版本的构建目录内分别应用计数和数学补丁。V2 按调用规模与字段间距选择读法，V3 只按字段间距选择。

```bash
make verify TOPIC="$topic" COUNT_VERSION=v2 PCL_SOURCE="$replay/base" "${paths[@]}"
```

```bash
make verify TOPIC="$topic" COUNT_VERSION=v3 PCL_SOURCE="$replay/base" "${paths[@]}"
```

### 还原 V1 的四个模型头

从上节准备的 `base` 再复制一份，保留其中的公共字段、数学头和当前测试。V1 需要普通平面和法线平面都还没有对应向量实现时的声明与实现。通过法线平面声明中首次出现 `countWithinDistanceRVV` 的提交定位其父版本。

```bash
cp -R "$replay/base" "$replay/initial"
```

```bash
models=sample_consensus/include/pcl/sample_consensus
```

```bash
first=$(git -C "$pcl_src" log --format=%H -S'countWithinDistanceRVV' \
  -- "$models/sac_model_normal_plane.h" | tail -n 1)
```

```bash
git -C "$pcl_src" rev-parse --verify "$first^"
```

上一条应输出父提交。如果 `first` 为空或父提交不存在，先检查分支和历史是否完整。仅将下列四个文件覆盖到 `initial`，让基类和派生类的声明、实现相互匹配。

```bash
git -C "$pcl_src" archive "$first^" \
  "$models"/sac_model_{plane,normal_plane}.h \
  "$models"/impl/sac_model_{plane,normal_plane}.hpp |
  tar -x -C "$replay/initial"
```

```bash
make verify TOPIC="$topic" COUNT_VERSION=v1 PCL_SOURCE="$replay/initial" "${paths[@]}"
```

三版沿用当前原生用例时，每版普通和 RVV 各应通过 33 项。可在 `"$replay/build/$topic/<版本>/rvv/obj/"` 的 `.o.d` 文件核对来源。V1 的数学头来自 `initial/common/include`，V2 和 V3 的数学头来自各自的 `pcl-overlay/common/include`。字段头始终来自 `PCL_SOURCE/common/include`，原始测量批次保持原有身份。[构建来源](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/Makefile.md#生成实现头副本)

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
- 每轮配对采集普通和所选 RVV 路径。下列命令用 `COUNT_VERSION=pcl` 测量从 PCL 源码实例化的完整计数。比较两种 RVV 加载方式时，另以同输入、同环境和同轮运行两个实现。[累计收益与本轮收益](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md#累计收益与本轮收益)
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

- 只指定 `RUN_ID` 回看时，按记录的 `build.count_version` 选择版本。若同时指定 `COUNT_VERSION`，两者必须匹配。缺少版本的旧记录仅可定位或按编号带警告重印。[按编号核对版本](../../../../../doc/topic/topic-make/report.md#按编号核对版本)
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

## 修改展示配置

- [展示代码](../perf/util/presentation.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../../doc/config/benchmark-plot.md)

## 参考资料

[^topic-make]: [主题 Makefile 的输入、编译和运行参数](../Makefile)

[^fixture]: [性能输入和样本输出说明](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/include/bench_normal_plane.hpp.md)

[^precomputed]: [预计算角度的性能程序说明](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/src/bench_precomputed_angle.cpp.md)

[^sampling]: [板卡采样默认值](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/config/sampling.mk.md)

[^plot]: [总图的显示档位和样式](../../../../../doc/mirror/topic/sample_consensus/normal-plane/count-within-distance/perf/config/plot.toml.md)
