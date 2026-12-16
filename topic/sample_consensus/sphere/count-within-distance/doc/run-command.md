# 运行球模型内点计数主题

- 在工作台根目录运行本页命令。
- 构建使用 RISC-V 交叉工具链、QEMU（指令集模拟器）、当前 PCL 源码及其支撑安装。
- 首次运行前按[工作台配置](../../../../../README.md#配置与预览)核对工具和依赖位置。
- 默认实现在公开计数入口核对点型和字节偏移范围，再选择普通计数或显式 RISC-V 向量扩展（RVV）计数。[补丁清单](../patch/README.md)

## 配置与验证

- 用 `make help` 查看主题目标。
- 配置检查成功时显示 `[OK] config`。
- 使用含两项新增原生测试的 PCL 源码时，默认验证在普通模式运行 14 项，显式 RVV 模式运行 15 项。[单项测试](test-command.md)
- 两种模式通过后显示 `[PASS] verify`。

```bash
sphere_topic=sample_consensus/sphere/count-within-distance
make help TOPIC="$sphere_topic"
make check-config TOPIC="$sphere_topic"
make verify TOPIC="$sphere_topic"
```

## 直接复验 PCL 源码

- 将 `PCL_SOURCE` 指向已接入球模型 RVV 计数的源码树。
- `TOPIC_VERSION=pcl` 让普通与向量两侧直接读取这棵源码树的球模型头文件。
- 两侧由测试程序实例化模板，分别用 `-U__RVV10__` 和 `-D__RVV10__` 选择计数路径。
- `verify` 应通过普通模式 14 项和 RVV 模式 15 项。
- RVV 多出的一项直接对比临界点的普通计数与公开计数。[原生用例](test-command.md#原生调用与计数)
- 再用 `perf-asm` 确认最终程序中 `PointXYZ` 使用索引分段加载。
- 若提示缺少 `vluxseg3ei32.v`，先核对 `PCL_SOURCE` 是否包含当前球模型的分段读法。

```bash
sphere_topic=sample_consensus/sphere/count-within-distance
make check-config TOPIC="$sphere_topic" TOPIC_VERSION=pcl
make verify TOPIC="$sphere_topic" TOPIC_VERSION=pcl
make perf-check TOPIC="$sphere_topic" TOPIC_VERSION=pcl
make perf-asm TOPIC="$sphere_topic" TOPIC_VERSION=pcl
```

- 使用预实例化版本时，需从接入后的源码[重建并安装 sample_consensus 模块](../../../../../doc/env/pcl/compilation.md#更新-pcl-模块库)。
- 调用方从安装头读取声明后，按[编译与加载来源检查](../../../../../doc/env/pcl/compilation.md#编译与加载来源检查)确认实际加载的共享库与符号绑定。

## 核对构建来源

- 默认实现按索引分段读取相邻 XYZ，有间隔时逐字段读。
- 两种读法都用双精度计算界限，按 z、y、x 的顺序累加平方项。
- 单独运行普通 C++ 基线时指定 `TOPIC_VERSION=v0`。
- 两项已注册坐标的自定义点型回退用例可用默认实现和普通基线复跑。[单项测试](test-command.md#索引和回退)
- 复现提前将阈值转为单精度的路径时指定 `TOPIC_VERSION=v1`。[^build]
- 复现加入入口检查前的双精度界限实现时指定 `TOPIC_VERSION=v2`。[^build]
- 上述两种历史补丁在普通和显式 RVV 模式下各运行 12 项。
- 复现曾在零阈值和正阈值多计一点的累加顺序时，指定 `TOPIC_VERSION=v3`。[边界用例](test-command.md#阈值和计算次序)
- 检查点型并按 x、y、z 累加时，两种模式各运行 14 项。改为按 z、y、x 累加后，默认加入 RVV 临界点回归测试。
- 两种构建模式采用相同的优化级别和目标指令集。
- 普通模式允许编译器自动向量化。

```bash
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v0
```

- `perf-check` 用 QEMU 检查六种索引规模的公开计数。
- 8192 个索引的工作负载应返回 1660 个内点。

```bash
make perf-check TOPIC="$sphere_topic"
```

- `perf-asm` 检查最终测量程序的反汇编。
- 默认实现的公开入口含点云大小分支。
- 对 `PointXYZ`，当前实现使用一条 `vluxseg3ei32.v` 读取 XYZ。
- 逐字段读取并按 z、y、x 累加时（`TOPIC_VERSION=v4`），应看到三条 `vluxei32.v`。
- 两者都要检查索引加载、球壳上下界比较、`vmand.mm` 和 `vcpop.m`。

```bash
make perf-asm TOPIC="$sphere_topic"
```

- 从 `build/topic/<TOPIC>/<版本>/perf/count/<模式>/obj/bench_sphere_count.o.d` 查看实际头文件依赖。
- 从相邻的 `.o.command` 查看编译参数。
- 普通模式的球模型头文件来自 `PCL_SOURCE`。
- 选择补丁版本时，显式 RVV 模式的两个球模型头文件来自本次构建的 `pcl-overlay`。[^build]
- 选择 `pcl` 时，两个模式的球模型依赖均应来自 `PCL_SOURCE`。
- 反汇编日志位于 Make 输出所指向的 `log/topic/<TOPIC>/<run_id>/<版本>/perf/count/`。

## 从已应用补丁的副本复跑

- `PCL_SOURCE` 可以使用已接入优化的 PCL 工作树或已应用相同补丁的隔离副本。
- `TOPIC_ADOPTED_PATCH_VERSION` 默认识别按布局选择读法的补丁（`v5`）。[^build]
- 若源码逐字段读取并按 z、y、x 累加，设 `TOPIC_ADOPTED_PATCH_VERSION=v4`。
- 若副本检查点型并按 x、y、z 累加，设 `TOPIC_ADOPTED_PATCH_VERSION=v3`。
- 工作台先在构建副本反向应用已含补丁，再应用 `TOPIC_VERSION` 所选补丁。[^overlay]
- 用以下命令分别复跑逐字段读取和按布局选择读法的实现。

```bash
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v4
make perf-asm TOPIC="$sphere_topic" TOPIC_VERSION=v4
make verify TOPIC="$sphere_topic" TOPIC_VERSION=v5
make perf-asm TOPIC="$sphere_topic" TOPIC_VERSION=v5
```

## 比较取点方式

- [取点对照](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#附录-取点方式逐档对照)中，两种实现均按 z、y、x 累加，区别在于始终逐字段读取还是按点内坐标间隔选择读法。
- 用上面的 `perf-asm` 命令分别核对两份程序的加载指令。
- 两种版本共用[计数程序](../perf/src/bench_sphere_count.cpp)的点云、球参数、参考值和计时范围。
- 程序默认每四个索引交换前两个。
- 重做递增对照时，在隔离的测量副本中保留 `make_indices()` 的 `std::iota` 结果，去掉换位循环。
- 重做乱序对照时，改为对递增数组使用种子 12345 的 `std::mt19937` 调用 `std::shuffle`。
- 原对照用独立的三程序采样，按普通、逐字段、分段三种方法逐轮轮换首位，每档 9 轮，每条样本预热 5 次、计时 32 次。
- 复算同轮提升时，先用逐字段总耗时除以同一轮分段总耗时，再取九轮中位数。
- 下面的常规板卡命令每批对比普通计数和一种 RVV 实现，分开采集的两批无法用于同轮比较。

## 采集板卡样本

- 实板采集需要可用的 SSH（远程登录）与目标板卡配置。
- 先用 `make check-board` 确认目标板卡。
- 多主题共用一块板卡时逐批计时。

```bash
make check-board TOPIC="$sphere_topic" TOPIC_VERSION=pcl
make board-benchmark TOPIC="$sphere_topic" TOPIC_VERSION=pcl BOARD_ITERATIONS=200
```

- 上面的命令复现[报告](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#实验设置)所用的 11 个规模，每档 6 轮。
- 每个规模和轮次各采一条普通 C++ 样本和一条显式 RVV 样本。
- 报告每条样本先预热 5 次，再计时 200 次公开调用。
- 省略 `BOARD_ITERATIONS=200` 时，每条样本默认计时 30 次。
- 可用 `BOARD_SIZES`、`BOARD_ROUNDS`、`BOARD_ITERATIONS` 和 `BOARD_WARMUP` 覆盖采样默认值。[^sampling]
- `points` 表示一次调用传入的索引数，每个索引访问一个 `PointXYZ`。
- 每四项交换前一对索引，在按索引取数时保留局部性。
- `inliers` 保存实际内点数。
- `expected_inliers` 保存双精度径向距离得到的参考内点数。
- 采样逐条核对两种内点数，并检查同一规模的配对计数一致。[^format]
- 计时覆盖已准备好模型的公开调用，包括模型检查、分流、索引循环和返回计数。
- 点云生成、索引设置、预热与参考计算在计时区间外。

## 回看与重绘

- 用指定版本和对应的 `RUN_ID` 选择板卡记录。
- 省略编号时，`print-run-id` 返回该版本最近一次板卡尝试的编号。
- 报告主批直接编译 PCL 源码中的球模型计数。
- 简报的 `implementation` 行应显示 `RVV, PCL segmented XYZ`，`sampling` 行应显示 `200 timed`。[实板逐档结果](../../../../../doc/topic/sample_consensus/sphere/count-within-distance/report.md#附录-实板逐档结果)

```bash
sphere_run=$(make --no-print-directory print-run-id TOPIC="$sphere_topic" TOPIC_VERSION=pcl)
make print-run-dir TOPIC="$sphere_topic" TOPIC_VERSION=pcl RUN_ID="$sphere_run"
```

```bash
make report TOPIC="$sphere_topic" TOPIC_VERSION=pcl RUN_ID="$sphere_run"
```

```bash
make report-detail TOPIC="$sphere_topic" TOPIC_VERSION=pcl RUN_ID="$sphere_run"
```

```bash
make plot TOPIC="$sphere_topic" TOPIC_VERSION=pcl RUN_ID="$sphere_run"
```

- `make plot` 从指定批次的原始样本复算后重绘。
- 直接编译 PCL 或使用按布局读取的默认补丁时，`make plot` 默认导出公开简报和论文版 SVG。[^publication]
- 回看其他批次时，在 `make plot` 后加 `PUBLISH_REPORT=0` 将重绘结果保存在批次目录内。[^publication]
- 批次文件位于 `log/topic/<TOPIC>/<版本>/<run_id>/board/`。
- 提前将阈值转为单精度的历史批次路径省略版本目录。
- `sample.jsonl` 保存原始样本。
- `context.json` 保存采集状态与构建归属。
- 新批次的 `build.xyz_load` 记录 `PointXYZ` 的实际取点指令。
- `summary.json` 保存配对统计。
- `report.txt` 保存完整终端报告。
- 重绘产物保存在所选批次的 `plot/`。
- 回看旧批次时，在相应命令中指定[补丁版本](../patch/README.md)和对应批次编号。

## 参考资料

[^build]: [球模型计数补丁](../patch/README.md)
[^overlay]: [补丁副本的正反向检查](../../../../../doc/workflow/pcl-patch.md#基线补丁的正反向检查)
[^sampling]: [采样默认值](../perf/config/sampling.mk)
[^format]: [性能记录字段与配对汇总](../../../../../doc/output/perf.md)
[^publication]: [发布板卡证据](../../../../../doc/output/perf.md#发布板卡证据)
