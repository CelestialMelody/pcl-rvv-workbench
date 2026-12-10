# curvature 字段标签的索引读写测试

**输入与判定**

- 37 个 `PointXYZINormal` 按块内反向排列点编号，再把编号换成点字节偏移。加载和散写共用同一偏移表，由 `pcl::fields::curvature` 选择点内曲率字段[^point-data]。
- 对加载值加 20，再按相同偏移读回。例如第 3 号点的曲率从 4.4 变为 24.4。
- 下面摘录用例的判定[^test-source]。

```cpp
const std::size_t point = i + vl - 1 - lane;
EXPECT_FLOAT_EQ(values[lane], static_cast<float>(point) + 21.4f);
EXPECT_FLOAT_EQ(points[point].normal_x, static_cast<float>(point) + 1.1f);
EXPECT_FLOAT_EQ(points[point].normal_y, static_cast<float>(point) + 1.2f);
```

- `values[lane]` 与目标点的预期曲率比较。相邻的 `normal_x`、`normal_y` 直接从目标点读取，第 3 号点仍应为 4.1 和 4.2。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.NamedFieldIndexedLoadAndScatterStoreUsePointOffsets
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_curvature_indexed.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
