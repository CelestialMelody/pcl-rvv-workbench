# 四字段索引写回测试

**输入与判定**

- 37 个 `PointXYZI` 按块内反向索引写入。四个向量的通道值分别为 5000、6000、7000、8000 加 `i + lane`，目标地址使用该点的字节偏移[^point-data]。
- 若 `i=0`、`vl=16`，通道 1 在第 14 号点写入 5001、6001、7001、8001。四个值都从目标点本身读取来比较。
- 下面摘录用例的判定[^test-source]。

```cpp
const auto& point = points[i + vl - 1 - lane];
EXPECT_FLOAT_EQ(point.x, 5000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(point.y, 6000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(point.z, 7000.0f + static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(point.intensity, 8000.0f + static_cast<float>(i + lane));
```

- 第四条把 `intensity` 纳入判定。若通道 1 的第四个值误写到第 1 号点，第 14 号点就无法通过该项检查。各块的目标索引按实际 `vl` 生成。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedFourFieldScatterStoreUsesPermutationAndTail
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_indexed_store4.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
