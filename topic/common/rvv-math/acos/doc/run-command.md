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

从工作台根目录直接编译 PCL_SOURCE 中已有的数学头和测试源。省略版本时默认选择 `pcl`。

```bash
make verify-pcl TOPIC=common/rvv-math/acos
```

只筛选本题的反余弦与锐角用例。完整实现预期三项通过，包括[非有限点积回归](test-command.md#原生锐角回归)。需要执行共享文件的所有数学测试时可显式指定 `TEST_FILTER='RVVMath.*'`。

**重放函数补丁**

仅在[声明支持的输入](../patch/README.md#重放起点)上运行。实现和原生用例来自同一构建副本，其他数学函数保持原样。预期三项通过。

```bash
make verify-pcl TOPIC=common/rvv-math/acos TOPIC_VERSION=v1
```

当前源码上下文不匹配时，查 `prepare-pcl-overlay.log` 并按[上游固定提交](../patch/README.md#重放起点)重放。上游没有数学头时，Make 先在副本中创建文件并登记 CMake，再应用本题增量。[在独立源码目录复现创建步骤](../patch/README.md#复现最初的文件创建)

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

## 锐角布局对照

`BENCH=acute` 默认使用 `ACUTE_LAYOUT=staggered`。普通和 RVV 两侧共用相同的布局规则。七列分别是输出和六列向量坐标，列内连续，首列按 4 KiB 对齐。相邻列起点间距为不小于元素数且除以 1,024 余 224 的最小 float 数。各列的页内起点依次错开 896 字节。间隔区不参与数学计算，分配和初始化在计时外。

用 `ACUTE_LAYOUT=independent` 按列独立分配。该模式可观察分配器和长度对地址的影响，各次进程的实际地址可能不同。单列 `BENCH=acos` 不使用此参数。对照结论见[为什么部分规模的锐角加速比会下降](../../../../../doc/topic/common/rvv-math/acos/report.md#35-为什么部分规模的锐角加速比会下降)。

在工作台根目录执行。先用 QEMU 和反汇编检查两个布局，再在空闲板卡复测。下面的九档为图 3 的专项对照，各批六轮。图 2 的正式主测使用默认十档、十二轮。指定 [BOARD_GLIBC_ROOT](../../../../../doc/config/topic-build.md#板端运行库) 后用 `make check-board` 核对。比较不同运行库时另建批次。

```bash
topic=common/rvv-math/acos
for layout in independent staggered; do
  make -j1 perf-check perf-asm TOPIC="$topic" BENCH=acute ACUTE_LAYOUT="$layout" || break
done
```

```bash
for layout in independent staggered; do
  id="acute-$layout-$(date +%Y%m%dT%H%M%S)"
  make -j1 board-benchmark TOPIC="$topic" BENCH=acute ACUTE_LAYOUT="$layout" \
    RUN_ID="$id" BOARD_ROUNDS=6 BOARD_ITERATIONS=64 BOARD_WARMUP=8 \
    BOARD_SIZES='4096 16128 16320 16384 16640 16880 16896 16912 17408' || break
  make report TOPIC="$topic" BENCH=acute RUN_ID="$id" || break
done
```

新锐角批次在 `context.json` 保存 `acute_layout`。每条原始记录包含 `layout`、`stride_floats` 和 `output_offset`。后者以字节计，表示首个输出相对 4 KiB 页起点的偏移。独立分配的间距记为 0，表示没有固定列距。用同一规模的 `input_checksum`、`checksum` 和 `max_abs_rad` 检查输入及各方法输出。不要合并两种布局的计时，也不要把诊断批发布为主图。重绘时指定主批 RUN_ID 和 `PUBLISH_REPORT=0`。旧批缺少布局字段时沿用原有校验。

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
make plot TOPIC=common/rvv-math/acos BENCH=acute RUN_ID="$run_id" PUBLISH_REPORT=0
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
- 板卡的 `rvv-powell-6`、其他约化候选和同序标量对照都读取工作台的 `experiment/acos_coefficients.hpp`。当前头文件中的位型与固定版本环境的拟合输出一致。八常数使用输出的 `source_decimal_format.float32_bits`。[生成与编译的位型核对](../../../../../doc/topic/common/rvv-math/acos/report.md#附录-a-拟合和编译位型)
- [源码教程](../../../../../doc/topic/common/rvv-math/acos/tutorial.md)带读每种配方。[镜像说明文件](../../../../../doc/mirror/topic/common/rvv-math/acos/README.md)追查实现和选项。[成果报告](../../../../../doc/topic/common/rvv-math/acos/report.md)列实验误差和计时。

## 修改展示配置

- [展示代码](../perf/util/presentation.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../../doc/config/benchmark-plot.md)
