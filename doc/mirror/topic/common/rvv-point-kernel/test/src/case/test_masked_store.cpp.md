# 掩码跨步写回测试

**输入与判定**

- 37 个 `PointXYZI` 按实际向量长度分块。用块内通道号生成掩码，只把奇数通道对应的 x 写成 9000[^point-data]。
- 第一块的通道 0 保持 x 为 0，通道 1 将 x 从 1 改为 9000。每块都重新按通道号判断奇偶。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_FLOAT_EQ(point.x, lane % 2 == 1 ? 9000.0f : static_cast<float>(i + lane));
EXPECT_FLOAT_EQ(point.y, static_cast<float>(i + lane) + 0.25f);
EXPECT_FLOAT_EQ(point.z, static_cast<float>(i + lane) + 0.5f);
EXPECT_FLOAT_EQ(point.intensity, static_cast<float>(i + lane) + 0.75f);
```

- 第一条同时核对选中和未选中的 x。其余三条检查所有点的 y、z 和强度仍保持各自初值。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.MaskedStridedStorePreservesUnselectedLanes
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_masked_store.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
