# 单精度指数实验复跑

从工作台根目录运行。独立数组入口只依赖交叉工具链和工作台环境，测试另需 GoogleTest。按[构建配置](../../../../../doc/config/topic-build.md)设置本机路径。普通数组测试、拟合和计时均留空 `TOPIC_VERSION`。复核已接入的寄存器实现请先看[两份接入补丁](../patch/README.md)。下文各命令共用当前终端变量。

```bash
topic=common/rvv-math/exp
```

## 先看一个真实输入

若想从九个高斯权重开始，先按[测试页](test-command.md#跟算高斯核)准备 PCL 的 common 和 2d 源码。打开详细输出后，可对照[教程](../../../../../doc/topic/common/rvv-math/exp/tutorial.md)跟踪同一个角点。

```bash
make verify-gaussian TOPIC="$topic" TOPIC_VERSION=pcl TEST_DETAIL=1
```

## 验证寄存器接口

这两条命令分别运行。需要 GNU patch、RVV 交叉工具链和 QEMU。用 `PCL_SOURCE` 指定含现有数学头和测试源的 PCL，或按[上游重放步骤](../patch/README.md#从上游重放)准备输入。第二条还需要相符的 PCL 配置头、Eigen 和 Boost。`verify-pcl` 与 `verify-gaussian` 默认直接读取所选 PCL 源码。`verify-patch` 或显式选择 `v1` 时，仅在 `build/topic/common/rvv-math/exp/v1/pcl-overlay/` 重放。

```bash
make verify-patch TOPIC="$topic" TOPIC_VERSION=v1
```

预期 RVV 六项通过，逐项比较寄存器与最后加一数组实现，并观察特殊值标志。查看 `verify-rvv-verify-patch.log`。

```bash
make verify-pcl TOPIC="$topic" TOPIC_VERSION=v1
```

预期通过 [三项原生用例](test-command.md#寄存器原生测试)。同时复验已有数学入口可追加 `TEST_FILTER='RVVMath.*'`。当前源码共 12 项，从固定上游只恢复本题和原有角度函数时共 9 项。工作台直接编译候选测试源，完整 CMake 目标为 `test_common`。

日常复验使用以下命令，可省略 `TOPIC_VERSION=pcl`。该模式不应用补丁，未接入时默认筛选不到指数用例，应返回失败。

```bash
make verify-pcl TOPIC="$topic" TOPIC_VERSION=pcl
```

## 核对计算路径

```bash
make check-config TOPIC="$topic"
```

```bash
make verify TOPIC="$topic"
```

两种构建应各通过五项。[按行为单测](test-command.md)覆盖约化、域外、相邻输入与冻结表。日常测试和计时直接读[冻结常量](../experiment/exp_coefficients.hpp)。

```bash
make perf-check TOPIC="$topic" BENCH=exp
```

```bash
make perf-asm TOPIC="$topic" BENCH=exp
```

前者在 QEMU 比较 15、16、17、4099 项的结果和输入指纹，后者在链接后的 ELF 核对普通循环的 `expf@plt` 与五个 e32m2 热函数。预览加 `DRY_RUN=1`。详细命令和输出位置随终端提示。

## 重算六次系数

单独准备含 NumPy 2.5.5、SciPy 1.18.1 的 Python 3.12 环境，把 `FIT_PYTHON` 指向其解释器。以下命令在同一终端执行，示例使用 uv。

```bash
uv venv --python 3.12 build/exp-fit
```

```bash
uv pip install --python build/exp-fit/bin/python numpy==2.5.5 scipy==1.18.1
```

```bash
make fit TOPIC="$topic" FIT_PYTHON="$PWD/build/exp-fit/bin/python"
```

[配方](../fit/fit.py)把求解版本、区间、系数、位模式及错位网格验证写入 `log/topic/common/rvv-math/exp/<run_id>/fit.json`。六次由线性规划重求，七次核对历史十进制快照。另核对补丁中 Q 的五项和三项约化常数。位模式不符会报错退出。更换求解器后先检查差异，程序不会更新源码。

## 采集 Jupiter

在本机配置目标与 CPU。准备一条与所有并行任务共用的绝对锁路径，用 `BOARD_GUARD` 调用一次 flock。本节默认 BENCH=exp，只测独立数组程序，不会选择寄存器补丁。以下以共享工作台根目录为当前目录，副本须沿用同一路径。路径应无空格，父目录须存在。预检和采集均指定已安装启动器的目录，核对显示的版本。每次新采集使用新编号。

```bash
lock="$PWD/build/jupiter-board-sampling.lock"
run_id="exp-$(date +%Y%m%d-%H%M%S)"
```

```bash
make check-board TOPIC="$topic" BENCH=exp BOARD_GUARD="flock $lock" BOARD_GLIBC_ROOT=/opt/glibc-2.43.9000
```

```bash
make -j1 board-benchmark TOPIC="$topic" BENCH=exp RUN_ID="$run_id" BOARD_GUARD="flock $lock" BOARD_GLIBC_ROOT=/opt/glibc-2.43.9000
```

[采样计划](../perf/config/sampling.mk)默认十档，`points` 是一次读写的 float 个数。每轮轮换六种方法，12 轮每档，预热 8 次后计时 512 次。生成、校验、选函数指针在计时外。普通模式是 `compiler-auto-vec`，五种 RVV 方法依次是饱和七次、保护七次、串行六次、分组六次、最后加一，见[方法表](../perf/util/methods.py)。默认实板任务只测域内。改 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_ITERATIONS`、`BOARD_WARMUP` 时另存批次。

## 离线复核与出图

选已有记录时将 `run_id` 改为该批目录名。日志根可用 `LOG_ROOT` 指定。先核对 `board/context.json` 的完成状态、程序和两侧实载库指纹、`input_checksums`，再查[样本与汇总](../../../../../doc/output/perf.md)。

```bash
make print-run-dir TOPIC="$topic" BENCH=exp RUN_ID="$run_id"
```

```bash
make report TOPIC="$topic" BENCH=exp RUN_ID="$run_id"
```

```bash
make report-detail TOPIC="$topic" BENCH=exp RUN_ID="$run_id"
```

```bash
make plot TOPIC="$topic" BENCH=exp RUN_ID="$run_id" PUBLISH_REPORT=0
```

采集和重印由 [presentation.py](../perf/util/presentation.py) 读取 [report.toml](../perf/config/report.toml)，重绘读 [plot.toml](../perf/config/plot.toml)。缺失或非法字段应失败。重印和重绘会复算原始样本并比对汇总。`board/plot/paper` 与 `detail` 各有两张图的 PNG、SVG、PDF。验图后仅在准备入稿的副本改用 `PUBLISH_REPORT=1`，会替换[简报](../perf/report/exp/summary.txt)和[报告](../../../../../doc/topic/common/rvv-math/exp/report.md)引用的两张 SVG。

另验统计时，把原始 `sample.jsonl` 复制到空目录，设 `sample` 为副本路径。下列命令会写同级 `summary.json` 与 `rvv-reference-ratios.json`。独立样本没有冻结计划，批次完整性由上述重印入口检查。

```bash
make perf-summary TOPIC="$topic" SAMPLE_FILE="$sample"
```

## 读取更名前的批次

当前主题和默认 BENCH 均用 `exp` 作末级名称，寄存器实现为 `pcl::exp_RVV_f32m2`。f32m2 表示单精度。标准库的单精度符号仍为 `expf`。原批次沿用采集时的目录、任务标识和样本。新采集只接受新名称。

从工作台根运行，先将 `root` 设为包含 `common/rvv-math/expf/` 的日志根，将 `id` 设为原运行编号。以下命令用新主题的入口加载旧协议，按原始身份核验样本，不修改原始统计。重绘会更新该批次下的 plot 目录，需保留旧图时请先复制四份输入到空日志根。

```bash
make TOPIC=common/rvv-math/exp BENCH=expf LOG_ROOT="${root:?请指定日志根}" RUN_ID="${id:?请指定原编号}" print-run-dir report report-detail plot PUBLISH_REPORT=0
```

旧 BENCH 仅用于离线复核，不向正式图目录发布。新旧编号不可跨批配对。原始样本与当前实现之间如有差别，应回查原批的源文件摘要和编译记录。

## 对照数组和寄存器

默认 `BENCH=exp` 保留原始算法实验，方便核对已有报告。若要评价实际寄存器接口，使用下面两个任务。两者都按相同长度在每一轮轮换普通循环、Add 1 last 数组和寄存器读写循环。寄存器路径直接包含所选 PCL 源码树中的 `common/include/pcl/common/impl/rvv_math.hpp`，要求已有 exp 助手。不用设置 TOPIC_VERSION。

| BENCH | 输入 |
|---|---|
| `exp-register` | 与默认任务相同的常规输入 |
| `exp-mixed` | 把每 16 项的第一项置为 88.5。输入越过 88，结果仍为有限单精度数。 |

在工作台根按下列 Bash 命令执行。跨副本同时用一块板时，lock 应指向所有任务共用的同一绝对文件。先做 QEMU 和反汇编检查，再用已配置的 Jupiter 采集。仅检查构建时，执行前两条 make 命令即可。

```bash
topic=common/rvv-math/exp
bench=exp-mixed
lock="$PWD/build/jupiter-board-sampling.lock"
make -j1 perf-check TOPIC="$topic" BENCH="$bench"
make -j1 perf-asm TOPIC="$topic" BENCH="$bench"
make check-board TOPIC="$topic" BENCH="$bench" BOARD_GUARD="flock $lock" BOARD_GLIBC_ROOT=/opt/glibc-2.43.9000
make -j1 board-benchmark TOPIC="$topic" BENCH="$bench" BOARD_GUARD="flock $lock" BOARD_GLIBC_ROOT=/opt/glibc-2.43.9000
id=$(make -s print-run-id TOPIC="$topic" BENCH="$bench")
make print-run-dir report report-detail plot TOPIC="$topic" BENCH="$bench" RUN_ID="$id" PUBLISH_REPORT=0
```

将 bench 改为 `exp-register` 后独立运行，保留两个编号。每批十档、九轮、每轮三方法，共 270 条，每条预热 8 次，计时 512 次。检查 board/build/rvv_math.hpp、rvv-bench_math.d 和 context.json 内的 register_header_sha256。三方法输入指纹须一致，两个向量方法的输出指纹和最大误差也须一致。主倍率列仍以同轮普通时间为分子，ref/method 在这两个任务中以 Add 1 last 数组时间为分子。混合列用来放大例外处理成本，不能据此推断真实输入比例。
