# FPFH 加权测试

在工作台根目录运行 `make verify TOPIC=features/fpfh`，核对当前统一加权实现的直接加权行为。`TOPIC_VERSION=pcl` 直接复验已接入寄存器内累加实现的 PCL 源码，`TOPIC_VERSION=v1` 和 `TOPIC_VERSION=v2` 分别复验历史专用分流与逐邻居归约。使用 `TEST_FILTER` 时运行最后一个已启用模式中符合 GoogleTest 筛选的用例，筛选不到用例时目标失败。[完整命令](run-command.md#配置与完整验证)

## 用例来源与计数

`make list-tests TOPIC=features/fpfh` 列出来源文件。使用含六项原生加权测试的当前 PCL 源码，完整 `make verify` 的实际运行数如下。[源码选择](../Makefile)

| 版本 | 普通 C++ | 显式 RVV |
| --- | ---: | ---: |
| `v0` | 9 | — |
| `v1` | 9 | 10 |
| `v2`、`v3`、`pcl`（当前已接入） | 9 | 11 |

**两种模式共用的 PCL 用例**（`test/features/test_fpfh_weighting.cpp`）

- `FPFHWeighting.HandlesRemappedRowsAndZeroDistance` 按列表中的行号读取邻居直方图，跳过距离为零的第 0 行。33 个输出值与独立参考逐项比较，绝对差至多 `2e-4`。
- `FPFHWeighting.SupportsNonDefaultBinCounts` 输入三段各 7、5、9 箱，核对 21 个输出值，保留 PCL 原生用例每箱 `1e-5` 的绝对容差。原专用实现回退到普通公式，变长候选使用向量加权。
- `FPFHWeighting.VariableBinsTotal33` 检查 10/11/12，第二、第三段的起点分别为 10 和 21，同时覆盖乱序与重复行号。
- `FPFHWeighting.VariableBinsCrossVectorTail` 检查 17/33/19。在 256 位 VLEN、e32m2 下每批最多 16 箱，三段分别有尾批。中段仅在零距离行非零，有效段和为零。
- `FPFHWeighting.VariableBinsSingleAndEmpty` 检查三段各一箱、1/1/2 和 1/5/9 的混合宽度、空邻域与全部零距离。
- `FPFHWeighting.VariableBinsContributionRounding` 对 1024 个重复取行的邻居制造集中到单箱的贡献，核对 float 箱累加与逐贡献 double 段和的舍入顺序。

四项原生变长用例检查动态向量总长、每箱绝对容差 `1e-5`、精确零值以及预填非零输出的更新。原生参考使用 float 乘积和箱累加、double 段和及 double 归一系数。原有 33 箱与 21 箱用例的容差维持各自的 `2e-4` 与 `1e-5`。

**两种模式共用的工作台用例**

- `FPFHWeighting.MapsWeightedRowsIntoThreeSegments` 按 `9、1、4` 取行，第 1 行距离为零。第三段的参与行均为零，逐项核对手算的 33 个值。[手算用例](../test/src/case/test_weighted_bins.cpp)
- `FPFHWeighting.ClearsOutputWithoutContributingNeighbors` 传入空邻域及全部零距离，输出重置为 33 个零。[清零用例](../test/src/case/test_empty_neighbors.cpp)
- `FPFHWeighting.VariableBinsPreserveOrdinaryFallback` 检查直接加权中合法的不同矩阵行数及零列，并验证普通回退输出。独立参考先物化 float 乘积，分别求 double 段和及各 float 输出箱，再按 double 系数归一化。[回退用例](../test/src/case/test_variable_bins.cpp) · [普通公式参考](../include/weighting_reference.hpp)

**显式 RVV 专用用例**

- `FPFHWeightingRVV.RejectsIneligibleInputBeforeWriting` 在专用路径版本下直接调用 11/11/11 助手。箱数（包括 10/11/12）、行数、行号或距离长度不合要求时应返回 `false`，并保留 `[-7, -7]`。[检查返回值和写入](../test/src/case/test_rvv_guard.cpp)
- `FPFHWeightingRVV.AcceptsVariableBins` 直接检查两种统一实现接受 7/5/9、10/11/12、17/33/19、1/1/1、1/1/2、11/11/11，返回动态长度和各段内容。
- `FPFHWeightingRVV.VariableRejectsBeforeWriting` 对两种统一实现检查长度不匹配、不同矩阵行数、零列、越界与负行号等拒绝条件，断言输出仍保留原值。[变长助手用例](../test/src/case/test_variable_rvv.cpp)

两个拒绝用例直接调用有 `bool` 拒绝契约的助手。普通路径只在各矩阵共同可寻址的合法输入下验证。完整 `FPFHEstimation::compute()` 还包括邻居搜索、SPFH 生成和点云复制，其点型容量和 OMP 箱数的实际调用证据见[完整特征调用](../../../../doc/topic/features/fpfh/report.md#完整特征调用)。

## PCL 原生测试目标

将 `pcl_build` 设为启用了 `BUILD_global_tests`、`BUILD_tests_features` 和 `features` 模块的 PCL Release 构建目录，运行以下目标。`test_pfh_estimation` 需要同时启用 `io`，由 CTest 传入 `bun0.pcd`。交叉构建需配置 QEMU 及配套运行库。[PCL 构建与加载来源](../../../../doc/env/pcl/compilation.md#编译与加载来源检查)

```bash
cmake --build "$pcl_build" --target test_fpfh_weighting test_pfh_estimation
ctest --test-dir "$pcl_build/test/features" -R '^feature_(fpfh_weighting|pfh_estimation)$' --no-tests=error --output-on-failure -V
```

原生加权目标应执行六项测试，点云特征目标应执行五项测试，其中包括串行与 OMP FPFH 的两项类型测试。前者直接调用库内预实例化的加权公开入口，后者也检查完整特征计算。

## 按行为筛选

- 检查三段箱数为 7、5、9 的原生测试，RVV 驱动应通过 1 项。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=v3 TEST_FILTER=FPFHWeighting.SupportsNonDefaultBinCounts
```

- 检查五项变长行为，RVV 驱动应通过 5 项。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=v3 TEST_FILTER='FPFHWeighting.VariableBins*'
```

- 检查单项同总长 33 与跨向量尾部，分别通过 1 项。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=v3 TEST_FILTER=FPFHWeighting.VariableBinsTotal33
make verify TOPIC=features/fpfh TOPIC_VERSION=v3 TEST_FILTER=FPFHWeighting.VariableBinsCrossVectorTail
make verify TOPIC=features/fpfh TOPIC_VERSION=pcl TEST_FILTER=FPFHWeighting.VariableBinsSingleAndEmpty
make verify TOPIC=features/fpfh TOPIC_VERSION=pcl TEST_FILTER=FPFHWeighting.VariableBinsContributionRounding
make verify TOPIC=features/fpfh TOPIC_VERSION=pcl TEST_FILTER=FPFHWeighting.VariableBinsPreserveOrdinaryFallback
```

- 检查助手的接受与拒绝契约，专用实现的 RVV 驱动通过 1 项，统一实现的 RVV 驱动通过 2 项。

```bash
make verify TOPIC=features/fpfh TOPIC_VERSION=v1 TEST_FILTER='FPFHWeightingRVV.*'
make verify TOPIC=features/fpfh TOPIC_VERSION=v3 TEST_FILTER='FPFHWeightingRVV.*'
```

- 只跑普通基线时，使用 `TOPIC_VERSION=v0` 和相同的行为筛选。

- 从固定历史普通基线 `9b98b6ec1` 复跑时，源树只有最初两项原生加权用例。该源树的完整普通、专用 RVV、统一 RVV 驱动分别执行 5、6、7 项，以当前 PCL 源码复跑各历史补丁可以同时核对新接入的四项原生用例。[从同一基线复验](run-command.md#从同一基线复验)

完整运行按模式写入 `log/topic/features/fpfh/<run_id>/<version>/verify-<mode>-weighting.log`。筛选运行写入 `verify-<mode>-selection.log`，日志中列出实际用例名和通过数，工作台回退用例输出逐箱最大误差。
