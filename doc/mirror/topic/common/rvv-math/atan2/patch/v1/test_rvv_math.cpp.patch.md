# atan2 原生测试增量

[原补丁](../../../../../../../../topic/common/rvv-math/atan2/patch/v1/test_rvv_math.cpp.patch) · [运行与日志](../../../../../../../../topic/common/rvv-math/atan2/doc/test-command.md#直接运行-pcl-原生测试)

`make verify-pcl TOPIC=common/rvv-math/atan2 TOPIC_VERSION=v1` 在已有原生测试源中添加批处理辅助函数与三项测试。同比缩小两个分量时，方向应保持不变。

```cpp
EXPECT_EQ(angles[0], angles[1]);
EXPECT_EQ(angles[0], angles[2]);
```

三列结果依次对应单位幅值、1e−30 和最小次正规分量的同一方向。其他用例检查轴、符号零、无穷、NaN 和跨批输出。补丁在插入处保留前一个测试中的具体断言，避免只凭相同的闭括号误判已接入状态。原有用例不变。
