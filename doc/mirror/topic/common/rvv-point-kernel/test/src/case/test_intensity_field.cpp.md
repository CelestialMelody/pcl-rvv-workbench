# intensity 字段标签的跨步读写测试

**输入与判定**

- `makePoints(64)` 生成 64 个 `PointXYZI`。每块以点大小为步长，由 `pcl::fields::intensity` 选中强度字段[^point-data]。
- 加载结果加 1 后写回，再用同一标签加载结果到 `values`。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_FLOAT_EQ(values[lane], static_cast<float>(i + lane) + 1.75f);
```

- 第 3 号点初始强度为 3.75，重读应得到 4.75。漏写该点时，这条比较会得到 3.75 并失败。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.NamedFloatFieldRoundTrips
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_intensity_field.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
