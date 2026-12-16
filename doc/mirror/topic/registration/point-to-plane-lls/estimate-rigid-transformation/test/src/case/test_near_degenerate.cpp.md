# 近退化与累加尺度回归

66 对相同坐标用单位矩阵检查几乎相关的两列。两个有明显坐标偏移的 64 对用例检查同一旋转和平移问题在回退一侧和接受一侧的结果。小尺度用例检查条件良好但右端乘积极小的方程[^source]。

```cpp
constexpr float position_scale = 0x1p-74f;
constexpr float angle = 0x1p-6f;
```

小尺度用例中，绕 z 项每对贡献 $2^{-154}$，共 64 对贡献 $2^{-148}$。测试分别断言实际累加值与公开矩阵。对触发普通回退的两组还检查退出向量求解时输出的哨值未被写入。[单项复跑与历史复现](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#近退化与累加精度)

## 参考资料

[^source]: [实际测试源文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_near_degenerate.cpp)
