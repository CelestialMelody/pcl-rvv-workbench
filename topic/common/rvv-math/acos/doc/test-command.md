# RVV 数学单项测试

- 在工作台根执行。每条命令在 QEMU 中运行一个具名用例，默认用 `rvv` 模式。追加 `TEST_MODE=compiler-auto-vec` 可检查普通数组入口及 float32 标量对照。
- 正式运行使用 `make verify TOPIC=common/rvv-math/acos`。默认终端按模式显示实际通过数，结果日志保存完整 GoogleTest 输出和数值诊断。附加 `TEST_DETAIL=1` 可在终端展开这些诊断。`error group=...` 记录最大误差等统计，断言失败由 GoogleTest 的 `[  FAILED  ]` 和非零退出值标记。误差超限、位型或输出类别不符、未选中任何测试会使 Make 失败。

## 原生锐角回归

- 两条命令各在 RVV 模式运行一项测试。第一条在[适用基线](../patch/README.md#重放起点)上重放实现和测试增量，第二条直接读取当前 PCL。
- `AcuteAnglePreservesNonFiniteDots` 同时检查双向量和共享标量方向两种锐角重载。
- 点积为 NaN 或正负无穷时应得到 NaN，相邻的平行和反向单位向量都应得到零。

```bash
make verify-pcl TOPIC=common/rvv-math/acos TOPIC_VERSION=v1 TEST_FILTER=RVVMath.AcuteAnglePreservesNonFiniteDots
```

```bash
make verify-pcl TOPIC=common/rvv-math/acos TOPIC_VERSION=pcl TEST_FILTER=RVVMath.AcuteAnglePreservesNonFiniteDots
```

## 误差与端点

| `TEST_FILTER` | 检查 |
| --- | --- |
| `AcosAccuracy.HistoricalGrid` | 上端为 0.999f 的 65,536 点 float32 等距网格 |
| `AcosAccuracy.Domain` | 全域等距网格与固定种子，各 131,073 值 |
| `AcosAccuracy.EndpointsAndAdjacentFloats` | ±0、最小次正规数、1、0.999f 邻点及相邻 float32 |
| `AcosAccuracy.SpecialValues` | 域外诊断、非有限值、正常与特殊通道混合 |

```bash
make verify TOPIC=common/rvv-math/acos TEST_FILTER=AcosAccuracy.HistoricalGrid
make verify TOPIC=common/rvv-math/acos TEST_FILTER=AcosAccuracy.Domain
make verify TOPIC=common/rvv-math/acos TEST_FILTER=AcosAccuracy.EndpointsAndAdjacentFloats
make verify TOPIC=common/rvv-math/acos TEST_FILTER=AcosAccuracy.SpecialValues
```

- 三个精度用例用 long double acos 计算独立参照，按候选的数值上限比较最大绝对误差。研究五次回归上限为 `2e-6 rad`。同序 float32 `std::fma` 重建用于位型对照。
- 约化候选在 1 返回正零。域外诊断检查探测输入的输出类别，供讨论调用方行为。

## 锐角、尾段与加权距离

```bash
make verify TOPIC=common/rvv-math/acos TEST_FILTER=AcuteAngle.UnitVectors
make verify TOPIC=common/rvv-math/acos TEST_FILTER=AcuteAngle.NonUnitAndInvalid
make verify TOPIC=common/rvv-math/acos TEST_FILTER=VectorTail.LoadStore
make verify TOPIC=common/rvv-math/acos TEST_FILTER=PlaneDistance.FixedWeightAndThreshold
```

- `UnitVectors` 检查平行、反平行、垂直、近共线及固定种子向量对。用独立几何式和目标 PCL 公开角度入口报告端到端差值，并用同一截断点积隔离拟合误差。
- `NonUnitAndInvalid` 检查两组尺度变化、零向量、NaN 和 Inf。用已知角度或输出类别验证诊断行为。
- `VectorTail.LoadStore` 在实际 e32m2 段长附近核对两种数组入口。输出的前置哨兵和未写区域检查越界，带特殊值的活跃通道逐项对照。
- `PlaneDistance.FixedWeightAndThreshold` 核实固定权重与点距时的误差传递、float32 舍入、等于阈值和阈值上下邻点。RVV 模式还核对单通道的向量加权和浮点比较。
- 这些精度网格与角度用例由工作台构造。独立数值参考使用高精度反余弦与几何计算，目标 `pcl::getAngle3D` 提供现有入口对照。

## 验证失败路径

```bash
PCL_MATH_ABS_LIMIT=1e-12 make verify TOPIC=common/rvv-math/acos TEST_FILTER=AcosAccuracy.HistoricalGrid
```

- 应打印超限点的输入、参考和实际值。GTest 驱动返回 1，Make 返回 2。此环境变量作用于 acos 网格用例，缺省使用方法各自的数值上限。[验证和测量命令](run-command.md)
