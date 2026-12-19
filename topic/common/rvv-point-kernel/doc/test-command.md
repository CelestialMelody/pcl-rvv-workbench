# 点字段测试的单项验证命令

## 主机汇总与板端协议

从工作台根目录运行。用合成样本核对默认矩阵、可选 indexed、单批与联合复测、重复组和错误来源。协议测试在主机检查两程序与三程序的文件接收、模式分派、回放文件和资源清理。

```bash
make access-tests TOPIC=common/rvv-point-kernel TOPIC_VERSION=pcl
```

[汇总负例](../../../../doc/mirror/topic/common/rvv-point-kernel/perf/test/test_access_results.py.md) · [协议用例](../../../../doc/mirror/topic/common/rvv-point-kernel/perf/test/test_access_protocol.py.md) · [目标程序验证](run-command.md#点字段访问矩阵)

## 读写接口用例

**在哪里执行**

- 在工作台根目录按要检查的行为选择并复制一个代码块。各条命令显式选择点字段主题，可在使用其他默认主题的工作副本中直接复制[^topic-defaults]。
- 每条命令用完整的 GoogleTest 用例名筛选。在 QEMU（仿真器）中运行启用显式 RVV 的测试驱动。用 `[ RUN      ]` 核对用例名，用 `[  PASSED  ] 1 test.` 和最终的 `[PASS] verify` 核对结果。筛选未匹配到用例时，验证报错[^topic-verify]。

## 按行为选择

### 字段偏移与索引范围

**PointXYZ 的 x、y、z 字段偏移**[^field-offsets]

同一源码还在编译时核对字段组，包含合法的 Z 与 intensity、法线与曲率，以及缺 Z、整型标签、逆序和不相邻的四个字段。编译检查另覆盖未注册的具名成员及紧凑记录。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointTraits.ReportsFieldOffsetsOfTheQueriedPointType
```

**原云点数的 U32 保守界限**[^index-offset-bound]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointTraits.BoundsTheIndexedOffsetRepresentation
```

### 三字段加载与写回

**跨步加载 xyz，逐通道核对**[^strided-load3]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.StridedThreeFieldLoadReadsEveryLane
```

**单倍寄存器组的三字段跨步读取**[^strided-load3-m1]

每行有五个数。按第 1、2、3 列读取相邻字段，再用第 1、3、4 列和第 3、2、1 列检查间隔和倒序。列号从 0 开始。17 行数据包含短尾批。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.StridedThreeFieldLoadM1
```

**反向索引加载 xyz，逐通道核对源点**[^indexed-load3]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedThreeFieldLoadReadsEveryLane
```

**按字段标签读取法线和有间隔的 XYZ**[^indexed-load3]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedThreeFieldLoadUsesFieldTags
```

**反向索引写回 xyz，保留 intensity**[^indexed-store3]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedThreeFieldScatterStoreUsesPermutationAndTail
```

**反向索引读写法线三分量**[^indexed-normal3]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedNormalFieldsUsePermutationAndTail
```

**跨步写回 xyz，保留 intensity**[^strided-store3]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.StridedThreeFieldStoreWritesEveryLane
```

### 按字段标签读写

**按 intensity 字段标签跨步读写**[^intensity-field]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.NamedFloatFieldRoundTrips
```

**按 normal_y 字段标签跨步读写**[^normal-field]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.NamedNormalFieldStridedLoadAndStoreUseFieldTags
```

**按 curvature 字段标签索引读写**[^curvature-indexed]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.NamedFieldIndexedLoadAndScatterStoreUsePointOffsets
```

### 四字段、连续和掩码存储

**跨步写回 xyz 和 intensity 四个字段**[^strided-store4]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.StridedFourFieldStoreWritesEveryField
```

**反向索引写回 xyz 和 intensity 四个字段**[^indexed-store4]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedFourFieldScatterStoreUsesPermutationAndTail
```

**三、四字段的独立数组与交错数组存储**[^contiguous-store]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.ContiguousStoreFamiliesWriteThreeAndFourFields
```

**掩码写回 x，保留未选中通道**[^masked-store]

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.MaskedStridedStorePreservesUnselectedLanes
```

## 完整验证

- `make list-tests` 列出各项对应的源文件。去掉 `TEST_FILTER` 后，`make verify` 依次运行普通侧 2 项字段特征、显式侧 2 项字段特征和 14 项读写检查。每次执行的测试日志按构建模式和分组命名[^topic-verify]。[结果目录](run-command.md#产物与定位)
- `compile_api.cpp` 的静态断言与模板实例化随 `make build` 检查。输入和判定的推演见点字段测试教程[^compile-api]<sup>,</sup>[^test-tutorial]。

## 参考资料

[^topic-defaults]: [工作台的默认主题配置](../../../../config/default.mk)
[^topic-verify]: [主题的用例清单、筛选规则与 QEMU 入口](../Makefile)
[^field-offsets]: [test_field_offsets.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_field_offsets.cpp.md)
[^index-offset-bound]: [test_index_offset_bound.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_index_offset_bound.cpp.md)
[^strided-load3-m1]: [m1 三种布局的逐通道检查](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_load3_m1.cpp.md)
[^strided-load3]: [test_strided_load3.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_load3.cpp.md)
[^indexed-load3]: [test_indexed_load3.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_indexed_load3.cpp.md)
[^indexed-store3]: [test_indexed_store3.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_indexed_store3.cpp.md)
[^indexed-normal3]: [test_indexed_normal3.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_indexed_normal3.cpp.md)
[^strided-store3]: [test_strided_store3.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_store3.cpp.md)
[^intensity-field]: [test_intensity_field.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_intensity_field.cpp.md)
[^normal-field]: [test_normal_field.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_normal_field.cpp.md)
[^curvature-indexed]: [test_curvature_indexed.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_curvature_indexed.cpp.md)
[^strided-store4]: [test_strided_store4.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_strided_store4.cpp.md)
[^indexed-store4]: [test_indexed_store4.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_indexed_store4.cpp.md)
[^contiguous-store]: [test_contiguous_store.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_contiguous_store.cpp.md)
[^masked-store]: [test_masked_store.cpp 的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/case/test_masked_store.cpp.md)
[^compile-api]: [点字段接口编译检查的说明](../../../../doc/mirror/topic/common/rvv-point-kernel/test/src/compile_api.cpp.md)
[^test-tutorial]: [点字段测试的数据与判定](../../../../doc/topic/common/rvv-point-kernel/tutorial.md)
