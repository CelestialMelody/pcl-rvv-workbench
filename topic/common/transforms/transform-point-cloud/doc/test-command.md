# 单项测试

从工作台根目录用 `make verify` 和 `TEST_FILTER` 运行单项用例。

- 默认实现按布局分流，并将变换后的三个坐标与齐次分量一起写回。[运行命令](run-command.md)
- 每条默认命令在普通和 RVV 两种模式各通过 1 项。
- 默认测试日志位于 `log/topic/<TOPIC>/<run_id>/v6/verify-<模式>-transform.log`。
- 筛选不到用例时，命令返回非零。

## 复制字段与原地写回

### 复制全部字段

- `OrganizedCopyAllFields` 使用 7×5 的 `PointXYZI`。
- 用例按原序核对 XYZ 和强度。
- 用例还核对组织尺寸、标头和传感器位姿。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.OrganizedCopyAllFields
```

### 复用目标云

- `NoCopyReusesDestination` 分别使用空输出和已有 19 个点的输出。
- 已有点的强度应保留为 `-7`。
- 新建点应使用默认强度。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.NoCopyReusesDestination
```

### 原地写回

- `InPlace` 将同一朵点云作为输入和输出，并分别传入两个复制标志。
- 首点从 `(-2, 3, 0.5)` 变为 `(3.25, 0.5, 3.5)`。
- 输出 y 由写回前的 x 计算。
- 用例还核对强度、元数据及原存储地址。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.InPlace
```

## 短输入和回退

### 短云与末批

- `ShortCloudAndTail` 验证 0、1、15、16、17、33 点。
- 1 和 15 点时，末点的第四分量应由 `-4` 变为 `1`。
- 17 和 33 点用于核对向量末批的坐标和点序。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.ShortCloudAndTail
```

### 非稠密点云

- `NonDenseSkipsNonFinite` 在 35 点中放入 NaN 和负无穷。
- 有限点应照常变换。
- 复制字段时，含非有限坐标的点保留输入值。
- 关闭复制时，含非有限坐标的点保留原有目标值。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.NonDenseSkipsNonFinite
```

### 双精度矩阵

- `DoubleMatrixRetainsPrecision` 用 `(1+2⁻³⁰)·2²⁴−2²⁴` 检查矩阵系数的精度。
- 计算结果应为 `2⁻⁶`。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.DoubleMatrixRetainsPrecision
```

### 布局回退

- `NonStandardLayoutFallsBack` 使用从 `PointXYZ` 派生的带标签点型。
- 用例核对 17 点的 XYZ、第四分量和标签。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.NonStandardLayoutFallsBack
```

## 坐标区与对齐

### 紧凑记录

- 用例分别构造步长为 17 和 20 字节、坐标区偏移为 1 字节的点型。
- 两种点型分别用空云实例化整云矩阵重载，检查构建成功且输出为空。
- 若误选 RVV 模板，未对齐的字段偏移会在编译时触发加载助手的静态断言。
- 普通路径按 `float*` 读写坐标，空云检查不保证非空未对齐记录可用。[对齐要求](../../../../../doc/topic/common/transforms/transform-point-cloud/deferred/unaligned-access.md)

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.PackedPoint
```

### 坐标区与成员对应关系

- 前置标签占四字节时，向量写回从 `data[0]` 开始。
- `x/y/z` 与 `data` 分开存储时，普通和 RVV 路径均变换 `data[0..2]` 并将 `data[3]` 设为 1。
- 15、16、17、33 点分别覆盖两种复制标志和原地、异地写回。
- 异地仅写坐标时保留目标中的 201、202、203，复制全部字段或原地变换时保留输入的 101、102、103。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.CoordinateStorage
```

### 非稠密云中的独立坐标区

- 第 16 号点的具名 x 为 NaN，坐标数组中的值仍有限。
- 普通入口应跳过这个点，保留输出准备后的坐标和第四分量。
- 第 15、17、32 号点都应正常变换。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.SeparateCoordinatesNonDense
```

## 扫描点云和 PCL 原生用例

### 实际扫描

- `BunnyScan` 读取 PCL 的 `test/bun0.pcd`。
- 397 点经旋转和平移后，逐坐标与双精度参考值比较。
- 容差等于矩阵对应行的乘积与平移项的绝对值之和乘以四倍单精度机器精度。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPointCloud.BunnyScan
```

### PCL 原生矩阵用例

- 四项直接编译 PCL 的 `test/common/test_transforms.cpp`。
- 每项使用 100 点，覆盖稠密或非稠密矩阵调用。
- `Transforms/2` 使用单精度 `Matrix4f`。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=Transforms/2.PointCloudXYZDense
```

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=Transforms/2.PointCloudXYZSparse
```

- `Transforms/3` 使用双精度 `Matrix4d`。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=Transforms/3.PointCloudXYZDense
```

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=Transforms/3.PointCloudXYZSparse
```

### 整云变换原生回归

- 两项用例在 PCL 的 `test/common/test_transforms.cpp`，由现有 `test_transforms` 目标编译。工作台默认补丁和 `TOPIC_VERSION=pcl` 的两种模式均选入这两项。
- `CopyFieldsAndTransformInPlace` 使用 17 个 `PointXYZI`，检查两种复制标志下的原地、异地坐标和强度，并确保第四分量被重置为 1。
- `TranslationAfterCancellation` 只在 RISC-V 构建中启用。它分别检查旋转项抵消后保留平移 1 和大坐标抵消后输出仍为有限值。x86 特化的求和次序见[源码教程](../../../../../doc/topic/common/transforms/transform-point-cloud/tutorial.md#旋转抵消与平移)。
- 从工作台根目录分别运行两条命令，每条在普通和 RVV 模式各通过一项。

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=pcl \
  TEST_FILTER=TransformsCloud.CopyFieldsAndTransformInPlace
```

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=pcl \
  TEST_FILTER=TransformsCloud.TranslationAfterCancellation
```

- 若只运行 PCL 原生测试，在启用测试的构建目录中构建 `test_transforms`，再从其 `test/` 子目录选择 `common_transforms`。
- 工作台保留 15、16、17 点边界、三轴轮换、非有限点、独立坐标区和紧凑点型实例化等扩展检查。

## 第四分量兼容性

- 默认套件包含 `TransformPclCompatibility.ResetsFourthLane`。
- 用例将输入第四分量预置为 `-4`。
- 异地输出的第四分量预置为 `7`。
- 15 点触发普通回退。
- 16 和 17 点在 RVV 模式进入向量路径。
- 异地复制全部字段时，输出的第四分量应由复制的 `-4` 变为 `1`。
- 异地关闭复制时，输出的第四分量应由目标中的 `7` 变为 `1`。
- 原地调用在两种复制标志下均应把每点的第四分量由 `-4` 写成 `1`。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformPclCompatibility.ResetsFourthLane
```

### 复现仅写 XYZ 的行为

- 选择[仅写 XYZ 的实现](../patch/README.md)，用同一断言复现第四分量差异。
- 普通模式应通过该用例。
- RVV 模式在 16 和 17 点保留预置值并触发断言失败。
- 此命令预期返回非零。[写回说明](../../../../../doc/topic/common/transforms/transform-point-cloud/tutorial.md#第四分量)

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=v1 \
  TEST_FILTER=TransformPclCompatibility.ResetsFourthLane
```

## 旋转抵消与有限性

- 这两项核对普通 RISC-V 和 RVV 路径。
- 两项用例均覆盖 15、16、17 点。
- 两项用例均检查异地、原地及两个复制标志。
- 用例循环移动旋转矩阵的三行，以核对每条输出轴。
- 用例逐点核对抵消后的平移、另一条轴的旋转和，以及保留点序的第三条轴。

### 抵消后保留平移

- `PreservesTranslationAfterCancellation` 让两个大小为 2²⁶ 的坐标乘互为相反数的旋转系数。
- 抵消后的分量应等于平移 `1`。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformNumericOrder.PreservesTranslationAfterCancellation
```

### 抵消后保持有限

- `AvoidsOverflowBeforeCancellation` 将两个坐标设为 2¹²⁷。
- 抵消后的分量应等于有限的平移 `1.5 × 2¹²⁷`。

```bash
make verify TOPIC=common/transforms/transform-point-cloud \
  TEST_FILTER=TransformNumericOrder.AvoidsOverflowBeforeCancellation
```

### 复现提前累加平移的差异

- 检查提前加平移的实现时，指定 `TOPIC_VERSION=v2`。
- 普通模式下两项均通过。
- RVV 模式在 16 和 17 点均复现平移丢失和中间值溢出。
- 该复现命令预期返回非零。[源码说明](../../../../../doc/topic/common/transforms/transform-point-cloud/tutorial.md#旋转抵消与平移)

```bash
make verify TOPIC=common/transforms/transform-point-cloud TOPIC_VERSION=v2 \
  'TEST_FILTER=TransformNumericOrder.*'
```
