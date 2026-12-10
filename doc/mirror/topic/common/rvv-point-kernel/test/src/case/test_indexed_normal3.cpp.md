# 法线三字段索引读写测试

**输入与判定**

- `makeNormalPoints(37)` 生成 `PointXYZINormal`，其中第 `p` 号点的三个法线分量为 `p + 1.1`、`p + 1.2`、`p + 1.3`。读写沿同一份块内反向偏移，先逐通道核对加载结果，再写回[^point-data]。
- 写入值取 4000、5000、6000 分别加 `i + lane`。例如 `i=0`、`vl=16` 时，通道 1 对应第 14 号点，写回值为 4001、5001、6001。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_FLOAT_EQ(points[point].normal_x, 4000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(points[point].normal_y, 5000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(points[point].normal_z, 6000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(points[point].x, static_cast<float>(point) + 0.1f);
EXPECT_FLOAT_EQ(points[point].curvature, static_cast<float>(point) + 1.4f);
```

- 写回后读取目标点成员。前三条核对法线与通道的对应，后两条核对 x 和曲率仍为初值，例如第 14 号点对应 14.1 和 15.4。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedNormalFieldsUsePermutationAndTail
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_indexed_normal3.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
