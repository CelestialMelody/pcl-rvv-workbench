# 点字段读写命令

- 从工作台根目录运行。首次使用先按[工作台配置与预览](../../../../README.md#配置与预览)准备环境。这里的命令显式选择 `TOPIC=common/rvv-point-kernel`。同一组命令在同一个终端依次执行，每条成功后再继续。
- [运行一个具名测试](#运行单项测试) · [在板卡采样](#新建实板采集) · [回看已有报告](#回看已有报告) · [从样本复算](#从样本重算统计) · [离线重绘](#离线重绘)。
- 点字段用例检查接口、布局和读写结果。`perf-check` 用 QEMU（指令集模拟器）核对性能程序的输出，性能采样在真实板卡上执行。已有完整记录可直接回看报告和重绘。[实现说明](../../../../doc/topic/common/rvv-point-kernel/tutorial.md) · [成果报告](../../../../doc/topic/common/rvv-point-kernel/report.md)

## 选择构建版本

- `TOPIC_VERSION=v0` 编译 `BENCH` 所选的普通 C++ 读写程序，用 0、1、16、37 个点检查读写。
- 默认验证点字段读写接口（`TOPIC_VERSION=v1`）。接口测试与显式 RVV 计时使用补丁提供的头，普通计时只用所选 PCL 提供的点类型。板卡配对使用同一份输入。
- `TOPIC_VERSION=pcl` 从已包含 `strided_load3_f32m1`、其他读写接口与字段组检查的 PCL 源码直接编译接口测试和性能程序。[补丁清单](../patch/README.md) · [补丁工作流程](../../../../doc/workflow/pcl-patch.md)

**日常复验。** 使用工作台配置的 PCL 源码。

```bash
make verify TOPIC=common/rvv-point-kernel TOPIC_VERSION=v1
make verify TOPIC=common/rvv-point-kernel TOPIC_VERSION=pcl
```

**从同一基线复验**

- 可以把尚未加入 RVV 点字段读写头的 PCL 提交 `00a2e6122` 检出到独立目录，再把下方的 `"$pcl_base"` 换成该目录的路径。
- 两条命令分别检查普通读写和采用[点字段读写补丁](../patch/README.md)的构建。

```bash
make perf-check TOPIC=common/rvv-point-kernel TOPIC_VERSION=v0 PCL_SOURCE="$pcl_base"
make verify TOPIC=common/rvv-point-kernel TOPIC_VERSION=v1 PCL_SOURCE="$pcl_base"
```

## 构建与验证

### 运行单项测试

- 下面的命令构建测试驱动，在 QEMU 中运行 RVV 版本的“三字段跨步加载”用例。`TEST_FILTER` 使用 GoogleTest 的完整用例名[^test-input]。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.StridedThreeFieldLoadReadsEveryLane
```

- 在 `[ RUN      ]` 行核对用例名，结果应有 `[  PASSED  ] 1 test.`，最后出现 `[PASS] verify`。过滤条件没有选中用例时，验证会失败。其他用例的名称和源码见[单项命令清单](test-command.md)。

### 完整验证

- 只构建测试驱动时执行以下命令。

```bash
make build TOPIC=common/rvv-point-kernel
```

- 要构建并运行完整的正确性检查，执行以下命令。

```bash
make verify TOPIC=common/rvv-point-kernel
```

- `build` 生成 `compiler-auto-vec` 和 `rvv` 两份驱动以及各自的链接命令。`verify` 依次运行普通侧 2 项类型特征、显式侧 2 项类型特征和 14 项读写检查。成功时三个分组各有 `[  PASSED  ]`，计数依次为 2、2、14，最后出现 `[PASS] verify`[^topic-makefile]。
- `make list-tests TOPIC=common/rvv-point-kernel` 列出测试用到的源文件。各文件的补丁在 `pcl-overlay/common/include/` 生成读写原语和字段组检查。按标签加载的入口从主题的 `include/` 编译。对象的 `.o.d` 记录两种来源，`test/src/compile_api.cpp` 随两个构建模式检查接口。[补丁清单](../patch/README.md) · [构建入口说明](../../../../doc/mirror/topic/common/rvv-point-kernel/Makefile.md)

## 产物与定位

| 默认位置                                         | 内容                                                                                                     |
| ------------------------------------------------ | -------------------------------------------------------------------------------------------------------- |
| `build/topic/<topic>/<version>/<mode>/test_point_kernel` | 从补丁副本或已接入的 PCL 源码构建的接口测试驱动。同目录的 `.command` 记录链接命令和对象集合。 |
| 同目录的 `obj/`                                | 各源文件的对象、编译命令记录 `.command` 和头文件依赖 `.d`。                                          |
| `log/topic/<topic>/<run_id>/<version>/`        | 本次构建或验证的完整输出。运行结束时显示目录，编译或测试失败时从对应日志查原因。                         |
| 同一日志目录的 `verify-<mode>-<group>.log`     | 完整验证按 `traits` 和 `load-store` 分组。使用 `TEST_FILTER` 时查看 `verify-rvv-selection.log`。 |

## xyz 读写性能程序

- `BENCH` 选择一个测量任务，默认是 `strided_xyz_load`。用 `make list-benches TOPIC=common/rvv-point-kernel` 列出任务名，各任务的访问方式见[加载与写回的选择](#选择加载或写回)。

### 核对性能构建参数

- 下例只预览编译和链接。查看两条带 `-c` 的编译命令，默认普通侧为 `-O3 -U__RVV10__`，显式侧为 `-O3 -D__RVV10__`。二者使用同一指令集和向量位宽。覆盖 `CXXFLAGS` 后以实际命令为准。[编译模式与基线](../../../../.agents/skills/pcl-workbench-validation/SKILL.md#编译模式与基线)

```bash
make perf-build TOPIC=common/rvv-point-kernel BENCH=strided_xyz_load DRY_RUN=1
```

- 要确认普通侧实际执行的指令，导出同一任务的热函数，在命令显示的目录中打开 `load_xyz_auto.asm`。例如，若在 `load_xyz_auto` 中看到 `vlseg8e32.v` 和 `vse32.v`，说明该构建的普通循环生成了向量读写指令。编译选项说明允许的优化，具体指令以本次二进制为准。

```bash
make perf-asm TOPIC=common/rvv-point-kernel BENCH=strided_xyz_load
```

### 构建与检查

**交叉构建索引加载**

- 构建普通 C++ 与显式 RVV（RISC-V 向量扩展）两份程序。分别查看 `build/topic/common/rvv-point-kernel/<version>/perf/<mode>/bench_indexed_xyz_load`。

```bash
make perf-build TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_load
```

**检查跨步写回**

- 在 QEMU 中核对普通 C++、逐字段和分段三种方法的输出。每种方法应显示 `checked method=… points=0,1,16,37 fields=x,y,z`，最后显示 `[PASS] verify`。

```bash
make perf-check TOPIC=common/rvv-point-kernel BENCH=strided_xyz_store
```

**导出索引写回的反汇编**

- 从最终二进制导出三个热函数的反汇编。打开输出目录 `log/topic/common/rvv-point-kernel/<run_id>/<version>/perf/` 下的 `store_xyz_auto.asm`、`store_xyz_fields.asm` 和 `store_xyz_segment.asm`。

```bash
make perf-asm TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store
```

- `perf-check` 和 `perf-asm` 都会先构建所需程序，支持 `DRY_RUN=1` 预览。性能计时在已确认的真实板卡上执行。

## 板卡测量、报告与图

### 新建实板采集

- 在本机 `config/local.mk` 设置 `BOARD_TARGET`，使用已核对主机密钥、可非交互登录的 SSH（远程登录）目标。`BOARD_CPU` 可指定允许绑定的 RVV 核心。板端需要 RISC-V Linux、Python 3、`taskset`、兼容的运行库，以及允许执行临时程序的用户主目录。
- 初次出图前，先在 Make 使用的 Python 环境[安装 vecorge-plot](../../../../doc/config/benchmark-plot.md#安装绘图库)。
- 首次采集、查看报告和出图可以直接执行下面三行。`board-benchmark` 自动分配运行编号。后两条命令读取本主题最近一次板卡尝试。顺序执行这三条时，报告和图来自刚完成的这一批[^board-make]<sup>,</sup>[^board-report]。

```bash
make board-benchmark TOPIC=common/rvv-point-kernel
make report TOPIC=common/rvv-point-kernel
make plot TOPIC=common/rvv-point-kernel
```

- 默认测量跨步 xyz 加载（`strided_xyz_load`）。计划从 1,024 到 1,048,576 点取 11 档，每档 6 轮、每轮 3 种方法，共 198 条样本。每条样本预热 1 遍、计时 128 遍[^sampling-defaults]<sup>,</sup>[^sampling-order]。
- 采集会构建两份程序、导出三个热函数的反汇编、经 SSH 部署并逐轮测量，完成后显示摘要和 `[PASS] board`。`report` 在本机重印各规模的每点耗时与配对加速比中位数。[采样和汇总实现](../../../../doc/topic/common/rvv-point-kernel/tutorial.md#从样本到图)
- 默认在 `log/topic/<topic>/<run_id>/board/` 保存 `context.json`、`sample.jsonl`、`summary.json` 和采集时的完整报告 `report.txt`。`plot` 显示 `[OK] plot` 和图目录。`plot/paper/` 和 `plot/detail/` 各有 9 个文件，分别为整次遍历耗时、每 1,024 点耗时和配对加速比的 PNG、SVG 和 PDF。[图版与统计](../../../../doc/config/benchmark-plot.md#图版与统计)

### 选择加载或写回

| 点的访问方式         | 加载（load）                 | 写回（store）         |
| -------------------- | ---------------------------- | --------------------- |
| 跨步访问连续点       | `strided_xyz_load`（默认） | `strided_xyz_store` |
| 按字节偏移访问索引点 | `indexed_xyz_load`         | `indexed_xyz_store` |

- 每批只执行表中的一个任务。默认加载按固定跨步遍历相邻点。要按索引取点，采集时选 `BENCH=indexed_xyz_load`。
- 同一任务的每个规模、每一轮都运行普通 C++ 基线（`compiler-auto-vec`）、RVV 逐字段（`field-wise`）和 RVV 分段（`segment`）。逐字段分别访问 x、y、z，分段用一条段访存指令访问三字段。采集器将基线交给普通程序，两种显式方法交给 RVV 程序，并轮换每轮的执行次序[^bench-guide]<sup>,</sup>[^sampling-order]。
- 下面测量索引写回。三种方法按同一组偏移写回，其中显式 RVV 分别使用逐字段散写和分段散写。同样可以把第一行的任务换为 `BENCH=strided_xyz_store` 来测连续点写回。报告和图从这批的 `context.json` 读取任务名[^board-report]。

```bash
make board-benchmark TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store
make report TOPIC=common/rvv-point-kernel
make plot TOPIC=common/rvv-point-kernel
```

### 检查与调整采样计划

- 可以依次检查板卡连接、在 QEMU 核对索引写回的三种方法，再预览同一任务的采样计划。连接成功时显示 `[OK] board`、型号及核心。预览显示规模、轮数、方法数、计时和预热遍数，以及构建与反汇编命令。

```bash
make check-board TOPIC=common/rvv-point-kernel
make perf-check TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store
make board-benchmark TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store DRY_RUN=1
```

- 单次调整可在命令行覆盖默认值。[通用采样字段](../../../../doc/config/topic-build.md#板卡采样参数) · [本主题的默认值和规模范围](../../../../doc/mirror/topic/common/rvv-point-kernel/perf/config/sampling.mk.md)
- 预览指数 10 至 19，预期第一条计划为 `10 sizes x 6 rounds x 3 methods`。将 `BOARD_SIZES` 设为空以使用指数范围。

```bash
make board-benchmark TOPIC=common/rvv-point-kernel DRY_RUN=1 \
  BOARD_SIZES= BOARD_SIZE_LOG2_MIN=10 BOARD_SIZE_LOG2_MAX=19
```

- 预览指定规模，取 1,024 和 4,096 点各三轮。预期为 `2 sizes x 3 rounds x 3 methods, 16 timed and 2 warmup passes per sample`，共 18 条计划样本。

```bash
make board-benchmark TOPIC=common/rvv-point-kernel DRY_RUN=1 \
  BOARD_SIZES='1024 4096' BOARD_ROUNDS=3 \
  BOARD_ITERATIONS=16 BOARD_WARMUP=2
```

- 采样进度行的方法名称来自主题 `perf/config/progress.toml`，终端配色与进度开关由工作台 `config/console.toml` 提供。[采样进度文案](../../../../doc/config/benchmark-progress.md) · [终端显示配置](../../../../doc/config/console.md)

### 回看已有报告

- 再次执行 `board-benchmark` 会分配新编号并重新采样，也可通过 `RUN_ID` 传入尚未使用的编号。要重印已有结果，单独运行 `make report TOPIC=common/rvv-point-kernel` 即可。只要主机保留完整记录，离线查看和重绘都可在板卡断开时进行。
- `report`、`report-detail` 和 `plot` 默认按 `TOPIC_VERSION` 选择最近一次板卡尝试。读取前会检查 `context.json` 中的状态为 `complete`，并用 `sample.jsonl` 复核 `summary.json`。最近一次尝试中断或失败时，用 `make -s print-run-dir TOPIC=common/rvv-point-kernel` 定位该批，查看 `context.json`、已生成的日志和部分样本。要继续查看结果，可指定另一完整批次的 `RUN_ID`[^board-report]。
- 要回看某项任务，例如索引加载，在保存的记录中找 `context.json` 的 `benchmark` 为 `indexed_xyz_load` 的完整批次，再用 `RUN_ID` 选中它。`BENCH` 用于选择新采集的任务，报告和绘图每次读取一个已有批次。[四项任务的报告图](../../../../doc/topic/common/rvv-point-kernel/report.md#4-结果)
- 最近一次尝试已完成时，执行下面的命令固定其编号，便于稍后复算和重绘。要查较早的运行，在日志根目录找到包含 `board/report.txt` 的批次，将该批次的目录名赋给第一行的 `run_id`。后续两节在同一个终端使用此处得到的 `run_id` 和 `run_dir`。

```bash
run_id=$(make -s print-run-id TOPIC=common/rvv-point-kernel)
run_dir=$(make -s print-run-dir TOPIC=common/rvv-point-kernel RUN_ID="$run_id")
printf '%s\n' "$run_dir/report.txt"
make report-detail TOPIC=common/rvv-point-kernel RUN_ID="$run_id"
```

- `report-detail` 额外显示逐轮数据和配对范围。离线重印应用当前报告文案，`report.txt` 保留采集时的版本。[报告文案配置](../../../../doc/config/benchmark-report.md)

### 从样本重算统计

- 先执行[回看已有报告](#回看已有报告)中的定位命令。以下用 `context.json` 取得所选批次的任务名，并把样本复制到临时目录复算。`perf-summary` 写入副本同目录的 `summary.json`，终端显示新文件路径。[字段与统计方法](../../../../doc/output/perf.md#配对与汇总)

```bash
bench=$(python3 -c 'import json, sys; print(json.load(sys.stdin)["benchmark"])' \
  < "$run_dir/context.json")
summary_dir=$(mktemp -d)
cp "$run_dir/sample.jsonl" "$summary_dir/sample.jsonl"
make perf-summary TOPIC=common/rvv-point-kernel \
  BENCH="$bench" SAMPLE_FILE="$summary_dir/sample.jsonl"
```

- 可把新汇总与 `$run_dir/summary.json` 比较。报告和重绘还会核对计划中的规模、轮号及遍数。样本与保存的汇总有差异时，入口报 `summary.json differs from the paired samples in sample.jsonl`。

### 离线重绘

- 从[回看已有报告](#回看已有报告)取得 `run_id` 和 `run_dir`。下例按指定编号重绘，在原批次的 `plot/` 目录导出。主机读取当前图配置，可按[配置说明](../../../../doc/config/benchmark-plot.md)调整单位或文案。[配置摘录与生效时机](../../../../doc/mirror/topic/common/rvv-point-kernel/perf/config/plot.toml.md)

```bash
make plot TOPIC=common/rvv-point-kernel RUN_ID="$run_id"
```

- 发布正式报告的附件时，给报告对应批次的重绘命令加 `PUBLISH_REPORT=1`。主题的 `perf/report/<BENCH>/` 保存脱敏简报和论文版 PNG。[发布板卡证据](../../../../doc/output/perf.md#发布板卡证据)

- 要保留原图，可先复制采集记录再出图。下例的 `LOG_ROOT` 指向复制后的记录根目录，`MPLCONFIGDIR` 指定本次字体缓存，终端显示副本中的图目录。

```bash
plot_root=$(mktemp -d)
plot_run="$plot_root/common/rvv-point-kernel/$run_id/board"
mkdir -p "$plot_run"
cp "$run_dir"/{context.json,sample.jsonl,summary.json,report.txt} "$plot_run/"
make plot TOPIC=common/rvv-point-kernel RUN_ID="$run_id" \
  LOG_ROOT="$plot_root" MPLCONFIGDIR="$plot_root/matplotlib"
```

## 参考资料

[^test-input]: [三字段跨步加载用例的输入与断言](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_load3.cpp.md)

[^topic-makefile]: [主题 Makefile 的构建模式、用例清单和 `verify` 规则](../Makefile)

[^bench-guide]: [选点、读写方向和字段处理方式](../../../../doc/topic/common/rvv-point-kernel/tutorial.md#选点方式与字段读写)

[^board-make]: [板卡采集和离线报告的 Make 目标](../perf/mk/board.mk)

[^board-report]: [板卡工作流中的运行选择、产物与离线校验](../perf/util/workflow.py)

[^sampling-defaults]: [板卡采样的默认规模、轮数、计时与预热遍数](../perf/config/sampling.mk)

[^sampling-order]: [板卡采集器 `sample_plan()` 的逐轮顺序](../../../../util/lib/python/perf/board.py)
