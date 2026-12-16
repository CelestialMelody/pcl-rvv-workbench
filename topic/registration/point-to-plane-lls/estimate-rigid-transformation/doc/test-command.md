# 整云点到平面最小二乘单项测试

- 从工作台根目录运行各单项命令。
- 默认实现用单精度建行、双精度累加与求解。
- 专项测试按已知变换检查数学误差，工程选型还需对照普通 PCL 的输出。[精度取舍](../../../../../doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/deferred/row-precision.md)
- 未指定 `TEST_MODE` 的命令预期在普通模式与 RVV（RISC-V 向量扩展）模式各通过一项。
- 加 `TEST_MODE=rvv` 只执行向量模式。
- 用 `TOPIC_VERSION=v0` 复核适用的普通用例。
- 失败时查看命令给出的 `log/topic/<TOPIC>/<run_id>/<version>/verify-<mode>-lls.log`。

## 六条独立约束

- 第一对由源点 `(0,1,0)`、目标点 `(0,1,1/4)` 和目标法线 `(0,0,1)` 构成。
- 六条独立约束组成一组并重复 11 次。
- 测试输入还插入一对含 NaN（非数）的点。
- 向量模式须接受 66 对。
- 这组独立约束须由向量路径完成求解。
- 系数矩阵须逐项等于 $22I_6$。
- 右端向量须逐项等于 $(0,0,0,0,0,5.5)^\mathsf{T}$。
- 两种模式均须通过公开接口精确恢复沿 $z$ 轴的 $1/4$ 平移。[手算与源码](../../../../../doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/tutorial.md#六条约束如何得到矩阵)

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.SolvesSixIndependentConstraints
```

## 切向位移与投影精度

- 前 66 对点给出沿 x 轴平移 $-1$ 的约束。
- 末两对的源点是 $(1,0,0)$，目标点是 $(2^{25},-2^{25},0)$。
- 目标法线的 x、y 分量相等，因此沿切平面移动目标点不改变预期变换。
- 平移向量相对 $(-1,0,0)$ 的最大分量误差须小于等于 `1e-6`。
- 旋转块相对单位阵的最大元素误差须小于等于 `1e-6`。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLSProjection.TangentialMotionPreservesRigidTransform
```

- 邻近尺度用例覆盖 $2^{23}$ 至 $2^{26}$ 的四个二次幂和四个法线方向。
- 63、64、65 和 68 对分别覆盖普通回退、分流起点和两个尾部长度。
- 每组都核对上述平移、旋转和齐次末行。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLSProjection.NeighboringScalesAndNormals
```

- 取 $2^{25}$ 的前一个和后一个可表示的单精度数，核对普通迭代器和公开向量调用的输出。
- 向量求解须实际成功，两个矩阵须有限且逐项相差不超过 `1e-4`。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSProjection.MatchesIteratorAtAdjacentCoordinates
```

- 下列独立诊断仍按几何真值检查这两组输入，预期有一项失败。
- 这条诊断保留原来的 `1e-6` 限值，单独报告普通路径也存在的舍入偏差。[误差来源](../../../../../doc/topic/registration/point-to-plane-lls/estimate-rigid-transformation/deferred/row-precision.md)

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSWideProjection.AdjacentTangentialCoordinates
```

- 首轮实现先做单精度坐标差，下列复现命令预期有一项测试失败。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TOPIC_VERSION=v1 TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSProjection.TangentialMotionPreservesRigidTransform
```

## 字段偏移

- 按布局读取坐标的实现通过 `strided_load3_f32m1` 分别读取源坐标和目标坐标。[单独核对三种字段顺序](../../../../common/rvv-point-kernel/doc/test-command.md#三字段加载与写回)
- 自定义点型在坐标前或坐标与法线之间插入值为 100 的字段。
- 129 对输入的公开矩阵须与已知小转角和平移相符。
- 向量模式另核对实际向量求解成功并得到同一矩阵。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.ReadsRegisteredOffsets
```

## 有效点对

- 测试在 131 对点中分别将九个参与字段设为非有限值。
- 无效项分布在首块、64 点边界和云尾。
- 第 0 对即使有两个无效字段也只排除一次。
- 源法线或目标强度含 NaN 的点对通过九字段检查。
- 目标法线为有限零向量的点对通过九字段检查。
- 两种 `is_dense` 取值下的向量计数均须为 122。
- 两种模式的公开矩阵均须符合原来配对的已知解。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.FiltersNineFieldsWithoutShiftingPairs
```

## 正规方程累加

- 输入规模为 64、65、131 和 8,195 对。
- 每档剔除两对含非有限值的点对。
- 用独立双精度参考核对对称矩阵的 21 项和右端的 6 项。
- 每项误差的归一化分母取该项绝对贡献总和与 1 中的较大者。
- 日志打印系数矩阵和右端向量各自的最大归一化误差。
- 下列命令预期在向量模式通过一项。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSRVV.AccumulatesNormalEquation
```

## 刚体变换矩阵

- 合成用例用 2,053 对点核对已知小转角和平移。
- 该用例覆盖三种点型组合。
- 矩阵最大绝对差的上限为 `5e-5`。
- 矩阵末行须精确为 `[0,0,0,1]`。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.EstimatesKnownRigidMatrix
```

- 扫描用例读取 PCL 的 `test/bun0.pcd`。
- 用每点的 12 个近邻估计目标法线。
- 公开入口须恢复施加的平移。
- 矩阵最大绝对差的上限为 `1e-5`。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.EstimatesTranslationOnPclScan
```

## 公开入口分流

- 输入尺寸不等时，公开入口须保留调用者预填的矩阵。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.LeavesMatrixUnchangedForSizeMismatch
```

- 用 63、64、65 对点核对向量分流和矩阵。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.KeepsThe64PointBoundary
```

- 用带 `double` 坐标的自定义源点型复核布局回退。
- 用 `double` 输出矩阵复核输出类型回退。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.FallsBackForNonFloatCoordinatesOrMatrix
```

## 近退化与累加精度

- 单位变换用例用 66 对点构造几乎相关的旋转和平移两列。
- 64 对偏移坐标用例用 $2048\pm1$ 的坐标同时检验小转角和 $-1/4$ 的 z 平移。
- 两条命令各检查实际方程的有限性。
- 向量路径拒绝这两组方程时须保留预填矩阵。
- 公开入口回退后须恢复已知矩阵。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLSConditioning.RestoresIdentityForNearlyDependentColumns
```

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLSConditioning.RecoversFiniteMotionWithLargeOffset
```

- 边界用例让向量求解接受两档同比缩放的 64 对点。
- 两档的 z 平移须分别为 $-1/4$ 和 $-128$。
- 矩阵最大绝对误差的上限为 `1e-6`。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLSAccumulation.RecoversMotionAboveConditionCutoff
```

- 小尺度用例用 68 对点检查右端向量中的微小乘积。
- 向量累加须将绕 z 项的 64 个 $2^{-154}$ 贡献保留为 $2^{-148}$。
- 矩阵须在 `1e-6` 内恢复绕 z 轴 $2^{-6}$ 弧度的转动。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLSAccumulation.PreservesTinyRightHandSide
```

## 方程溢出回退

- 大坐标用例使用 65 对点。
- 同下标的源点和目标点具有相同的坐标。
- 测试将两片云的坐标放大 $2^{65}$ 倍。
- 双精度累加须使向量侧的系数矩阵保持有限。
- 右端向量须全为零。
- 公开入口须得到单位矩阵。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.LargeFiniteCoordinates
```

- 大残差用例用 68 对点构造相互正交的方程列。
- 源点沿 $x$ 轴平移 $2^{126}$ 得到目标坐标。
- 向量侧的系数矩阵须保持有限。
- 向量右端的 x 平移项须保留 $2^{132}$。
- 公开结果须精确恢复这段平移。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.LargeFiniteResidual
```

- 坐标差溢出用例的 65 对点中，有一对 x 坐标分别为 $2^{127}$ 与 $-2^{127}$。
- 该点对的目标法线为零向量。
- 先作单精度坐标差的历史实现会产生非有限右端。
- 当前实现分别投影后得到有限右端。
- 公开入口须恢复已知矩阵。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TEST_FILTER=PointToPlaneLLS.HandlesOppositeFiniteCoordinates
```

- 给上述命令加 `TOPIC_VERSION=v1` 可复现向量直接求解时的非有限矩阵。[补丁清单](../patch/README.md)


## 逐版对照

- 以下每对命令使用同一条断言，第一条复现缺少相应保护或精度时的偏差，预期失败。第二条检验修正效果，预期通过。
- 各版本默认只验收已覆盖的行为，显式指定筛选器可重现此前的偏差。

- 66 对点的坐标相同，检查近退化回退能否恢复单位矩阵。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TOPIC_VERSION=v1 TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSConditioning.RestoresIdentityForNearlyDependentColumns
```

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TOPIC_VERSION=v2 TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSConditioning.RestoresIdentityForNearlyDependentColumns
```

- 68 对小尺度点的右端贡献极小，检查扩宽乘加能否保留绕 z 轴的转动。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TOPIC_VERSION=v2 TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSAccumulation.PreservesTinyRightHandSide
```

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TOPIC_VERSION=v3 TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSAccumulation.PreservesTinyRightHandSide
```

- 68 对切向位移输入检查投影次序对最终平移和旋转的影响。

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TOPIC_VERSION=v3 TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSProjection.TangentialMotionPreservesRigidTransform
```

```bash
make verify TOPIC=registration/point-to-plane-lls/estimate-rigid-transformation \
  TOPIC_VERSION=v4 TEST_MODE=rvv TEST_FILTER=PointToPlaneLLSProjection.TangentialMotionPreservesRigidTransform
```
