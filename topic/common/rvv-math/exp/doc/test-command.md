# 检查单精度指数数组

从工作台根运行[全套检查](run-command.md)，普通与 RVV 模式各运行五项。均由[主题测试](../test/src/case/test_exp.cpp)提供，当前 PCL 没有这组数组入口。下列命令分别默认运行 RVV 的一项，追加 `TEST_MODE=compiler-auto-vec` 可检查普通侧。无匹配项会失败。查看终端标出的 `verify-<模式>-selection.log`，或追加 `TEST_DETAIL=1`。

## 跟算高斯核

从工作台根执行，需要含 common、2d 和 test/common 的源码树，以及匹配的配置头、Eigen、Boost、GoogleTest、交叉工具链和 QEMU。[重放起点](../patch/README.md)说明何时需要前置增量。只运行一个 RVV 用例 `ExpGaussian.Normalization`，日志名为 `verify-rvv-verify-gaussian.log`。

```bash
make verify-gaussian TOPIC=common/rvv-math/exp TOPIC_VERSION=pcl TEST_DETAIL=1
```

[算例源码](../test/src/test_gaussian.cpp)先调用 `fetchKernel`，再用同样的实参分别计算标准库和寄存器结果。每组先印总和，随后按行输出位置、实参、两个指数值和两个归一化权重。看每组末尾的三个计数。

| 边长和 σ | `changed_raw` | `changed_normalized` | `zeros_lost_by_clamp` |
| --- | ---: | ---: | ---: |
| 3，1 | 0 | 0 | 0 |
| 3，0.065 | 0 | 0 | 8 |
| 5，1.3 | 4 | 25 | 0 |

表内是本次 glibc 2.43.9000 的观测。前两列分别比较寄存器指数与标准库、寄存器结果归一化与 PCL。第三列统计历史截断误改的零。测试核对普通重算与真实 PCL 一致、寄存器与同序标量逐位相同以及零的位置，另固定小 σ 反例。没有要求所有运行库都重现第三行的确切差异计数。

## 约化和重构

以半个 ln 2 为步长取换段点及整数倍附近三点，另查截断点、正规数边界、上下溢。域内对双精度参考限 2 ULP 和 2.5e−7 相对误差。漏补 2⁻¹²⁷ 会让 −88 变零。

```bash
make verify TOPIC=common/rvv-math/exp TEST_FILTER=ExpArray.Reduction
```

## 混合输入和尾批

空数组不能写入。正负零均得 1。检查无穷、NaN、次正规数、越界混合与哨兵。−104 在保护路径返回零，饱和对照保留正值。

```bash
make verify TOPIC=common/rvv-math/exp TEST_FILTER=ExpArray.TailAndFallback
```

## 相邻值次序

以七次逆序对起步，连续查 32,768 个输入。RVV 最后加一的路径必须非递减。旧逆序保留为算法身份的回归证据。

```bash
make verify TOPIC=common/rvv-math/exp TEST_FILTER=ExpArray.Adjacent
```

## 独立随机输入

独立种子产生 65,539 项，按同序标量逐位核对实际计算，再用双精度参考检查误差。

```bash
make verify TOPIC=common/rvv-math/exp TEST_FILTER=ExpArray.Holdout
```

## 编译常量与独立真值

两组编译常量逐项比较。十个精确输入另用 120 位十进制精度的指数结果舍入至单精度，容许相距至多两步。典型输入与运算见[源码教程](../../../../../doc/topic/common/rvv-math/exp/tutorial.md)。

```bash
make verify TOPIC=common/rvv-math/exp TEST_FILTER=ExpArray.FrozenValues
```

## 寄存器原生测试

按[接口验证步骤](run-command.md#验证寄存器接口)准备源码。以下命令每次执行一个 RVV 用例，结果写入 `verify-rvv-verify-pcl.log`。默认直接编译当前源码，补丁重放请改用 v1。内容见[原生测试增量](../patch/v1/test_rvv_math.cpp.patch)。

从 −88 到 88 核对双精度参考、正值与零输入。绝对容差取参考值的 2.5e−7，包含 −127 重构区间。

```bash
make verify-pcl TOPIC=common/rvv-math/exp TOPIC_VERSION=pcl TEST_FILTER=RVVMath.ExpMatchesReferenceAcrossReductionBoundaries
```

混入 NaN、无穷、超界值和末项 −104，检查普通通道不受影响，域外值与标准库一致，末尾哨兵不变。

```bash
make verify-pcl TOPIC=common/rvv-math/exp TOPIC_VERSION=pcl TEST_FILTER=RVVMath.ExpPreservesExceptionalLanesAndPartialVectors
```

用 −0x1.ffff74p−3 和两侧相邻值检查输出顺序。仅断言这一组不逆序。

```bash
make verify-pcl TOPIC=common/rvv-math/exp TOPIC_VERSION=pcl TEST_FILTER=RVVMath.ExpKeepsAdjacentNegativeInputsOrdered
```

## 分开观察返回值和浮点标志

```bash
make verify-patch TOPIC=common/rvv-math/exp TOPIC_VERSION=v1 TEST_FILTER=ExpArray.FloatingEnvironment TEST_DETAIL=1
```

此项只编入补丁对照的 RVV 测试。预期通过一项。每次读回标志后再检查返回值，日志中的 std、array、register 分别是普通、数组、寄存器结果对应的十六进制标志。观察到的标志不作为固定断言，见[差异、原因与重开条件](../../../../../doc/topic/common/rvv-math/exp/deferred/floating-environment.md)。
