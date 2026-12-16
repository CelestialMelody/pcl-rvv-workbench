# 平面整云裁剪单项测试

本页从工作台根目录运行公开入口 `clipPointCloud3D()` 的单项用例。[运行命令](run-command.md)

- 默认的普通和 RVV 模式各应通过 1 项。
- 指定 `TOPIC_VERSION=v0` 时只运行普通模式。
- 用例失败时按模式查本次 QEMU（指令集模拟器）日志。[验证日志路径](run-command.md#选择实现和检查配置)

## 原生整云和子集追加

`TOPIC_VERSION=pcl` 直接编译 PCL 的 `test/filters/test_clipper.cpp`。65 个点中，下标 1 在平面上，末项 64 在正侧。已有输出 `{7}` 经整云裁剪成为 `{7, 1, 64}`。继续传入子集 `{64, 2, 1, 64}`，结果应为 `{7, 1, 64, 64, 1, 64}`。普通和 RVV 模式各通过一项。[构建条件](run-command.md#从已接入的源码复跑)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d TOPIC_VERSION=pcl \
  TEST_FILTER=PlaneClipper3D.AppendsWholeCloudAndOrderedSubset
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
- 两条路径在 63、64、65 点的整云和重复子集上采用同一组 Release 预期。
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
- 普通构建和先检查子集的两种实现在前缀 `{7, 8}` 后按子集顺序追加 `{129, 4, 4, 0}`。[用例源](../test/src/case/test_subset.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.AppendsSubsetInItsOwnOrder
```

### 强度字段

- `PointXYZI` 用三种坐标变化检查成员寻址，强度统一取 91。
- 预期下标为 `{1, 32, 130}`。[用例源](../test/src/case/test_point_layout.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.ReadsXYZFromPointXYZI
```

### 双精度坐标

- 自定义点的 x 坐标在 1 两侧各偏离 `2^-40`。
- 65 点中只保留原下标 64。[用例源](../test/src/case/test_point_layout.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.PreservesDoubleCoordinates
```

### 坐标前面和中间有附加字段

- 用 81 点检查坐标偏移为 4、8、12 字节以及 4、12、20 字节的两种布局。
- 附加字段都填 100，误读任何一个就会留下原本应排除的点。
- 两种布局的整云输出都应为 `{42, 1, 16, 80}`。
- 子集 `{80, 2, 16, 80, 1}` 的输出都应为 `{42, 80, 16, 80, 1}`。[用例源](../test/src/case/test_coordinate_offsets.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.ReadsShiftedAndGappedCoordinates
```

### 未对齐的单精度坐标

- 原始整云分流在实例化这个点型时触发编译期对齐断言，因此只在普通基线、增加对齐检查的两种补丁和已接入源码上运行该用例。
- 用例构造步长为 13 字节的紧凑点型，以及对象本身对齐但坐标偏移仍为 1、5、9 字节的点型。
- 两种点型在 65 点整云调用后均得到 `{17, 1, 32, 64}`。
- 两种点型在显式子集调用后均得到 `{17, 64, 1, 64}`。[用例源](../test/src/case/test_packed_point_layout.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.ClipsPackedPointLayouts
```

### 派生类谓词

- 用例通过 `Clipper3D` 引用调用覆盖了逐点谓词的派生对象。
- 原始整云分流的 RVV 调用忽略了派生类判据，保留点 3。显式子集仍保留点 4。
- 增加派生类型检查后，整云与显式子集均应按 `y > 0` 保留点 4。若忽略派生类判据，就会错误地保留点 3。[用例源](../test/src/case/test_virtual_predicate.cpp)

```bash
make verify TOPIC=filters/plane-clipper3d/clip-point-cloud3d \
  TEST_FILTER=PlaneClipper3DCloud.UsesDerivedPredicateOnOrdinaryPath
```
