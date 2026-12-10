# 三字段跨步写回测试

**输入与判定**

- 将 64 个 `PointXYZI` 分块，以 `sizeof(PointXYZI)` 跨到下一点。用成员偏移选择 x、y、z，分别写入广播常量 1000、2000、3000[^point-data]。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_FLOAT_EQ(points[i + lane].x, 1000.0f);
EXPECT_FLOAT_EQ(points[i + lane].y, 2000.0f);
EXPECT_FLOAT_EQ(points[i + lane].z, 3000.0f);
EXPECT_FLOAT_EQ(points[i + lane].intensity, static_cast<float>(i + lane) + 0.75f);
```

- 三个坐标从目标点直接读取。强度随点号变化，例如第 3 号点仍应为 3.75，最后一条能识别超出三字段范围的写入。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.StridedThreeFieldStoreWritesEveryLane
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_strided_store3.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
