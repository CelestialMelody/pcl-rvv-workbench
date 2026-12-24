# 复跑二维方向实验

在工作台根目录按[本机配置](../../../../../README.md#配置与预览)设置交叉工具链、QEMU 和 GoogleTest。默认测试和计时直接编译主题内的数组实现。验证寄存器接口时还需要包含 `rvv_math.hpp` 的 PCL 源码和 GNU patch。下列命令在同一终端执行。

```bash
export TOPIC=common/rvv-math/atan2
```

```bash
make check-config
```

```bash
make verify
```

两种模式应各通过四项。默认终端只显示通过数，完整测试输出保存在本次运行的日志目录。需要在终端查看每项结果和误差统计时，给 `make verify` 或 `make verify-patch` 加上 `TEST_DETAIL=1`。这个选项只改变显示方式。

[单项检查](test-command.md)给出失败定位。查看[实现推导](../../../../../doc/topic/common/rvv-math/atan2/tutorial.md)和[数值报告](../../../../../doc/topic/common/rvv-math/atan2/report.md)。

## 直接验证 PCL 源码

在上面设置 TOPIC 的终端运行。PCL_SOURCE 应指向已包含寄存器函数及其原生测试的 PCL 源码。此命令直接编译所选源码，不应用工作台补丁。默认选择 pcl，显式指定时可加 `TOPIC_VERSION=pcl`。

```bash
make verify-pcl
```

预期 rvv 模式通过三项 `RVVMath.Atan2*` 测试。筛选不到测试时命令失败。[单项运行与日志](test-command.md#直接运行-pcl-原生测试)

## 重放实现和原生测试

在[上游固定提交或对应的已接入版本](../patch/README.md#重放起点)上，显式指定 v1。下面的命令使用上文设置的 TOPIC，编译构建副本中的数学头与原生测试源。

```bash
make verify-pcl TOPIC_VERSION=v1
```

预期三项通过。核对 `build/topic/common/rvv-math/atan2/v1/rvv/obj/test_rvv_math.o.d` 时，两份文件都应来自 v1 的 `pcl-overlay/`。完整日志在 `log/topic/common/rvv-math/atan2/<run_id>/v1/verify-rvv-native.log`。当前源码不能应用补丁时，按[固定版本的取得步骤](../patch/README.md#重放起点)重新准备输入。

## 验证寄存器接口补丁

若要和工作台数组实现逐项对照，单独执行下面的目标。它使用工作台测试，默认选择 [V1 补丁](../patch/README.md)，已有数学头时只重放实现头。若固定上游源码尚无两个共享文件，则在构建副本中先应用前置补丁，再生成 Split-17 实现头。若源码已经含有同一实现，先在副本中反向应用，再重新应用。显式指定版本时可加 `TOPIC_VERSION=v1`。

```bash
make verify-patch
```

普通模式通过四项，RVV 模式通过五项，新增的一项观察浮点标志。普通模式保留标准函数对照。RVV 模式额外调用寄存器接口，对非 NaN 比较结果位模式，对 NaN 检查类别。用 [Branch 单项](test-command.md#验证补丁中的四个象限)检查教程输入。

默认从 `build/topic/common/rvv-math/atan2/v1/` 检查编译来源。

- 在 `pcl-overlay/common/include/pcl/common/impl/rvv_math.hpp` 查看新增函数。
- 在 `rvv/obj/test_direction.o.d` 核对编译器实际读到的头文件。
- 若补丁应用失败，查看 `log/topic/common/rvv-math/atan2/<run_id>/v1/prepare-pcl-overlay.log`。

## 重建系数

只需 Python 3.11 以上的标准库。每次使用新编号，已存在的 fit.json 会导致失败。可用 FIT_PYTHON 指定解释器。

```bash
make fit
```

在 `log/topic/$TOPIC/<run_id>/fit.json` 核对九项的十六进制位模式、生成参数和两个误差值。脚本校验[冻结表](../experiment/atan2_coefficients.hpp)和补丁内的九项系数，不会覆盖它们。更改表后须重新编译验证，日常构建无需拟合。

## 检查两个性能程序

```bash
make perf-check
```

```bash
make perf-asm
```

原数组任务的 BENCH 为 atan2，TOPIC_VERSION 留空。检查 `log/topic/$TOPIC/<run_id>/perf/atan2/` 的输出和两个 .asm。普通模式要有 atan2f 调用，向量模式检查各核的加载、除法、融合次数和写回。QEMU 只检查结果。

## 采集

使用真实 RVV 板卡、已配置的 SSH 目标和空闲 CPU。并发时将 BOARD_GUARD 设为共用锁的命令前缀，例如 `flock /absolute/path/to/lock`，路径由本机指定。该前缀包住检查和采集，编译在锁外。避免再套一层同名锁。

```bash
make check-board
```

```bash
make -j1 board-benchmark
```

一次运行以[采样参数](../perf/config/sampling.mk)的十档元素数、10 轮、每条 8 次预热与 128 次计时生成 500 条样本。每轮轮换起始方法。方法名按[方法表](../perf/util/methods.py)区分。只读两列并写一列，每点两个单精度奇整数，范围 −2047 至 2047，固定种子。输入生成、方法选择和结果验证在计时外。两种 11 次核仅作诊断。

## 回看同一批

最近尝试也可能失败。下面命令默认读最近一次，指定历史批时对每条命令设置相同的 RUN_ID 和 LOG_ROOT。用 print-run-dir 找到 board 目录，先查 context.json 的 status。仅 complete 批次可以重印。保留 sample.jsonl、context.json、summary.json 和 report.txt。

```bash
make print-run-dir
```

```bash
make report
```

```bash
make report-detail
```

[report.toml](../perf/config/report.toml) 控制采集结束时的报告和两种重印的文案。[plot.toml](../perf/config/plot.toml) 控制图例、单位和样式。

## 只重绘本次运行的图

`PUBLISH_REPORT` 决定是否同时替换工作台内的正式附件。**默认值为 1**。只检查结果或试改图例时，请显式传入 0，避免用补测结果覆盖正文图。

```bash
make plot PUBLISH_REPORT=0
```

这条命令更新本次运行目录下 `plot/paper/` 与 `plot/detail/` 中的 PNG、SVG、PDF。耗时图比较 std::atan2 与 Split-17。加速比图按规模分组，同一组内的点从左到右对应数表从上到下的四行。

## 更新报告中的图和简报

先用 `make print-run-dir` 核对选中的批次。确认要采用这批结果后执行下面的命令，效果与 `make plot PUBLISH_REPORT=1` 相同。

```bash
make plot
```

除了重绘本次运行的图，它还会替换主题内 `perf/report/atan2/` 的脱敏简报和正文 `img/atan2/` 的论文版 SVG。这里的“发布”只写本地文件，不会提交或推送。

## 从原始样本独立复算（可选）

日常查看结果用 `make report` 即可。要单独核对统计计算，可使用 `perf-summary`。`SAMPLE_FILE` 是这个目标要读取的原始样本文件路径。每条计时记录占 `sample.jsonl` 中的一行。

以下命令在同一终端依次执行。先定位当前批次，再在该批次目录里建立一个空子目录。若要指定历史批次，在第一条命令的 `print-run-dir` 后加上对应的 `RUN_ID`。

```bash
board_dir=$(make -s print-run-dir)
```

```bash
check_dir=$(mktemp -d "${board_dir:?}/check.XXXXXX")
```

```bash
cp "$board_dir/sample.jsonl" "$check_dir/"
```

```bash
make perf-summary SAMPLE_FILE="$check_dir/sample.jsonl"
```

程序在样本副本旁写出 `summary.json` 和 `rvv-reference-ratios.json`。前者以 std::atan2 为基线，后者以 Horner-17 为参考。下面的命令比较两份汇总，成功时没有输出。复算只核对样本本身，批次来源与采样计划仍由 `make report` 检查。

```bash
cmp "$board_dir/summary.json" "$check_dir/summary.json"
```

## 复测批长附近的变化

在相同板卡条件下独立采集一批。增加 24 和 31 对输入，保留整批两侧的比较，同时把每条计时调用数翻倍。复测独立汇总，重绘时使用 PUBLISH_REPORT=0，避免覆盖主批附件。

```bash
make -j1 board-benchmark \
  BOARD_SIZES='15 16 17 24 31 32 33 256 1024 4096 16384' \
  BOARD_ITERATIONS=256 BOARD_ROUNDS=10
```

## 对照数组和寄存器

默认 `BENCH=atan2` 保留原始算法实验，方便核对已有报告。若要评价实际寄存器接口，使用下面两个任务。两者都按相同长度在每一轮轮换普通循环、Split-17 数组和寄存器读写循环。寄存器路径直接包含所选 PCL 源码树中的 `common/include/pcl/common/impl/rvv_math.hpp`，要求已有 atan2 助手。不用设置 TOPIC_VERSION。

| BENCH | 输入 |
|---|---|
| `atan2-register` | 与默认任务相同的常规输入 |
| `atan2-mixed` | 把每 16 对的第一个 y 置为正无穷，x 保持原值。目标角仍是有限值。 |

在工作台根按下列 Bash 命令执行。跨副本同时用一块板时，lock 应指向所有任务共用的同一绝对文件。先做 QEMU 和反汇编检查，再用已配置的 Jupiter 采集。仅检查构建时，执行前两条 make 命令即可。

```bash
topic=common/rvv-math/atan2
bench=atan2-mixed
lock="$PWD/build/jupiter-board-sampling.lock"
make -j1 perf-check TOPIC="$topic" BENCH="$bench"
make -j1 perf-asm TOPIC="$topic" BENCH="$bench"
make check-board TOPIC="$topic" BENCH="$bench" BOARD_GUARD="flock $lock" BOARD_GLIBC_ROOT=/opt/glibc-2.43.9000
make -j1 board-benchmark TOPIC="$topic" BENCH="$bench" BOARD_GUARD="flock $lock" BOARD_GLIBC_ROOT=/opt/glibc-2.43.9000
id=$(make -s print-run-id TOPIC="$topic" BENCH="$bench")
make print-run-dir report report-detail plot TOPIC="$topic" BENCH="$bench" RUN_ID="$id" PUBLISH_REPORT=0
```

将 bench 改为 `atan2-register` 后独立运行，保留两个编号。每批十档、九轮、每轮三方法，共 270 条，每条预热 8 次，计时 128 次。检查 board/build/rvv_math.hpp、rvv-bench_math.d 和 context.json 内的 register_header_sha256。三方法输入指纹须一致，两个向量方法的输出指纹和最大误差也须一致。主倍率列仍以同轮普通时间为分子，ref/method 在这两个任务中以 Split-17 数组时间为分子。混合列用来放大例外处理成本，不能据此推断真实输入比例。
