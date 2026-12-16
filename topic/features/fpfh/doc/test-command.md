# FPFH 加权合成单项测试

- 从工作台根目录执行。`make verify TOPIC=features/fpfh` 默认构建并运行两种模式。传入 `TEST_FILTER` 时运行 RVV 驱动中符合 GoogleTest 筛选的用例，筛选不到用例时目标失败。[完整命令](run-command.md#配置与完整验证)

## 用例来源与计数

- `make list-tests TOPIC=features/fpfh` 列出来源文件。`make verify` 按注册用例计数，普通 C++ 运行 4 项，显式 RVV 运行 5 项。[源码选择](../Makefile)

**两种模式共用的 PCL 用例**

- 选定 PCL 源码中的 `test/features/test_fpfh_weighting.cpp` 注册以下两项。
  - `FPFHWeighting.HandlesRemappedRowsAndZeroDistance` 按列表中的行号读取各邻居的直方图，例如先读第 12 行，再读第 4 行。距离为 0 的第 0 行跳过。33 个输出值与单独计算的参考值逐项比较，绝对差至多 `2e-4`。
  - `FPFHWeighting.SupportsNonDefaultBinCounts` 输入三组分别有 7、5、9 个箱的直方图。向量函数只支持三组各 11 箱，公开入口改用普通实现。21 个输出值与参考值的绝对差均须在 `1e-5` 内。

**两种模式共用的工作台用例**

- `FPFHWeighting.MapsWeightedRowsIntoThreeSegments` 按 `9、1、4` 取行，第 1 行虽有非零箱，因距离为 0 而跳过。参与计算的行在第三组都贡献零，所以该组各箱应全为零。测试逐项核对手算的 33 个值。[三组箱值的手算用例](../test/src/case/test_weighted_bins.cpp)
- `FPFHWeighting.ClearsOutputWithoutContributingNeighbors` 分别传入空的邻居列表和距离全部为 0 的列表。输出原先含旧值，两次都应被重置为 33 个零。[没有邻居贡献时的用例](../test/src/case/test_empty_neighbors.cpp)

**显式 RVV 专用用例**

- `FPFHWeightingRVV.RejectsIneligibleInputBeforeWriting` 直接调用 33 箱向量函数。分别传入行号和距离数量不等、箱数不合要求、矩阵行数不一致或行号越界的输入。每次都应返回 `false`，并把输出保留为事先填好的 `[-7, -7]`。[检查返回值和写入行为的用例](../test/src/case/test_rvv_guard.cpp)

- 上述用例检查怎样合并邻居直方图，以及何时使用向量计算。完整的 `FPFHEstimation::compute()` 还包括邻居搜索、SPFH 生成和点云输出。[调用关系](../../../../doc/topic/features/fpfh/tutorial.md#生产入口接收矩阵行号)

## 按行为筛选

- 检查每组输出箱是否放在正确的位置。

```bash
make verify TOPIC=features/fpfh TEST_FILTER=FPFHWeighting.MapsWeightedRowsIntoThreeSegments
```

- 检查三组箱数为 7、5、9 时的普通计算结果。

```bash
make verify TOPIC=features/fpfh TEST_FILTER=FPFHWeighting.SupportsNonDefaultBinCounts
```

- 检查向量函数拒绝输入时是否保留原输出。

```bash
make verify TOPIC=features/fpfh TEST_FILTER='FPFHWeightingRVV.*'
```

- 查 `log/topic/features/fpfh/<run_id>/<version>/verify-rvv-selection.log` 的用例名、断言和通过数。
- 单独复跑普通基线时，筛选结果写入 `verify-compiler-auto-vec-selection.log`。
- 完整运行按模式写 `verify-<mode>-weighting.log`。
