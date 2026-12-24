# 检查 atan2(y,x)

在根目录运行。测试来自[本主题用例](../test/src/case/test_direction.cpp)。PCL 的 test/2d/test_2d.cpp 中 Edge.sobel 检查两路分量，未断言这里的方向。完整运行见[复跑命令](run-command.md)。

每条筛选命令默认在 rvv 模式通过一项。追加 TEST_MODE=compiler-auto-vec 可只查标准路径。失败时查看 `log/topic/common/rvv-math/atan2/<run_id>/verify-rvv-selection.log`，另一模式将 rvv 换成 compiler-auto-vec。未筛选时文件名用 precision 代替 selection。

## 比例和分支

等比例的 (1,1) 和 (1e−30,1e−30) 应同角。负零决定负实轴的分支，NaN 检查类别，轴和无穷检查标准库位模式。钳位诊断必须仍能暴露反例。

```bash
make verify TOPIC=common/rvv-math/atan2 TEST_FILTER=Direction.Branch
```

## 交换边界和极端比例

以二的幂及相邻值构造四象限与极端量级，核对同序标量和双精度参考。17 次研究线为 5e−7 rad，安全 11 次诊断线为 2.1e−6 rad。

```bash
make verify TOPIC=common/rvv-math/atan2 TEST_FILTER=Direction.Range
```

## 空输入和尾批

用输出末端哨兵检查越写。混合批首位为 NaN 时，其余点仍应得到相同求值顺序的结果。

```bash
make verify TOPIC=common/rvv-math/atan2 TEST_FILTER=Direction.Tails
```

## 分布和系数

固定网格与伪随机点共 589,824 对。这里加 `TEST_DETAIL=1`，方便在终端直接查看误差分位数、最坏输入、相对误差、ULP 和两套系数位模式。省略它时仍运行相同断言并保存完整日志。

```bash
make verify TOPIC=common/rvv-math/atan2 TEST_FILTER=Direction.Grid TEST_DETAIL=1
```

## 直接运行 PCL 原生测试

从工作台根目录运行。测试来自 PCL 的 `test/common/test_rvv_math.cpp`，使用同一源码树的 `common/include/pcl/common/impl/rvv_math.hpp`。下面的命令在 rvv 模式只运行一项。它检查同比例缩放、四个象限和交换两侧的方向。

```bash
make verify-pcl TOPIC=common/rvv-math/atan2 TEST_FILTER=RVVMath.Atan2PreservesScaleAndQuadrants
```

去掉 TEST_FILTER 后还会运行以下两项。详细输出在 `log/topic/common/rvv-math/atan2/<run_id>/pcl/verify-rvv-native.log`。

- `RVVMath.Atan2HandlesSignedZerosAxesAndNonFiniteLanes` 检查带符号零、坐标轴、无穷和 NaN 的组合。
- `RVVMath.Atan2MatchesReferenceAcrossVectorLengths` 用双精度参考检查比例网格和尾批，样本容差为 5e−7 rad。

下面的命令改从 [V1 增量](../patch/README.md#重放起点)生成实现和原生测试，预期仍通过上述三项。日志路径中的 `pcl/` 换成 `v1/`。

```bash
make verify-pcl TOPIC=common/rvv-math/atan2 TOPIC_VERSION=v1
```

## 验证补丁中的四个象限

下面的命令只执行 RVV 模式的 Branch，预期通过一项。它用 (2,1)、(2,−1)、(−2,−1)、(−2,1) 和临界角输入比较寄存器返回值与 Split-17 数组结果，同时检查坐标轴、符号零和混合非有限值。失败时查 `log/topic/common/rvv-math/atan2/<run_id>/v1/verify-rvv-selection.log`。

```bash
make verify-patch TOPIC=common/rvv-math/atan2 TEST_FILTER=Direction.Branch
```

[补丁构建和完整验证](run-command.md#验证寄存器接口补丁)

## 分开观察返回值和浮点标志

```bash
make verify-patch TOPIC=common/rvv-math/atan2 TOPIC_VERSION=v1 TEST_FILTER=Direction.FloatingEnvironment TEST_DETAIL=1
```

此项只编入补丁对照的 RVV 测试。预期通过一项。每次读回标志后再检查返回值，日志中的 std、array、register 分别是普通、数组、寄存器结果对应的十六进制标志。观察到的标志不作为固定断言，见[差异、原因与重开条件](../../../../../doc/topic/common/rvv-math/atan2/deferred/floating-environment.md)。
