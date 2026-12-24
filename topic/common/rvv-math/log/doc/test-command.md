# 按行为验证 log

在工作台根目录完成[环境配置](run-command.md)。数组实验与寄存器补丁分开运行。四个本地 GoogleTest 均可在两种模式执行。以下每条只在 rvv 模式运行一项，应通过一项。改为 TEST_MODE=compiler-auto-vec 可单独检查标准路径。不指定筛选时两种模式各运行四项。

## 先跟算一列 17 项

```bash
make verify TOPIC=common/rvv-math/log TEST_MODE=rvv TEST_FILTER=Logarithm.Walkthrough
```

读[源码教程](../../../../../doc/topic/common/rvv-math/log/tutorial.md)时保持[这组输入](../test/src/case/test_walkthrough.cpp)在手边。第 0 项 0.75 和第 3 项 3 的约化尾数相同，输出分别约为 −0.287682 和 1.098612。第 4 项是 1 的前驱，必须返回负值，第 16 项必须写回 ln 2。用例用独立舍入的位模式检查普通路径与拆链路径，另核对这两个代表值在当前拆链顺序下的精确位模式。历史实现应重现前驱错号和 1 处的偏置。

## 1 两侧和换段

```bash
make verify TOPIC=common/rvv-math/log TEST_MODE=rvv TEST_FILTER=Logarithm.Order
```

[有序序列](../test/src/case/test_order.cpp)覆盖 1 两侧各 65536 个连续位模式、幂次与换段点附近、独立伪随机值。历史方法必须暴露下降，其他结果要求不下降、1 返回正零、距双精度参考转 float 至多两步。向量结果须与对应同序标量逐位相同。

## 特殊值与浮点标志

```bash
make verify TOPIC=common/rvv-math/log TEST_MODE=rvv TEST_FILTER=Logarithm.Flags
```

[标志用例](../test/src/case/test_flags.cpp)在每个调用前清标志，区分正负零、负数、两类 NaN、无穷、最大有限值与最小正数。历史路径预期暴露额外溢出。新方法在同一批放入最小与最大正有限值，不能额外触发溢出。

## 空输入和尾批

```bash
make verify TOPIC=common/rvv-math/log TEST_MODE=rvv TEST_FILTER=Logarithm.MixedTail
```

[混合序列](../test/src/case/test_tail.cpp)覆盖空调用、整批前后及两批加三项。检查首尾哨兵，非 NaN 逐位比较。若失败，查看 `log/topic/common/rvv-math/log/<run_id>/verify-<模式>-selection.log`。全量运行的后缀是 precision.log。指定 TEST_DETAIL=1 可直接查看断言。筛选不到用例会返回失败。

## 寄存器补丁的原生用例

```bash
make -j1 verify-patch TOPIC=common/rvv-math/log TOPIC_VERSION=v1
```

[原生测试增量](../patch/v1/test_rvv_math.cpp.patch)由工作台直接编译，使用 rvv 模式。第一组预期通过三项。

| 用例 | 检查重点 |
|---|---|
| RVVMath.LogPreservesZeroAndOrder | 各次幂和换段点的前驱、本值、后继。允许与双精度参考舍入值相差两步，另查单调和正零。 |
| RVVMath.LogRepairsOnlySpecialLanes | 两个满批加一项。负零在尾项，负数、无穷、NaN 与正值混合，检查正常项和尾部哨兵。 |
| RVVMath.LogMasksScalingAndRaisesDomainFlags | 固定最小正数、最大有限数和 1，只改变第四项。检查缩放不产生额外溢出，以及两类 NaN、负数与零的标志。 |

第二组运行其余 RVVMath 用例，当前源码另有九项，覆盖 acos、锐角、atan2 和 exp。单独从固定上游重放 log 时另有六项角度用例。检查 `log/topic/common/rvv-math/log/<run_id>/v1/verify-rvv-native.log` 和 `verify-rvv-shared.log`。用已接入的源码直验时，路径中的 v1 改为 pcl。参见[源码选择和依赖](run-command.md#验证寄存器接入)。

只查混合通道和标志时，可分别运行下列命令。每条只运行一个原生用例，结果写入 `pcl/verify-rvv-selection.log`。

```bash
make verify-pcl TOPIC=common/rvv-math/log TEST_FILTER=RVVMath.LogRepairsOnlySpecialLanes
make verify-pcl TOPIC=common/rvv-math/log TEST_FILTER=RVVMath.LogMasksScalingAndRaisesDomainFlags
```
