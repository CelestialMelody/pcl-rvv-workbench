# 第四分量兼容测试

输入的 `data[3]` 设为 −4，异地输出预置为 7。在 15、16、17 点上分别调用异地和原地变换，覆盖两个复制标志。

```cpp
EXPECT_EQ(output[i].data[3], 1.0f);
EXPECT_EQ(in_place[i].data[3], 1.0f);
```

默认套件包含本项，普通和 RVV 模式均要求 15、16、17 点的四种调用组合逐点写入 1。显式选择仅写 XYZ 的实现（`TOPIC_VERSION=v1`） 可复现 16 和 17 点的差异。

[原文件](../../../../../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_fourth_lane.cpp) · [复现命令](../../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
