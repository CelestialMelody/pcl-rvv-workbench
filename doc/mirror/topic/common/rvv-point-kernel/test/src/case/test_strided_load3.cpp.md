# 三字段跨步加载测试

**被测行为**

- `RVVPointLoadStore.StridedThreeFieldLoadReadsEveryLane` 从连续的 `PointXYZI` 点中加载 x、y、z。相邻两点的同一字段相隔一个点的大小，加载结果分别写入三个向量[^test-source]。

**输入与判定**

- `makePoints(64)` 生成 64 个点。在输入数组中，下标为 3 的点有三个不同的坐标值，分别为 3、3.25 和 3.5[^point-data]。
- 用例按当前向量长度 `vl` 处理一块点，将三个向量读回 `xs`、`ys`、`zs`。下面这段循环逐通道比较读回值与原点[^test-source]。

```cpp
for (std::size_t lane = 0; lane < vl; ++lane) {
  EXPECT_FLOAT_EQ(xs[lane], points[i + lane].x);
  EXPECT_FLOAT_EQ(ys[lane], points[i + lane].y);
  EXPECT_FLOAT_EQ(zs[lane], points[i + lane].z);
}
```

- 当 `i + lane == 3` 时，若加载把 x 和 y 互换，第一条断言会拿 3.25 与期望的 3 比较，第二条会拿 3 与期望的 3.25 比较。两条都失败，便能看出错在字段顺序。

**单项运行**

- 在工作台根目录执行以下命令。它会在 QEMU（指令集模拟器）中运行这个用例。成功时，GoogleTest 显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel TEST_FILTER=RVVPointLoadStore.StridedThreeFieldLoadReadsEveryLane
```

- 跨步加载如何处理不同的向量长度，可查点字段测试教程[^point-tutorial]。

## 参考资料

[^test-source]: [三字段跨步加载用例及其逐通道断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_strided_load3.cpp)
[^point-data]: [点数据构造与读回函数 `makePoints`、`readVector`](../../../../../../../../topic/common/rvv-point-kernel/test/include/point_data.hpp)
[^point-tutorial]: [跨步加载与动态向量长度](../../../../../../../topic/common/rvv-point-kernel/tutorial.md#跨步加载与动态向量长度)
