# 32 位字节偏移的原云点数上界

**输入与判定**

- 将点编号乘以点大小得到字节偏移。用无符号 32 位整数能表示的最大值除以 `sizeof(PointXYZ)`，得到用例独立计算的上界。
- 下面摘录用例的判定[^test-source]。

```cpp
  constexpr std::size_t limit =
      std::numeric_limits<std::uint32_t>::max() / sizeof(pcl::PointXYZ);
  EXPECT_TRUE(pcl::rvv::offsetsFitU32<pcl::PointXYZ>(0));
  EXPECT_TRUE(pcl::rvv::offsetsFitU32<pcl::PointXYZ>(limit));
  EXPECT_FALSE(pcl::rvv::offsetsFitU32<pcl::PointXYZ>(limit + 1));
  EXPECT_FALSE(pcl::rvv::offsetsFitU32<pcl::PointNormal>(limit));
```

- `PointNormal` 的点步长更大，同样的字节范围能覆盖的点数更少。最后一项检查这个大小关系，所有判断只需要类型布局与原云点数。

**单项运行**

- 在工作台根目录复制执行。指定用例名时运行启用显式 RVV 的测试驱动。运行完整验证时，这项检查也在关闭显式 RVV 的驱动中执行。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointTraits.BoundsTheIndexedOffsetRepresentation
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_index_offset_bound.cpp)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
