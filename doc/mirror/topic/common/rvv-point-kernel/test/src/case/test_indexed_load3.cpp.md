# 三字段索引加载测试

**输入与判定**

- 输入是 `makePoints(37)` 生成的 `PointXYZI` 数组。每块从末点向首点取索引，转成相对整个点数组起始地址的字节偏移[^point-data]。
- 若一块从 `i=0` 开始且实际向量长度 `vl=16`，第 0 个通道应读第 15 号点。它的 xyz 是 15、15.25、15.5。
- 下面摘录用例的判定[^test-source]。

```cpp
const std::size_t source = i + vl - 1 - lane;
EXPECT_FLOAT_EQ(xs[lane], points[source].x);
EXPECT_FLOAT_EQ(ys[lane], points[source].y);
EXPECT_FLOAT_EQ(zs[lane], points[source].z);
```

- 加载后将三个向量读回标量数组。逐通道按源点成员核对，顺序误用第 0 号点时，三条比较都会失败。末块也按实际 `vl` 计算源点。

- `IndexedThreeFieldLoadUsesFieldTags` 通过 `Fields<PointT, Field0, Field1, Field2>` 检查字段对齐，将三个注册偏移交给 `pcl::rvv_load::indexed_load3_f32m2`。用索引 `[1,0,1]` 检查每个通道，包括重复点号。输入一组连续法线和一组 X、Y 之间带空位的坐标，分别验证分段和逐字段读取的结果。[公共加载实现](../../../patch/v1/rvv_point_load.hpp.patch.md)

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.IndexedThreeFieldLoadReadsEveryLane
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_indexed_load3.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
