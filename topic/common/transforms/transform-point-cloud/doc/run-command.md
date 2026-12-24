# 运行整云矩阵变换

从工作台根目录执行下列命令。

- 默认实现直接读写每个点内对齐的 `float data[4]`，先合并旋转项再加平移，最后一次写回 XYZ 和齐次分量。[补丁及版本](../patch/README.md)
- 构建使用当前 PCL 源码、RISC-V 支撑安装和交叉工具链。[构建配置](../../../../../doc/config/topic-build.md)
- RVV 模式使用主题补丁生成的头文件副本。[逐文件说明](../../../../../doc/mirror/topic/common/transforms/transform-point-cloud/README.md)
- QEMU（指令集模拟器）用于验证正确性和性能程序的输出。
- 正式计时在配置的实板上运行。

## 检查配置和运行测试

```bash
topic=common/transforms/transform-point-cloud
make help TOPIC="$topic"
make check-config TOPIC="$topic"
make list-tests TOPIC="$topic"
make verify TOPIC="$topic"
```

- `help` 显示 `TOPIC_VERSION=v6`。
- 使用已接入两项原生回归的 PCL 源码时，默认 `verify` 在普通和 RVV 两种模式各通过 20 项。[单项测试](test-command.md)
- 紧凑点型只检查空云实例化，带前置标签和独立同名成员的对齐点型检查实际写回。[坐标区与对齐](test-command.md#坐标区与对齐)
- 旋转抵消用例覆盖 15、16、17 点的异地和原地调用。[旋转抵消与有限性](test-command.md#旋转抵消与有限性)
- 编译与 QEMU 日志在 `log/topic/<TOPIC>/<run_id>/v6/`。
- 源码依赖和编译命令随对象保存。

### 按实现行为选择复跑命令

- 只运行普通循环的 18 项测试时，指定 `TOPIC_VERSION=v0`。

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=v0
```

- [仅写 XYZ 的实现](../patch/README.md)在两种模式下各运行 12 项常规测试。

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=v1
```

- 第四分量差异可用同一个专项断言复现。[第四分量兼容性](test-command.md#第四分量兼容性)

- [补写齐次分量的实现](../patch/README.md)仍在旋转项求和前加平移，两种模式各运行 13 项常规测试。

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=v2
```

- 两个旋转抵消用例可以复现提前加平移导致的小平移丢失和中间值溢出。[旋转抵消与有限性](test-command.md#旋转抵消与有限性)

- 复跑先合并旋转项、再加平移的实现时，两种模式各运行 15 项。

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=v3
```

- 未检查坐标区布局的实现遇到未对齐字段时会触发编译断言，因此常规构建排除布局测试文件。
- 复跑先检查布局、再分别写回 XYZ 和齐次分量的实现时，两种模式各运行 18 项。

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=v4
```

- 按 XYZ 成员偏移读取的实现要求 XYZ 与坐标数组共用存储，独立存储时走普通路径。两种模式各运行 18 项。

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=v5
```

## 使用接入副本复跑

- 直接读取 `data` 数组的实现可从两处构建。默认使用补丁副本，指定 `TOPIC_VERSION=pcl` 时直接编译 PCL 源码。
- 两种入口都从 `PCL_SOURCE` 读取原生测试。所选源码含两项新增回归时，普通和 RVV 两侧各执行 20 项。[逐项验证](test-command.md#整云变换原生回归)
- 若使用早期源码，应检查测试日志中的实际名称。GoogleTest 组合筛选匹配到其他用例时，缺少某项测试也可能返回成功。
- 工作台已配置所需 PCL 源码时，直接运行以下命令。另选源码时给每条命令传入相同的 `PCL_SOURCE`。

```bash
topic=common/transforms/transform-point-cloud
make verify TOPIC="$topic" TOPIC_VERSION=pcl
for bench in copy-all coordinates-only in-place; do
  make perf-check perf-asm TOPIC="$topic" TOPIC_VERSION=pcl BENCH="$bench" || break
done
```

- 直接编译时核对对象依赖中的 `pcl/common/impl/transforms.hpp` 来自所选 PCL 源码。默认补丁模式的 RVV 对象应读取 `pcl-overlay/` 中的副本。

- 复跑候选补丁时，`TOPIC_ADOPTED_PATCH_VERSION` 标识所选 PCL 源码里已应用的补丁。
- 构建在头文件副本中反向应用该补丁，再应用所选候选。[基线补丁检查](../../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md#基线补丁的正反向检查)

```bash
topic=common/transforms/transform-point-cloud
pcl_source=/path/to/pcl-with-transform
make verify TOPIC="$topic" TOPIC_VERSION=v4 TOPIC_ADOPTED_PATCH_VERSION=v6 \
  PCL_SOURCE="$pcl_source" BUILD_ROOT=build/topic-adopted
```

## 检查性能程序

- 三项任务使用同样生成的稠密 `PointXYZ`。
- 性能程序在计时前为输出建立容量。
- 每项任务的普通侧和 RVV 侧使用相同输入和计时边界。
- `copy-all` 计时覆盖 `copy_all_fields=true` 的异地复制和变换。
- `coordinates-only` 计时覆盖 `copy_all_fields=false` 的输出尺寸调整和变换。
- `in-place` 计时覆盖恢复工作云的赋值和随后执行的原地变换。[性能程序](../perf/src/bench_transform.cpp)

```bash
topic=common/transforms/transform-point-cloud
for bench in copy-all coordinates-only in-place; do
  make perf-check TOPIC="$topic" BENCH="$bench" || break
  make perf-asm TOPIC="$topic" BENCH="$bench" || break
done
```

- `perf-check` 检查每种模式的 8 档输出并打印坐标最大绝对误差。
- `perf-asm` 保存公开入口和实际实例化热点的反汇编。
- 板卡构建保存两种模式的编译命令、依赖记录和链接命令。

### 核对独立坐标区是否使用向量指令

- 默认计时程序使用 `PointXYZ`，其中 XYZ 与坐标数组共用存储。
- `CoordinateStorage` 同时实例化带前置标签的点型和坐标分开存放的点型。
- 按 XYZ 成员偏移读取（`v5`）和直接读取 `data` 数组（`v6`）都能通过数值断言。要区分实际路径，需查看独立坐标区点型的向量访存指令。
- 在工作台根目录运行以下命令，使用与交叉编译器配套的 `objdump`。

```bash
topic=common/transforms/transform-point-cloud
for version in v5 v6; do
  make verify TOPIC="$topic" TOPIC_VERSION="$version" BUILD_ROOT=build/data-check \
    TEST_FILTER=TransformPointCloud.CoordinateStorage || break
  object="build/data-check/$topic/$version/rvv/obj/test_coordinate_storage.o"
  riscv64-unknown-linux-gnu-objdump -d -C "$object" |
    awk '/^[[:xdigit:]]+ <[^.]/ {name=$0} /vlsseg3e32|vssseg4e32/ {print name, $0}'
done
```

- 在本次 GCC 构建中，按 XYZ 成员偏移读取时，只有 `OffsetCoordinates` 出现这组指令。直接读取 `data` 数组时，`SeparateCoordinates` 也出现这组指令。
- 若编译器内联了调用，请同时核对外层函数的类型和循环，避免把其他点型的指令算进来。[复核数据](../../../../../doc/topic/common/transforms/transform-point-cloud/report.md#直接读取-data-数组对哪些点型有收益)

## 采集实板批次

- 在 `config/local.mk` 设置板卡连接和核号。[本机配置](../../../../../doc/config/topic-build.md#板卡采样参数)
- 默认采集 12 个点数档位，每档运行 6 个配对轮。[本主题采样档位](../perf/config/sampling.mk)
- 每条样本预热 3 次。
- 每条样本计时 20 次调用。
- 可在命令行覆盖 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_ITERATIONS` 和 `BOARD_WARMUP`。
- 同一块板卡上的任务按顺序运行。

```bash
topic=common/transforms/transform-point-cloud
if make check-board TOPIC="$topic"; then
  for bench in copy-all coordinates-only in-place; do
    make board-benchmark TOPIC="$topic" BENCH="$bench" || break
  done
fi
```

## 查报告和重绘

- 用相同的版本、任务和 `RUN_ID` 定位一批数据。
- `print-run-id` 省略编号时查找所选版本和任务的最近一次尝试。
- 默认版本的批次保存在 `log/topic/<TOPIC>/v6/<run_id>/board/`。
- 批次目录保存原始样本、采样条件、汇总、采集时报告和构建证据。[结果格式](../../../../../doc/output/perf.md)
- 以下命令用 `copy-all` 为例。
- 查看其他任务时，将 `BENCH` 换成 `coordinates-only` 或 `in-place`。

```bash
topic=common/transforms/transform-point-cloud
bench=copy-all
run_id=$(make print-run-id TOPIC="$topic" BENCH="$bench")
make print-run-dir TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
make report-detail TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
make plot TOPIC="$topic" BENCH="$bench" RUN_ID="$run_id"
```

- `report`、`report-detail` 和 `plot` 均从 `sample.jsonl` 复算。
- `plot` 将论文版和详版写入批次的 `plot/`。
- 默认版本的 `plot` 也会导出正文引用的论文版 SVG 和同批脱敏简报。[成果报告及附件](../../../../../doc/topic/common/transforms/transform-point-cloud/report.md)
- 仅需批次内的图时，传入 `PUBLISH_REPORT=0`。
- 左图将 15、16、17、33 点等间距排开。
- 右图按实际规模绘制到一百万点。
- 两侧共用纵轴，并重复显示 33 点。

### 回看早期批次

- 查看按 XYZ 成员偏移读取、合并写回四个分量的批次时，加入 `TOPIC_VERSION=v5`。

- 查看先合并旋转项再加平移、分开写回的批次时，加入 `TOPIC_VERSION=v3`。
- 这些批次保存在 `log/topic/<TOPIC>/v3/<run_id>/board/`。

- 查看提前加平移、单独写入齐次分量的批次时，加入 `TOPIC_VERSION=v2`。
- 这些批次保存在 `log/topic/<TOPIC>/v2/<run_id>/board/`。
- 查看仅写 XYZ 的批次时，加入 `TOPIC_VERSION=v1`。
- 仅写 XYZ 的批次保存在 `log/topic/<TOPIC>/<run_id>/board/`。
- 重绘结果写入所选批次的 `plot/`。

## 修改展示配置

- [展示代码](../perf/util/workflow.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../../doc/config/benchmark-plot.md)
