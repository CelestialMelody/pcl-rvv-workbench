# 四字段跨步写回测试

**输入与判定**

- 37 个 `PointXYZI` 依次接收 x、y、z 和强度四个广播值。调用将实际成员偏移 `kX`、`kY`、`kZ`、`kI` 传给四字段跨步存储[^point-data]。
- `intensity` 在布局中与 z 有间隔。测试要求按实际成员位置写入。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_FLOAT_EQ(point.x, 1000.0f);
EXPECT_FLOAT_EQ(point.y, 2000.0f);
EXPECT_FLOAT_EQ(point.z, 3000.0f);
EXPECT_FLOAT_EQ(point.intensity, 4000.0f);
```

- 每块按实际向量长度逐点核对这四个成员。第四个值如果写到紧接 z 的位置，本用例会从实际强度成员读到旧值。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.StridedFourFieldStoreWritesEveryField
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_strided_store4.cpp)
[^point-data]: [点数组、输入向量与读回辅助函数](../../include/point_data.hpp.md)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
