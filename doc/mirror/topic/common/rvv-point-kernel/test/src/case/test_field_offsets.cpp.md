# PointXYZ 的字段偏移

**输入与判定**

- 对 `PointXYZ` 查询已注册的 x、y、z 字段偏移。测试用 C++ 的 `offsetof` 独立取得同一类型的成员位置。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_EQ(pcl::rvv::RVVXYZAoSFloatLayout<pcl::PointXYZ>::kX,
          offsetof(pcl::PointXYZ, x));
EXPECT_EQ(pcl::rvv::RVVXYZAoSFloatLayout<pcl::PointXYZ>::kY,
          offsetof(pcl::PointXYZ, y));
EXPECT_EQ(pcl::rvv::RVVXYZAoSFloatLayout<pcl::PointXYZ>::kZ,
          offsetof(pcl::PointXYZ, z));
```

- 三个结果各与对应成员比较。即使 x 的值正确，登记的 y 偏移若落在 z 上，第二项也会失败。
- 同一文件的静态断言检查 `rvv_point_traits.h` 副本中的字段组，核对法线与曲率、Z 与 intensity 可按对齐的 float 字段访问。缺少字段或要求整型标签时，检查返回假值。[字段组检查](../../../patch/v1/rvv_point_traits.h.patch.md)

**单项运行**

- 在工作台根目录复制执行。指定用例名时运行启用显式 RVV 的测试驱动。运行完整验证时，这项检查也在关闭显式 RVV 的驱动中执行。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointTraits.ReportsFieldOffsetsOfTheQueriedPointType
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_field_offsets.cpp)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
