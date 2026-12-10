# normal_y 字段标签的跨步读写测试

**输入与判定**

- 37 个 `PointXYZINormal` 以点大小跨步。用 `pcl::fields::normal_y` 加载，向每个通道加 10，再按同一字段标签写回并重读[^point-data]。
- 第 3 号点的 `normal_y` 由 4.2 更新为 14.2。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_FLOAT_EQ(values[lane], static_cast<float>(point) + 11.2f);
EXPECT_FLOAT_EQ(points[point].normal_x, static_cast<float>(point) + 1.1f);
EXPECT_FLOAT_EQ(points[point].curvature, static_cast<float>(point) + 1.4f);
```

- 第一条核对重读值。后两条独立读取点内的 `normal_x` 和 `curvature`，确认这个例子里它们仍为 4.1 和 4.4。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.NamedNormalFieldStridedLoadAndStoreUseFieldTags
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_normal_field.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
