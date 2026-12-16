# RVV 数学主题命令

- 从工作台根运行。数学核和拟合系数位于工作台主题源码中。正确性对照的普通角度入口由 `PCL_SOURCE` 指定的 PCL 源码提供，可在 `config/local.mk` 或命令行覆盖。正确性驱动需 PCL 配置头、Eigen、Boost 与 RVV GoogleTest 安装。
- `verify`、`fit` 和性能入口使用工作台的拟合实现或拟合脚本。PCL 接入的数学头通过下方的原生测试入口复验。[PCL 接入补丁清单](../patch/README.md)
- 主题提供 `BENCH=acos` 和 `BENCH=acute`，缺省 `acos`。前者处理一列 float32，后者读取六列并计算点积、截断和角度，两者各写回一列。普通计时侧把 acos 输入升为 double，再将结果舍入到 float32。
- 两种模式共享优化级别和含 V 的 ISA。主题设置 `-fno-fast-math` 并沿用目标编译器的默认乘加融合设置。普通侧用 `-U__RVV10__`，显式侧用 `-D__RVV10__`。

## 配置与正确性

```bash
make help TOPIC=common/rvv-math/acos
make check-config TOPIC=common/rvv-math/acos
make build TOPIC=common/rvv-math/acos
make verify TOPIC=common/rvv-math/acos
```

- 两种模式的可执行文件在 `build/topic/common/rvv-math/acos/<mode>/test_rvv_math`。对象旁的 `.command`、`.d` 分别记录编译与实际包含路径。终端按模式显示测试通过数和日志路径。完整诊断在 `log/topic/common/rvv-math/acos/<run_id>/verify-*.log`，包含样本个数、最坏输入位型、弧度误差和最大 ULP。
- 可从[单项测试](test-command.md)复跑边界、同序比较、尾段及阈值。追加 `TEST_DETAIL=1` 可在终端展开 GoogleTest 和数值诊断，追加 `DRY_RUN=1` 预览调用。

## 验证 PCL 数学头

**日常复验**

- 第一条命令用[数学函数补丁](../patch/README.md)生成 PCL 数学头和原生测试。
- 第二条命令直接编译已接入的 PCL 源码。
- 对接入完整的当前 PCL，两条命令均在 QEMU 执行三项 `RVVMath` 测试，包括同时调用两种锐角重载的[非有限点积回归](test-command.md#原生锐角回归)。
- 如果所选源码只包含早期的单个重载或两项测试，想检查该版本本身可用 `TOPIC_VERSION=pcl`。要同时生成反余弦和两种锐角重载，请使用下方的接入前基线。

```bash
make verify-pcl TOPIC=common/rvv-math/acos TOPIC_VERSION=v1
make verify-pcl TOPIC=common/rvv-math/acos TOPIC_VERSION=pcl
```

**从接入前的源码复验补丁**

- 可以把 PCL 基线提交 `faead0519` 检出到独立目录，再把下方的 `"$pcl_base"` 换成该目录的路径。
- 命令会从这份源码生成应用补丁后的构建副本并运行原生测试。
- 若输入文件与已知版本都不匹配，查看本次日志目录中的 `prepare-pcl-overlay.log` 并核对源码差异。

```bash
make verify-pcl TOPIC=common/rvv-math/acos TOPIC_VERSION=v1 PCL_SOURCE="$pcl_base"
```

驱动位于 `build/topic/common/rvv-math/acos/<version>/rvv/test_pcl_rvv_math`。查 `obj/test_rvv_math.o.command` 和 `.o.d` 核对测试源与数学头，结果见 `log/topic/common/rvv-math/acos/<run_id>/<version>/verify-rvv-pcl-math.log`。可通过 `TEST_FILTER` 运行一个原生用例。[版本补丁](../patch/README.md)

## 性能程序与反汇编

```bash
make perf-check TOPIC=common/rvv-math/acos BENCH=acos
make perf-asm TOPIC=common/rvv-math/acos BENCH=acos
```

```bash
make perf-check TOPIC=common/rvv-math/acos BENCH=acute
make perf-asm TOPIC=common/rvv-math/acos BENCH=acute
```

- 对照 QEMU 日志中的方法、输入指纹和输出校验，查 `log/topic/common/rvv-math/acos/<run_id>/perf/<bench>/<bench>-<mode>.asm` 的最终热函数。`perf-build` 单独构建。QEMU 的 `--check` 跑功能检查，硬件计时入口在 QEMU 下返回非零。

## 实板采集

- 配置 `BOARD_TARGET` 和 `BOARD_CPU`。预检读取板型、内核和可绑核心，部署后读取该核心的 VLEN。采样规模、预热、每条样本的计时遍数和轮数来自主题 `perf/config/sampling.mk`。
- 先做短跑以核对结果和一批采样的时长。随后可用默认十档、十二轮，或以同一组参数覆盖两个范围。每轮旋转一个顺位，六种方法各两次出现在每个顺位。

```bash
make check-board TOPIC=common/rvv-math/acos
make board-benchmark TOPIC=common/rvv-math/acos BENCH=acos \
  BOARD_SIZES='16 33 4096' BOARD_ROUNDS=2 BOARD_ITERATIONS=64 BOARD_WARMUP=2
```

```bash
make board-benchmark TOPIC=common/rvv-math/acos BENCH=acos
```

```bash
make board-benchmark TOPIC=common/rvv-math/acos BENCH=acute
```

- 在 `log/topic/common/rvv-math/acos/<run_id>/board/` 查 `sample.jsonl`、`context.json`、`summary.json` 和 `report.txt`。构建证据在 `board/build/`，包含两模式命令、依赖和热函数反汇编。失败尝试可从最新板卡编号定位。

## 各方法与基线的比较

- 从工作台根读取同范围的最新实板批次。两条报告都会列出各规模的所有方法。回查报告中的图时，用 `RUN_ID` 固定该图对应的采样编号。`ns/element` 是每元素耗时中位数，`auto/method` 是每轮取 `compiler-auto-vec` 耗时除以该方法耗时后的中位数。大于 1 表示该方法更快。

```bash
make report TOPIC=common/rvv-math/acos BENCH=acos
make report TOPIC=common/rvv-math/acos BENCH=acute
```

- `BENCH=acos` 每元素是一项 float32 输入。`BENCH=acute` 每元素是一对三维向量，计时也覆盖点积、绝对值和截断。 `compiler-auto-vec` 允许自动向量化，实测热循环调用 double `acos`。如需新采样，执行[实板采集](#实板采集)中的两条命令。

## 回看与重绘

- `RUN_ID` 取对应范围的采集编号。省略时读取所选 `BENCH` 的最新尝试。`make print-run-dir TOPIC=common/rvv-math/acos BENCH=acute RUN_ID=…` 输出目录。回看首轮批次时沿用原样本中的方法名。自定义编号避开 `latest-board` 和 `latest-board-` 前缀。
- `report` 显示中位数和观测范围，`report-detail` 另列逐轮数据。重绘需要工作台 Python 环境中的绘图库。[安装绘图库](../../../../../doc/config/benchmark-plot.md#安装绘图库)

```bash
run_id=$(make -s print-run-id TOPIC=common/rvv-math/acos BENCH=acute)
make report TOPIC=common/rvv-math/acos BENCH=acute RUN_ID="$run_id"
make report-detail TOPIC=common/rvv-math/acos BENCH=acute RUN_ID="$run_id"
make plot TOPIC=common/rvv-math/acos BENCH=acute RUN_ID="$run_id"
```

- 简报旁的 PNG 和正文的 SVG 取自同一批。更新正文时，先选定任务和对应批次，再复制论文版 SVG。锐角任务将 `bench` 改为 `acute`。

```bash
topic=common/rvv-math/acos
bench=acos
run_id=$(make -s print-run-id TOPIC="$topic" BENCH="$bench")
make plot TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id" PUBLISH_REPORT=1
run_dir=$(make -s print-run-dir TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id")
for figure in "$run_dir"/plot/paper/*.svg; do
  cp "$figure" "doc/topic/$topic/img/$bench-${figure##*/}"
done
```

- 用已有的 `RUN_ID` 可离线重绘。`board/plot/paper` 和 `board/plot/detail` 提供 PNG、SVG、PDF。四张图分别比较耗时、相对标准库的配对加速比、Powell 的系数个数和两组六系数。左图按档位展示段长边界的独立点，粗体刻度为整段规模。右图以实际的 `log2` 间距连接二次幂规模。点为中位数，误差棒取逐轮最小值和最大值，自定义规模无法完整分入两侧时用真实坐标绘制单图。
- 可复制原样本到独立目录复算。工作台写同目录的 `summary.json` 与 `rvv-reference-ratios.json`，当前批次分别以 `compiler-auto-vec` 和 `rvv-powell-6` 的耗时作速度比分子。

```bash
run_dir=$(make -s print-run-dir TOPIC=common/rvv-math/acos BENCH=acute)
summary_dir=$(mktemp -d)
cp "$run_dir/sample.jsonl" "$summary_dir/sample.jsonl"
make perf-summary TOPIC=common/rvv-math/acos BENCH=acute SAMPLE_FILE="$summary_dir/sample.jsonl"
```

## 在工作台求系数

- 在工作台根准备或更新拟合环境。命令会保留已有虚拟环境，按主题要求安装 NumPy 和 SciPy。工作台脚本提供 Powell、完整角度 LP 和用于八常数对照的 Nelder–Mead 配方。

```bash
fit_dir=build/rvv-math-fit
uv venv --allow-existing --python 3.12 "$fit_dir/venv"
uv pip install --python "$fit_dir/venv/bin/python" \
  -r topic/common/rvv-math/acos/fit/requirements.txt
```

### 在终端查看系数

```bash
make fit TOPIC=common/rvv-math/acos
```

- 每种方法各有一张表，显示系数名、float64 求解值和 float32 位型。旧八常数还列出按源码八位小数格式量化的字面量与位型。

```bash
make fit TOPIC=common/rvv-math/acos FIT_METHOD=rvv-angle-lp-6
```

- `FIT_METHOD` 默认 `all`。`FIT_PYTHON` 可覆盖上一步准备的 `build/rvv-math-fit/venv/bin/python`。追加 `DRY_RUN=1` 可预览实际调用。
- 终端报告列出本次 `fit.json` 的实际路径，位于 `log/topic/common/rvv-math/acos/<run_id>/`。文件包括网格、求解设置、目标值和模型误差。调用方直接运行 `fit_acos.py` 时可从标准输出读取同一 JSON 格式。[脚本参数](../../../../../doc/mirror/topic/common/rvv-math/acos/fit/fit_acos.py.md)
- 板卡的 `rvv-powell-6`、其他约化候选和同序标量对照都读取工作台的 `include/acos_coefficients.hpp`。当前头文件中的位型与固定版本环境的拟合输出一致。八常数使用输出的 `source_decimal_format.float32_bits`。[生成与编译的位型核对](../../../../../doc/topic/common/rvv-math/acos/report.md#附录-a-拟合和编译位型)
- [源码教程](../../../../../doc/topic/common/rvv-math/acos/tutorial.md)带读每种配方。[镜像说明文件](../../../../../doc/mirror/topic/common/rvv-math/acos/README.md)追查实现和选项。[成果报告](../../../../../doc/topic/common/rvv-math/acos/report.md)列实验误差和计时。
