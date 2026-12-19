# 平面点云裁剪单项测试

本页从工作台根目录运行公开入口 `clipPointCloud3D()` 的单项用例。[运行命令](run-command.md)

- 默认的普通和 RVV 模式各应通过 1 项。
- 只复跑原始普通循环时，指定 `TOPIC_VERSION=v0`。
- 用例失败时按模式查本次 QEMU（指令集模拟器）日志。[验证日志路径](run-command.md#选择实现和检查配置)

## 原生整云和子集追加

直接复验已接入的 PCL 源码（`TOPIC_VERSION=pcl`）或重放整云与显式子集分流（`TOPIC_VERSION=v4`）时，编译 PCL 的 `test/filters/test_clipper.cpp`。65 个点中，下标 1 在平面上，末项 64 在正侧。已有输出 `{7}` 经整云裁剪成为 `{7, 1, 64}`。继续传入子集 `{64, 2, 1, 64}`，结果应为 `{7, 1, 64, 64, 1, 64}`。普通和 RVV 模式各通过一项。[构建条件](run-command.md#从已接入的源码复跑)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d TOPIC_VERSION=pcl \
  TEST_FILTER=PlaneClipper3D.AppendsWholeCloudAndOrderedSubset
```

### 原生长子集与派生判据

- `AppendsLongRepeatedSubset` 以 65 点云和重复 33 次的 `{64,2,1,64}` 检查长索引追加，原云点号 64、1 两类保留位置均按原序写出。用同一列表作输入和输出时，也只遍历原来的 132 项。
- `HonorsDerivedPointPredicate` 通过 `Clipper3D` 引用调用派生对象，整云与 129 项显式子集均按 `y > 0` 保留点 4。
- 两项原生用例随已接入源码和整云与显式子集分流补丁的重放执行。默认与原有的 `AppendsWholeCloudAndOrderedSubset` 一并运行。

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d TOPIC_VERSION=pcl \
  TEST_FILTER='PlaneClipper3D.AppendsLongRepeatedSubset:PlaneClipper3D.HonorsDerivedPointPredicate'
```

## 输出顺序和追加

### 整云与子集追加

- 257 点的云中，点 17、256 恰在平面上，点 31、32、64、127、254 位于正侧。
- 整云调用在前缀 `{101, 17}` 后按原云顺序追加七个保留点的下标。
- 子集 `{256, 18, 17, 31, 17}` 排除点 18，在同一前缀后追加 `{256, 17, 31, 17}`。[用例源](../test/src/case/test_append_order.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.AppendsInCloudOrder
```

### 空云

- 输入点数为零时，输出保持已有的 `{2, 1}`。[用例源](../test/src/case/test_empty_cloud.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.LeavesOutputForEmptyCloud
```

## 平面与切换边界

### 平面两侧

- 用例用平面系数 `(2, -1, 0.5, -3)` 检查平面以及紧邻两侧的可表示坐标。
- 平面上的点 4、65 和正侧的点 5 应保留。
- 负侧的点以及坐标为 NaN（非数）的点应排除。[用例源](../test/src/case/test_plane_boundary.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.IncludesPlaneAndPositiveSide
```

### 63、64、65 点的消去判定

- 三组输入分别将接近 1 的乘积放在 `a*x`、`b*y` 和 `c*z` 的位置。
- 阈值为零时，目标 Release 按 `b*y` 起算，在 `a*x` 与 `c*z` 例中排除点 1，在 `b*y` 例中保留它。
- 两条路径在 63、64、65 点的整云和重复子集上采用同一组 Release 预期，并用 63、64、65、129 项重复子集覆盖索引分流边界。
- 各组还检查与阈值相等及两侧的相邻单精度值。
- 断言检查完整下标序列，包括已有前缀和重复的子集下标。[用例源](../test/src/case/test_fused_boundary.cpp)
- 实际 Release 构建的临界结果按[构建复验步骤](run-command.md#复验目标构建)复验。

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.ClassifiesCancellationAtDispatchBoundary
```

## 子集、点布局和虚函数

### 显式子集

- 130 点云的显式子集为 `{129, 4, 12, 4, 0}`。
- 目标 Release 下，原始整云分流（`TOPIC_VERSION=v1`）在判断子集前先尝试向量入口，返回普通循环后，点 4 的乘加在运行时求值，结果为负。两次点 4 都被排除，得到 `{7, 8, 129, 0}`。这是旧行为的复现。
- 常规普通构建、增加回退检查的历史版本及当前实现在前缀 `{7, 8}` 后按子集顺序追加 `{129, 4, 4, 0}`。[用例源](../test/src/case/test_subset.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.AppendsSubsetInItsOwnOrder
```

### 显式索引跨批

- 257 点云上的子集长度分别为 63、64、65、129 和 513 项。三种列表分别全保留、全剔除及混合命中。
- 混合列表含不相邻重复点号、首尾命中、平面等号、相邻浮点值、NaN 与正负无穷。`x >= 1` 时，`y` 或 `z` 为无穷的点仍按实际乘加判据排除，正无穷的 x 在另外两坐标有限时保留。
- 等长子集按 `(17 * i + 256) % 257` 访问每个点，核对输出与显式列表的次序完全一致。
- 每组从 `{7, 1, 64}` 开始，分别用未预留额外容量和已预留最坏容量的输出验证完整内容。[用例源](../test/src/case/test_subset_batches.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d TOPIC_VERSION=v4 \
  TEST_FILTER=PlaneClipper3DCloud.ClipsExplicitSubsetBatches
```

### 输入输出别名

- 5 项和 129 项的乱序重复列表同时作为 `indices` 和 `clipped`，从原列表中选出的点追加到原列表后。
- 分别覆盖可能扩容和容量预留充足的调用。重放带 Standard 回退的补丁以及直接编译当前 PCL 的两种正确性模式均执行该项。普通 `Standard` 成员保存原列表长度，每次先获取下标值再追加，别名情况下可安全扩容。[用例源](../test/src/case/test_subset_batches.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d TOPIC_VERSION=v4 \
  TEST_FILTER=PlaneClipper3DCloud.AppendsAliasedSubset
```

### 强度字段

- `PointXYZI` 用三种坐标变化检查成员寻址，强度统一取 91。
- 整云预期下标为 `{1, 32, 130}`，135 项子集按 `{130, 3, 32, 1, 130}` 重复访问。[用例源](../test/src/case/test_point_layout.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.ReadsXYZFromPointXYZI
```

### 双精度坐标

- 自定义点的 x 坐标在 1 两侧各偏离 `2^-40`。
- 65 点中只保留原下标 64，129 项重复子集也只追加下标 64 的各次出现。[用例源](../test/src/case/test_point_layout.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.PreservesDoubleCoordinates
```

### 坐标前面和中间有附加字段

- 用 81 点检查坐标偏移为 4、8、12 字节以及 4、12、20 字节的两种布局。
- 附加字段都填 100，误读任何一个就会留下原本应排除的点。
- 两种布局的整云输出都应为 `{42, 1, 16, 80}`。
- 子集 `{80, 2, 16, 80, 1}` 的输出都应为 `{42, 80, 16, 80, 1}`，再以同一序列重复 27 次核对索引跨批。[用例源](../test/src/case/test_coordinate_offsets.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.ReadsShiftedAndGappedCoordinates
```

### 未对齐的单精度坐标

- 原始整云分流在实例化这个点型时触发编译期对齐断言，因此在原始普通基线、含点型对齐保护的各向量实现及已接入源码上运行该用例。
- 用例构造步长为 13 字节的紧凑点型，以及对象本身对齐但坐标偏移仍为 1、5、9 字节的点型。
- 两种点型在 65 点整云调用后均得到 `{17, 1, 32, 64}`。
- 两种点型在显式子集调用后均得到 `{17, 64, 1, 64}`，将相同列表重复 33 次仍应按原始点号追加。[用例源](../test/src/case/test_packed_point_layout.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.ClipsPackedPointLayouts
```

### 派生类谓词

- 用例通过 `Clipper3D` 引用调用覆盖了逐点谓词的派生对象。
- 原始整云分流的 RVV 调用忽略了派生类判据，保留点 3。显式子集仍保留点 4。
- 增加派生类型检查后，整云与显式子集均应按 `y > 0` 保留点 4。129 项子集反复访问点 4 和点 3，验证超过分流门槛仍使用虚函数。若忽略派生类判据，就会错误地保留点 3。[用例源](../test/src/case/test_virtual_predicate.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.UsesDerivedPredicateOnOrdinaryPath
```
