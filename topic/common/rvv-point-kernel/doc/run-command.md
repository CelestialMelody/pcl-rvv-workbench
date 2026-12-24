# 点字段读写命令

- 从工作台根目录运行。首次使用先按[工作台配置与预览](../../../../README.md#配置与预览)准备环境。这里的命令显式选择 `TOPIC=common/rvv-point-kernel`。同一组命令在同一个终端依次执行，每条成功后再继续。
- [运行一个具名测试](#运行单项测试) · [在板卡采样](#新建实板采集) · [回看已有报告](#回看已有报告) · [从样本复算](#从样本重算统计) · [离线重绘](#离线重绘)。
- 点字段用例检查接口、布局和读写结果。`perf-check` 用 QEMU（指令集模拟器）核对性能程序的输出，性能采样在真实板卡上执行。已有完整记录可直接回看报告和重绘。[实现说明](../../../../doc/topic/common/rvv-point-kernel/tutorial.md) · [成果报告](../../../../doc/topic/common/rvv-point-kernel/report.md)

- [点字段访问矩阵](#点字段访问矩阵) · [七型读取与图表](../../../../doc/topic/common/rvv-point-kernel/report.md#直接顺序的七种点型)

## 选择构建版本

- `TOPIC_VERSION=v0` 编译 `BENCH` 所选的普通 C++ 读写程序，用 0、1、16、37 个点检查读写。
- 默认验证点字段读写接口（`TOPIC_VERSION=v1`）。两种模式都使用补丁生成的字段类型检查，普通计时仍用普通 C++ 循环。板卡配对使用同一份输入。
- `TOPIC_VERSION=pcl` 从已包含 `pcl::rvv::Fields`、`offsetsFitU32`、公共换算函数和读写入口的 PCL 源码直接编译接口测试和性能程序。[补丁清单](../patch/README.md) · [补丁工作流程](../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)

**日常复验。** 先从工作台补丁生成读写头并验证。

```bash
make verify TOPIC=common/rvv-point-kernel TOPIC_VERSION=v1
```

再直接验证本机配置指向的 PCL 源码。

```bash
make verify TOPIC=common/rvv-point-kernel TOPIC_VERSION=pcl
```

**从同一基线复验**

在包含完整提交历史的 PCL 源码库中，找到第一次加入字段头的提交。以下命令在工作台根目录运行，`pcl_src` 指向要复验的 PCL 检出。

```bash
pcl_src=$(realpath ../pcl-repos/pcl)
```

```bash
initial=$(git -C "$pcl_src" log -1 --format=%H --diff-filter=A -- \
  common/include/pcl/rvv_point_traits.h)
```

在独立目录检出该提交的父版本。若 `initial` 为空，先核对选中的分支和历史是否完整。

```bash
pcl_base=$(mktemp -d)
```

```bash
git clone --quiet --no-checkout "$pcl_src" "$pcl_base"
```

```bash
git -C "$pcl_base" checkout --quiet --detach "$initial^"
```

- 两条命令分别检查普通读写和采用[点字段读写补丁](../patch/README.md)的构建。

```bash
make perf-check TOPIC=common/rvv-point-kernel TOPIC_VERSION=v0 PCL_SOURCE="$pcl_base"
```

```bash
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
- `make list-tests TOPIC=common/rvv-point-kernel` 列出测试用到的源文件。`TOPIC_VERSION=v1` 使用 `pcl-overlay/common/include/` 中的公共头，`TOPIC_VERSION=pcl` 直接使用所选 PCL 源码。按标签加载用例通过 `Fields` 取得注册偏移后调用 PCL 索引加载。对象的 `.o.d` 记录实际头文件来源，`test/src/compile_api.cpp` 随两个构建模式检查接口。[补丁清单](../patch/README.md) · [构建入口说明](../../../../doc/mirror/topic/common/rvv-point-kernel/Makefile.md)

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

### 指定点型和索引顺序的研究构建

设置 `XYZ_INDEXED_POINT_TYPE`、`XYZ_INDEXED_POINT_BYTES`、`XYZ_INDEXED_ORDER` 三个编译宏，可选择一个内置点型及递增或完全乱序。下例从工作台根执行，利用独立构建目录和运行编号检查 `PointXYZ` 的 XYZ 索引加载。

```bash
make perf-check perf-asm TOPIC=common/rvv-point-kernel TOPIC_VERSION=pcl \
  BENCH=indexed_xyz_load BUILD_ROOT=build/point-xyz-study LOG_ROOT=log/point-xyz-study \
  RUN_ID=point-xyz-ascending PUBLISH_REPORT=0 \
  "CXXFLAGS=-O3 -fPIC -fno-strict-aliasing -std=c++17 \
  -DXYZ_INDEXED_POINT_TYPE=PointXYZ -DXYZ_INDEXED_POINT_BYTES=16 \
  -DXYZ_INDEXED_ORDER=ascending"
```

三种热函数沿用原有名称。研究程序的 `--check` 增加批长边界、重复点号与间隔布局，以及各规模的检查。`--indices POINTS` 可以导出测量输入对应的小端 uint32_t 点号列表。板卡研究采样将每个点型和顺序写入独立的 `context.json`，并记录点号摘要。研究批次的离线绘图用 `PUBLISH_REPORT=0`。

## 板卡测量、报告与图

- [Make 流程总览](../../../../doc/topic/topic-make/tutorial.md)用法线平面计数讲解三个目标。点字段主题的批次选择与复核见[点字段采集工作流](../../../../doc/mirror/topic/common/rvv-point-kernel/perf/util/workflow.py.md)。

### 新建实板采集

- 在本机 `config/local.mk` 设置 `BOARD_TARGET`，使用已核对主机密钥、可非交互登录的 SSH（远程登录）目标。`BOARD_CPU` 可指定允许绑定的 RVV 核心。板端需要 RISC-V Linux、Python 3、`taskset`、兼容的运行库，以及允许执行临时程序的用户主目录。
- 初次出图前，先在 Make 使用的 Python 环境[安装 vecorge-plot](../../../../doc/config/benchmark-plot.md#安装绘图库)。
- 正式计时前，先[验证接口](#完整验证)，再检查默认性能程序和板卡。第一条应列出三种方法的检查结果，第二条应显示 `[OK] board`、型号及核心。

```bash
make perf-check TOPIC=common/rvv-point-kernel BENCH=strided_xyz_load
```

```bash
make check-board TOPIC=common/rvv-point-kernel
```

- 以下示例用 `PUBLISH_REPORT=0` 将图留在批次目录。省略这个参数时，默认还会替换[报告附件](#离线重绘)。
- `board-benchmark` 自动分配运行编号。后两条命令读取本主题最近一次板卡尝试。顺序执行这三条时，报告和图来自刚完成的这一批[^board-make]<sup>,</sup>[^board-report]。

```bash
make board-benchmark TOPIC=common/rvv-point-kernel
```

```bash
make report TOPIC=common/rvv-point-kernel
```

```bash
make plot TOPIC=common/rvv-point-kernel PUBLISH_REPORT=0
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
- 下面测量索引写回。三种方法按同一组偏移写回，其中显式 RVV 分别使用逐字段散写和分段散写。同样可以把第一条命令的任务换为 `BENCH=strided_xyz_store` 来测连续点写回。报告和图从这批的 `context.json` 读取任务名[^board-report]。

```bash
make board-benchmark TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store
```

```bash
make report TOPIC=common/rvv-point-kernel
```

```bash
make plot TOPIC=common/rvv-point-kernel PUBLISH_REPORT=0
```

### 检查与调整采样计划

- 可以依次检查板卡连接、在 QEMU 核对索引写回的三种方法，再预览同一任务的采样计划。连接成功时显示 `[OK] board`、型号及核心。预览显示规模、轮数、方法数、计时和预热遍数，以及构建与反汇编命令。

```bash
make check-board TOPIC=common/rvv-point-kernel
```

```bash
make perf-check TOPIC=common/rvv-point-kernel BENCH=indexed_xyz_store
```

```bash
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
- 最近一次尝试已完成时，执行下面的命令固定其编号，便于稍后复算和重绘。要查较早的运行，在日志根目录找到包含 `board/report.txt` 的批次，将该批次的目录名赋给第一条命令中的 `run_id`。后续两节在同一个终端使用此处得到的 `run_id` 和 `run_dir`。

```bash
run_id=$(make -s print-run-id TOPIC=common/rvv-point-kernel)
```

```bash
run_dir=$(make -s print-run-dir TOPIC=common/rvv-point-kernel RUN_ID="$run_id")
```

```bash
printf '%s\n' "$run_dir/report.txt"
```

```bash
make report-detail TOPIC=common/rvv-point-kernel RUN_ID="$run_id"
```

- `report-detail` 额外显示逐轮数据和配对范围。离线重印应用当前报告文案，`report.txt` 保留采集时的版本。[报告文案配置](../../../../doc/config/benchmark-report.md)

### 从样本重算统计

- 先执行[回看已有报告](#回看已有报告)中的定位命令。以下用 `context.json` 取得所选批次的任务名，并把样本复制到临时目录复算。`perf-summary` 写入副本同目录的 `summary.json`，终端显示新文件路径。[字段与统计方法](../../../../doc/output/perf.md#配对与汇总)

```bash
bench=$(python3 -c 'import json, sys; print(json.load(sys.stdin)["benchmark"])' \
  < "$run_dir/context.json")
```

```bash
summary_dir=$(mktemp -d)
```

```bash
cp "$run_dir/sample.jsonl" "$summary_dir/sample.jsonl"
```

```bash
make perf-summary TOPIC=common/rvv-point-kernel \
  BENCH="$bench" SAMPLE_FILE="$summary_dir/sample.jsonl"
```

- 可把新汇总与 `$run_dir/summary.json` 比较。报告和重绘还会核对计划中的规模、轮号及遍数。样本与保存的汇总有差异时，入口报 `summary.json differs from the paired samples in sample.jsonl`。

### 离线重绘

- 从[回看已有报告](#回看已有报告)取得 `run_id` 和 `run_dir`。下例按指定编号重绘，会替换原批次 `plot/` 目录里的同名图。主机读取当前图配置，可按[配置说明](../../../../doc/config/benchmark-plot.md)调整单位或文案。[配置摘录与生效时机](../../../../doc/mirror/topic/common/rvv-point-kernel/perf/config/plot.toml.md)

```bash
make plot TOPIC=common/rvv-point-kernel PUBLISH_REPORT=0 RUN_ID="$run_id"
```

- `PUBLISH_REPORT` 默认是 `1`。确认要更新正式附件时，先用下方命令预览 `plot` 和 `publish` 的位置。去掉 `DRY_RUN=1` 后执行会同时替换本批次的同名图和主题 `perf/report/<BENCH>/` 里的脱敏简报与论文版 PNG。[发布板卡证据](../../../../doc/output/perf.md#发布板卡证据)

```bash
make plot TOPIC=common/rvv-point-kernel RUN_ID="$run_id" PUBLISH_REPORT=1 DRY_RUN=1
```

- 要保留原图，可先复制采集记录再出图。下例的 `LOG_ROOT` 指向复制后的记录根目录，`MPLCONFIGDIR` 指定本次字体缓存，终端显示副本中的图目录。

```bash
plot_root=$(mktemp -d)
```

```bash
plot_run="$plot_root/common/rvv-point-kernel/$run_id/board"
```

```bash
mkdir -p "$plot_run"
```

```bash
cp "$run_dir"/{context.json,sample.jsonl,summary.json,report.txt} "$plot_run/"
```

```bash
make plot TOPIC=common/rvv-point-kernel PUBLISH_REPORT=0 RUN_ID="$run_id" \
  LOG_ROOT="$plot_root" MPLCONFIGDIR="$plot_root/matplotlib"
```

## 点字段访问矩阵

[七型图表](../../../../doc/topic/common/rvv-point-kernel/report.md#直接顺序的七种点型) · [配对统计](../perf/report/access-study/README.md) · [单批回看](#单批回看) · [完整联合复算](#完整联合复算) · [首轮归档核对](#首轮归档核对)

首次复跑按下列顺序操作。已有完整运行时，可直接跳到单批回看或完整联合复算。

### 选择输入和输出目录

从工作台根目录打开 Bash，后续命令在同一终端逐条执行，每一步成功后再继续。先按[配置与预览](../../../../README.md#配置与预览)准备编译器、QEMU、Python 环境及板卡。

选择包含现行 RVV 平面和球模型计数实现的 PCL 源码。

```bash
pcl_src=$(realpath ../pcl-repos/pcl)
```

首次运行时，先在工作台根目录准备 `tmp` 目录。回看已有结果时，把 `access_root` 设为原实验目录的绝对路径，跳过下面两个创建步骤。

```bash
mkdir -p "$PWD/tmp"
```

为本次实验创建独立目录。

```bash
access_root=$(mktemp -d "$PWD/tmp/point-access.XXXXXXXX")
```

记下输出路径，后续构建和复算都用它。

```bash
printf '%s\n' "$access_root"
```

设置主题及其性能程序目录。

```bash
topic=common/rvv-point-kernel
```

```bash
perf="$PWD/topic/$topic/perf"
```

设置共用的 Make 参数。后续的 `"${common[@]}"` 展开为下列选项，实验图只写入运行目录。

```bash
common=(
  TOPIC="$topic" TOPIC_VERSION=pcl PCL_SOURCE="$pcl_src"
  LOG_ROOT="$access_root/log" PUBLISH_REPORT=0
)
```

把后续每批采样放在 `runs` 下。

```bash
runs="$access_root/runs"
```

在主机核对汇总和板端协议。

```bash
make access-tests "${common[@]}"
```

### 首次生成矩阵

从 `milk.pcd` 捕获实际近邻点号。

```bash
make access-trace "${common[@]}" RUN_ID=trace \
  BUILD_ROOT="$access_root/build/trace" \
  TRACE_PCD="$pcl_src/test/milk.pcd" TRACE_FILE="$access_root/neighbors.bin"
```

构建普通与 RVV 两份矩阵程序。

```bash
make access-build "${common[@]}" RUN_ID=matrix-build \
  ACCESS_PROGRAM=bench_access_matrix BUILD_ROOT="$access_root/build/matrix"
```

生成包含真实近邻的 2,934 条采样计划。直接顺序的 105 组中包含九个交叉点。固定访问数的对照复用其中的两组小云条件。

```bash
make access-plan "${common[@]}" ACCESS_KIND=matrix \
  ACCESS_TRACE="$access_root/neighbors.bin" \
  ACCESS_PLAN="$access_root/matrix-plan.json"
```

用实际程序核对 QEMU 输出、字段布局、点号、依赖和反汇编。准备清单及其旁边的 `*-evidence/inputs/` 保存程序和点号的核验依据。

```bash
make access-prepare "${common[@]}" RUN_ID=matrix-check \
  ACCESS_KIND=matrix ACCESS_PROGRAM=bench_access_matrix \
  BUILD_ROOT="$access_root/build/matrix" \
  ACCESS_TRACE="$access_root/neighbors.bin" \
  ACCESS_PLAN="$access_root/matrix-plan.json" \
  ACCESS_PREPARED="$access_root/matrix.json"
```

**可选输入**

- 省略近邻捕获并去掉计划、准备命令中的 `ACCESS_TRACE`，默认矩阵为 2,916 条。相应地省去 `real` 批及复测清单中的近邻组。
- 要重测七型两种索引顺序，给 `access-plan` 增加 `ACCESS_INCLUDE_INDEXED=1`，另采 `indexed` 批，增加 3,780 条，汇总生成 `indexed.tsv`。首轮原程序见[显式点型构建](#指定点型和索引顺序的研究构建)。
- 核对首轮点号时，给 `access-prepare` 增加 `ACCESS_PRIOR_MANIFEST="$prior/inputs/manifest.json"`。归档目录见[首轮归档核对](#首轮归档核对)。

### 公开计数的三个程序

下例复跑普通平面，取得 126 条样本。连同带真实近邻的矩阵共 3,060 条。可选球模型复跑另计 162 条。

**选择模型**

普通平面使用下面的设置。

```bash
model=plane
```

若单独复跑球模型，改用下列设置，再执行本节的准备步骤。

```bash
model=sphere
```

**准备逐字段候选**

设置候选目录和程序名。当前实现与候选应来自同一 PCL 提交，确认要比较的源码头与该提交一致。若公共接口仍是独立的增量补丁，检出后先在两个副本应用同一份接口补丁，再只对候选应用读法补丁。

```bash
candidate="$access_root/pcl-$model-fields"
```

```bash
program="bench_access_$model"
```

为该模型建立独立副本。

```bash
git clone --quiet --no-checkout "$pcl_src" "$candidate"
```

检出当前 PCL 的实际版本。

```bash
git -C "$candidate" checkout --quiet --detach "$(git -C "$pcl_src" rev-parse HEAD)"
```

检查[逐字段对照补丁](../perf/patch/README.md)能否应用。

```bash
git -C "$candidate" apply --check --whitespace=error-all \
  "$perf/patch/$model-indexed-fields.patch"
```

检查通过后，在候选副本应用补丁。

```bash
git -C "$candidate" apply "$perf/patch/$model-indexed-fields.patch"
```

**构建和验证**

先从当前 PCL 构建普通和现行 RVV 程序。

```bash
make access-build "${common[@]}" RUN_ID="$model-current" \
  ACCESS_PROGRAM="$program" BUILD_ROOT="$access_root/build/$model-current"
```

再从候选副本构建逐字段版本。Bash 的 `${model^^}` 将模型名转为大写，形成 `ACCESS_PLANE_FIELDS` 或 `ACCESS_SPHERE_FIELDS`。该参数标注测量方法，补丁决定实际读法。

```bash
make access-build "${common[@]}" RUN_ID="$model-fields" \
  PCL_SOURCE="$candidate" ACCESS_PROGRAM="$program" \
  "ACCESS_${model^^}_FIELDS=1" BUILD_ROOT="$access_root/build/$model-fields"
```

生成本模型的采样计划。

```bash
make access-plan "${common[@]}" ACCESS_KIND="$model" \
  ACCESS_PLAN="$access_root/$model-plan.json"
```

定位候选的 RVV 程序目录。

```bash
field_dir="$access_root/build/$model-fields/$topic/pcl/access/$program/rvv"
```

核对三个程序的实际依赖、计数、点号与读法指令。

```bash
make access-prepare "${common[@]}" RUN_ID="$model-check" \
  ACCESS_KIND="$model" ACCESS_PROGRAM="$program" \
  BUILD_ROOT="$access_root/build/$model-current" \
  ACCESS_PLAN="$access_root/$model-plan.json" \
  ACCESS_PREPARED="$access_root/$model.json" \
  ACCESS_FIELDS_SOURCE="$candidate" ACCESS_FIELDS_BINARY="$field_dir/$program"
```

### Jupiter 正式采集

同板任务应指向同一个锁文件。若在独立副本执行，改用共享工作台的锁文件绝对路径。

```bash
shared_lock="$PWD/build/jupiter-board-sampling.lock"
```

检查板型和绑定核心。

```bash
make check-board "${common[@]}"
```

设置矩阵各批共用的准备清单和采样锁。只预览某批命令时，在对应命令末尾加 `DRY_RUN=1`。

```bash
matrix_args=(ACCESS_PREPARED="$access_root/matrix.json" ACCESS_LOCK="$shared_lock")
```

采集直接顺序的九档主曲线和同轮交叉点。

```bash
make access-benchmark "${common[@]}" "${matrix_args[@]}" \
  ACCESS_PART=direct-small ACCESS_RUN="$runs/direct-small" RUN_ID=direct-small
```

采集大规模、交叉点及固定访问数对照。

```bash
make access-benchmark "${common[@]}" "${matrix_args[@]}" \
  ACCESS_PART=direct-large ACCESS_RUN="$runs/direct-large" RUN_ID=direct-large
```

采集四类多字段任务。

```bash
make access-benchmark "${common[@]}" "${matrix_args[@]}" \
  ACCESS_PART=multi ACCESS_RUN="$runs/multi" RUN_ID=multi
```

采集实际近邻回放。

```bash
make access-benchmark "${common[@]}" "${matrix_args[@]}" \
  ACCESS_PART=real ACCESS_RUN="$runs/real" RUN_ID=real
```

采集完整平面计数。

```bash
make access-benchmark "${common[@]}" ACCESS_LOCK="$shared_lock" \
  ACCESS_PREPARED="$access_root/plane.json" \
  ACCESS_PART=plane ACCESS_RUN="$runs/plane" RUN_ID=plane
```

仅在计划启用了 `indexed` 时，另采七型索引读取。

```bash
make access-benchmark "${common[@]}" "${matrix_args[@]}" \
  ACCESS_PART=indexed ACCESS_RUN="$runs/indexed" RUN_ID=indexed
```

仅在已准备球模型时，另采球模型公开计数。

```bash
make access-benchmark "${common[@]}" ACCESS_LOCK="$shared_lock" \
  ACCESS_PREPARED="$access_root/sphere.json" \
  ACCESS_PART=sphere-replay ACCESS_RUN="$runs/sphere" RUN_ID=sphere
```

每批使用新目录，保存 `context.json`、`board.log` 和 `sample.jsonl`。完成后还有 `summary.json` 与 `report.tsv`。保留准备清单及点号文件的原始路径。中断时另选目录和编号，重采对应整批，汇总时选完整的替代批次。

### 单批回看

复用[同一终端的目录和参数](#选择输入和输出目录)。单批检查按该批的 `part` 核对所有组、方法、轮号、点号文件和样本。复制记录时，可用 `ACCESS_REPORT_PREPARED` 指向相同准备清单的副本。

```bash
make access-report "${common[@]}" ACCESS_RUN="$runs/direct-small"
```

重绘该批图表，文件写入其 `plot/figures/paper/` 与 `plot/figures/detail/`。

```bash
make access-plot "${common[@]}" ACCESS_RUN="$runs/direct-small"
```

### 复测清单

[矩阵复测](../perf/config/matrix-repeat.json)与[平面复测](../perf/config/plane-repeat.json)分别选择 14 组和 3 组。矩阵清单含真实近邻。若另选条件，复制对应 JSON，保留原输入、字段布局和方法，令组名唯一，`part` 和 `category` 都取 `repeat`，各组单独设置规模、轮数和遍历次数。

以已验证的矩阵为父清单，生成复测准备文件。

```bash
make access-repeat-prepare "${common[@]}" \
  ACCESS_PARENT_PREPARED="$access_root/matrix.json" \
  ACCESS_REPEAT_PLAN="$perf/config/matrix-repeat.json" \
  ACCESS_PREPARED="$access_root/matrix-repeat.json"
```

采集矩阵复测。

```bash
make access-benchmark "${common[@]}" ACCESS_LOCK="$shared_lock" \
  ACCESS_PREPARED="$access_root/matrix-repeat.json" ACCESS_PART=repeat \
  ACCESS_RUN="$runs/matrix-repeat" RUN_ID=matrix-repeat
```

以完整平面计数为父清单，生成复测准备文件。

```bash
make access-repeat-prepare "${common[@]}" \
  ACCESS_PARENT_PREPARED="$access_root/plane.json" \
  ACCESS_REPEAT_PLAN="$perf/config/plane-repeat.json" \
  ACCESS_PREPARED="$access_root/plane-repeat.json"
```

采集平面复测。

```bash
make access-benchmark "${common[@]}" ACCESS_LOCK="$shared_lock" \
  ACCESS_PREPARED="$access_root/plane-repeat.json" ACCESS_PART=repeat \
  ACCESS_RUN="$runs/plane-repeat" RUN_ID=plane-repeat
```

单独复核 795 条矩阵复测时，使用这一个运行目录。

```bash
make access-report "${common[@]}" ACCESS_RUN="$runs/matrix-repeat"
```

### 完整联合复算

联合汇总要求选中清单的全部组。以下命令汇总带近邻的矩阵、平面及两种复测，并重绘主测图。先列出主测与附加批的目录。计划含 `indexed` 时追加 `$runs/indexed`。

```bash
main_runs="$runs/direct-small $runs/direct-large $runs/multi $runs/real $runs/plane"
```

指定两份复测准备清单。

```bash
repeat_plans="$access_root/matrix-repeat.json $access_root/plane-repeat.json"
```

核对全部样本并出图。共用参数已设 `PUBLISH_REPORT=0`。

```bash
make access-summary "${common[@]}" \
  ACCESS_MATRIX_PREPARED="$access_root/matrix.json" \
  ACCESS_PLANE_PREPARED="$access_root/plane.json" ACCESS_RUNS="$main_runs" \
  ACCESS_REPEAT_PREPARED="$repeat_plans" \
  ACCESS_REPEAT_RUNS="$runs/matrix-repeat $runs/plane-repeat" \
  ACCESS_SUMMARY_ROOT="$access_root/summary" ACCESS_PLOT=1
```

- 单独汇总矩阵时只选 `ACCESS_MATRIX_PREPARED` 和所有矩阵运行目录。单独复跑球模型时只选 `ACCESS_SPHERE_PREPARED` 和球模型运行目录。只汇总主测时省略两项复测参数。每种选择使用独立输出目录。
- 每个复测清单都要绑定选中的父清单。重复运行、重复组、缺组、缺轮或来源不一致会返回非零。所有检查通过后才写入结果。
- 主测及附加批结果在 `combined.json`、`validated-samples.jsonl` 和分类表。复测另存 `repeat.json`、`repeat-validated-samples.jsonl`、`repeat.tsv` 与 `repeat-cross.tsv`。本报告的矩阵和平面复测各 795、108 条，合计 903 条。
- 联合图保存在 `summary/figures/{paper,detail}/`，每幅有 PNG、SVG、PDF。时间和比值口径见[统计字段](../perf/report/access-study/README.md)。

### 首轮归档核对

已有首轮归档时，把 `prior` 设为包含 `inputs/manifest.json`、`runs/common/rvv-point-kernel/`、`sphere-runs/` 和原补测清单 `supplement-plan.json`、`supplement-gap-followup.json` 的目录。

```bash
make access-archive "${common[@]}" \
  ACCESS_PRIOR_STAGE="$prior" ACCESS_SUMMARY_ROOT="$access_root/archive"
```

结果包括三个 `prior-*.tsv` 和 `prior-archive-hashes.json`。失败尝试单列，数量按实际记录确定。新运行直接使用自己的准备清单和完整批次即可。

## 参考资料

[^test-input]: [三字段跨步加载用例的输入与断言](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_load3.cpp.md)

[^topic-makefile]: [主题 Makefile 的构建模式、用例清单和 `verify` 规则](../Makefile)

[^bench-guide]: [选点、读写方向和字段处理方式](../../../../doc/topic/common/rvv-point-kernel/tutorial.md#选点方式与字段读写)

[^board-make]: [板卡采集和离线报告的 Make 目标](../perf/mk/board.mk)

[^board-report]: [板卡工作流中的运行选择、产物与离线校验](../perf/util/workflow.py)

[^sampling-defaults]: [板卡采样的默认规模、轮数、计时与预热遍数](../perf/config/sampling.mk)

[^sampling-order]: [板卡采集器 `sample_plan()` 的逐轮顺序](../../../../util/lib/python/perf/board.py)
