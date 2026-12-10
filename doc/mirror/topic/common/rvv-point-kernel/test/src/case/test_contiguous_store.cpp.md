# 连续与紧密打包存储测试

**输入与判定**

- 准备 37 项独立字段数组及三、四字段交错数组，初始值均为 −1。测试用 10、20、30、40 四个广播值检查两种布局。
- 独立布局的每个字段用自己的数组和点号 `point`。交错布局将同一点的字段相邻放置，下标为 `point × 字段数 + 字段号`。
- 下面摘录用例的判定[^test-source]。

```cpp
EXPECT_FLOAT_EQ(packed4[point * 4 + 0], 10.0f);
EXPECT_FLOAT_EQ(packed4[point * 4 + 1], 20.0f);
EXPECT_FLOAT_EQ(packed4[point * 4 + 2], 30.0f);
EXPECT_FLOAT_EQ(packed4[point * 4 + 3], 40.0f);
```

- 四字段交错布局中，第 2 号点的第四个值应写在 `packed4[11]`。用例也逐项核对三字段交错数组和两种独立数组。

**单项运行**

- 在工作台根目录复制执行。命令使用启用显式 RVV 的测试驱动。QEMU（指令集模拟器）中的 GoogleTest（C++ 测试框架）通过时显示用例名和 `[  PASSED  ] 1 test.`。

```bash
make verify TOPIC=common/rvv-point-kernel \
  TEST_FILTER=RVVPointLoadStore.ContiguousStoreFamiliesWriteThreeAndFourFields
```

- 点类型、向量长度和测试构建的关系见点字段测试教程[^test-tutorial]。

## 参考资料

[^test-source]: [用例源码与完整断言](../../../../../../../../topic/common/rvv-point-kernel/test/src/case/test_contiguous_store.cpp)
[^test-tutorial]: [点字段测试教程](../../../../../../../topic/common/rvv-point-kernel/tutorial.md)
