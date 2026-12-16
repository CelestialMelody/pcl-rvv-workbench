# 旋转抵消与有限性测试

本文件由主题 `make verify` 编译，并通过公开矩阵入口检查 15、16 和 17 点。

- 两项用例分别使用 2²⁶ 和 2¹²⁷ 坐标构造互相抵消的旋转项。
- 两项用例的抵消轴分别应得到 `1` 和有限的 `1.5 × 2¹²⁷`。
- 矩阵前三行循环移动，使三个坐标轴都经过相同断言。
- 异地和原地调用均分别验证两个复制标志。

```cpp
EXPECT_EQ(result[i].data[canceling_axis], translation);
EXPECT_EQ(result[i].data[sum_axis], sum);
EXPECT_EQ(result[i].data[unchanged_axis], input[i].z);
```

`TEST_FILTER=TransformNumericOrder.*` 在默认的两种模式下各通过 2 项。对提前加平移的实现（`TOPIC_VERSION=v2`）使用同一筛选条件，可复现小平移丢失和中间值溢出。

[原文件](../../../../../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_numeric_order.cpp) · [复跑命令](../../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md#旋转抵消与有限性)
