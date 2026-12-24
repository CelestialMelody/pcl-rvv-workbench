# 普通平面计数运行命令

从工作台根目录运行。主题只调用 `SampleConsensusModelPlane<PointT>::countWithinDistance(const Eigen::VectorXf&, double) const`，默认 V3。当前 PCL 源码已接入该补丁，候选头文件在独立构建副本中复验。[配置](../../../../../doc/config/topic-build.md)

## 正确性及构建来源

```bash
make check-config TOPIC=sample_consensus/plane/count-within-distance
make verify TOPIC=sample_consensus/plane/count-within-distance
```

- 普通侧关闭 `__RVV10__`，保留编译器自动向量化；RVV 侧开启该宏并读选定补丁的头文件。两侧使用相同的 `-O3 -DNDEBUG`、目标 ISA 和 Eigen 选项，通过 `PCL_NO_PRECOMPILE` 在驱动内实例化模板。V0 从已接入的两份头文件恢复普通源码副本，V1–V3 从恢复的基线复跑各自补丁。
- 当前两种模式均运行 16 项测试。[单项测试与判定依据](test-command.md)
- 对应 RVV 对象的 `.o.d` 指向独立 `build/topic/sample_consensus/plane/count-within-distance/v3/pcl-overlay/`。普通侧读取现行 PCL 文件。核对 `.o.command` 取得实际编译参数。

V1 用扩宽后的距离比较原 double 阈值，并按 XYZ 先累加的次序求点积。以下两个用例应在两侧都通过。

```bash
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v1 \
  TEST_FILTER=PlaneCount.DoubleThreshold:PlaneCount.DotOrder
```

诊断关闭乘加融合的编译配置。在该配置下，选择相同的候选计算和浮点边界诊断用例，测试程序给出差异数量及其离阈值的距离。

```bash
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 \
  BUILD_ROOT=build/plane-count-contract-off \
  CXXFLAGS='-O3 -fPIC -fno-strict-aliasing -std=c++17 -DNDEBUG -ffp-contract=off'
```

两侧各通过 16 项，贴近舍入边界的可解释差异在测试中统计。正式性能按目标 Release 默认融合设置采集。

### 直接复验已接入源码及原生测试

```bash
make verify TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=pcl
make perf-check perf-asm TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=pcl BENCH=identity
```

`pcl` 读取实际当前 PCL 源码，计数模板由工作台程序实例化。以匹配当前源码的安装验证时，通过 `PCL_INSTALL` 指定该安装。生产原生测试使用与实际预编译库相同的 CMake 构建配置。启用 `BUILD_global_tests` 和 `BUILD_tests_sample_consensus`，并启用 sample_consensus 与 IO 模块后，从选定的实际 PCL 构建目录运行：

```bash
cmake --build "$pcl_build" --target test_sample_consensus_plane_models
ctest --test-dir "$pcl_build/test/sample_consensus" -R '^sample_consensus_plane_models$' --no-tests=error
```

其中 `pcl_build` 指已配置目录。原生用例包括接入的严格 double 阈值与重复索引计数测试。正常配置下本目标运行 18 项，[两个新增原生用例的单项命令](test-command.md#pcl-原生用例)各运行一项。

接入后的预编译库补测采用两份独立 PCL Release 安装，分别来自接入前源码和直接接入后的源码。两份库的 RVV 编译选项一致，接入前的普通平面公开计数本身仍采用普通 C++。用本主题 `perf/src/bench_plane_count.cpp`、相应 `PLANE_BENCH` 和各自安装的头文件编译性能程序，保持本主题的优化等级、ISA 和 Eigen 设置，省去 `PCL_NO_PRECOMPILE`，链接对应的 `libpcl_sample_consensus` 与 `libpcl_common`。由动态符号表确认公开计数的新旧模板实例由共享库提供；用 `LD_LIBRARY_PATH` 指向各自安装，执行 `--check` 并查看 `LD_DEBUG=libs` 的实际加载位置。板端的两份程序分别加载自己的库，沿用相同的配对、预热和计时边界。[构建安装 PCL](../../../../../doc/env/pcl/rvv.md) · [编译与加载来源检查](../../../../../doc/env/pcl/compilation.md#编译与加载来源检查) · [接入后的预编译库结果](../../../../../doc/topic/sample_consensus/plane/count-within-distance/report.md#接入后预编译库复验)

## 计数负载与指令核对

`BENCH` 选择输入。每条原始样本的 `points` 为索引列表长度，重复索引照常计入公开函数。

| `BENCH` | 点型 | 云大小 | 索引或几何设置 |
| --- | --- | ---: | --- |
| `identity` | PointXYZI | n | 恒等索引，斜平面 |
| `ordered-subset` | PointXYZI | 2n | 递增、每隔一个点取一次的奇数索引 `[1,3,5,…]` |
| `shuffled-subset` | PointXYZI | 2n | 打乱奇数点号，每隔 17 项重复前项 |
| `boundary-mixed` | PointXYZI | n | 恒等，轴向平面，每 16 项有一个 0.125 的临界残差 |
| `axis-identity` | PointXYZ | n | sin/cos 合成点云，恒等索引，轴向平面 |
| `axis-adjacent-swap` | PointXYZ | n | 同一轴向点云，每四项交换前两项 |

前三组使用 `(0.6f, 0.64f, 0.48f, -0.125f)` 平面系数和 0.03 的 double 阈值。临界混合任务使用 `(0,0,1,0)`，阈值为 0.125 的右侧相邻 double。最后两组取 `t=(i%4096)/4096.0f`、`(sin(17t),cos(11t),0.12 sin(31t))`，平面 `(0,0,1,0)`，阈值 0.05。它们用于核对相同点型和工作负载下的计数收益。

```bash
make perf-check perf-asm TOPIC=sample_consensus/plane/count-within-distance \
  TOPIC_VERSION=v3 BENCH=axis-adjacent-swap
```

各模式的 `--check` 检查 1、15、16、17、65 和 8192 项的已知期望计数。`perf-asm` 从最终 ELF 的计数函数里核对实测向量加载、计算、比较与掩码计数。恒等输入的跨步读取与其他索引的分段/逐字段读取都保留动态尾批。

## 实板采样及离线复算

从工作台根目录运行。先按本机设置完成 SSH 认证，使用共享 Jupiter 采样锁，确认板端空闲。计时从公开虚函数调用开始，到内点数返回结束，包括模型校验、索引读取、距离计算和归约。点云、索引、模型、预热与正确性核对均在计时外。

```bash
flock build/jupiter-board-sampling.lock make check-board \
  TOPIC=sample_consensus/plane/count-within-distance
flock build/jupiter-board-sampling.lock make board-benchmark \
  TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 BENCH=identity
```

默认使用 11 个规模（8、15、16、17、64、256、1024、8192、65536、262144、1,000,000），每档 6 轮、5 次预热、30 次计时调用。比较旧轴向负载的定点条件时设置 65,536 项与 200 次计时。

```bash
flock build/jupiter-board-sampling.lock make board-benchmark \
  TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 \
  BENCH=axis-identity BOARD_SIZES=65536 BOARD_ROUNDS=5 BOARD_ITERATIONS=200 BOARD_WARMUP=5
```

`axis-adjacent-swap` 使用同样条件独立采集。其他候选通过 `TOPIC_VERSION=v1|v2|v3` 和相应输入复跑已验证的任务。V1 的严格阈值和抵消反例继续作为回归检查。

```bash
make print-run-id TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 BENCH=identity
make report-detail TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 BENCH=identity RUN_ID="<run_id>"
make plot TOPIC=sample_consensus/plane/count-within-distance TOPIC_VERSION=v3 BENCH=identity RUN_ID="<run_id>" PUBLISH_REPORT=0
```

将 `<run_id>` 换为实际运行编号。主机从 `log/topic/sample_consensus/plane/count-within-distance/versions/<version>/<BENCH>/<run_id>/board/` 的 `sample.jsonl` 复算统计。`context.json` 中 `status=complete` 表示成功完成采集。修正后的 V1 单独使用 `versions/v1-wide/<BENCH>/`。旧 V1 的数据只描述从 d 累加和就近转换阈值的历史版本。选择正式主批时才发布图和脱敏摘要，定点诊断和其他候选可以用 `PUBLISH_REPORT=0` 独立重绘。[报告](../../../../../doc/topic/sample_consensus/plane/count-within-distance/report.md) · [原始样本字段](../../../../../doc/output/perf.md)

## 修改展示配置

- [展示代码](../perf/util/workflow.py)在采集前和每次 `make report`、`make report-detail` 时读取[报告文案](../perf/config/report.toml)。重印保留采集时的 `report.txt`。[报告字段](../../../../../doc/config/benchmark-report.md)
- 选用同一批记录执行 `make plot PUBLISH_REPORT=0`，程序读取[绘图配置](../perf/config/plot.toml)并替换本机 `board/plot/` 下的同名图。改图例可比较两版 SVG。改时间单位还要检查点值和观测区间。[绘图字段](../../../../../doc/config/benchmark-plot.md)
