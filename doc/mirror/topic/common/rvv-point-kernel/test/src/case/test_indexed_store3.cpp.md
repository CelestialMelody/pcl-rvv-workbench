# 三字段索引写回测试

**输入与判定**

- 对 37 个 `PointXYZI`，每块把三个输入向量散写到反向的目标点。`laneValues` 为同一字段的各通道生成不同值[^point-data]。
- 例如 `i=0`、`vl=16` 时，通道 0 写入第 15 号点，xyz 应为 1000、2000、3000。相邻通道写入第 14 号点，xyz 分别多 1。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_FLOAT_EQ(points[point].x, 1000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(points[point].y, 2000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(points[point].z, 3000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(points[point].intensity, static_cast<float>(point) + 0.75f);
```

- `point` 用 `i + vl - 1 - lane` 计算。若写成顺序映射，第 15 号点会收到通道 15 的值，前三条断言能识别这个错误。最后一条确保该点的强度仍是 15.75。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedThreeFieldScatterStoreUsesPermutationAndTail
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_indexed_store3.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
