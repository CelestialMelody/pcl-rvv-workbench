# 有限点对的累加溢出测试

第一个用例放大两侧相同的坐标，使系数矩阵超过单精度累加范围。第二个用例用大平移单独超过右端向量的旧累加范围。第三个用例让源、目标的 x 坐标之差超出单精度范围，验证分开投影能避免坐标差溢出[^source]。

```cpp
EXPECT_EQ(equation.accepted_points, 68u);
EXPECT_TRUE(equation.ata.allFinite());
EXPECT_EQ(equation.atb(3), 0x1p132);
```

双精度累加版的前两个用例在方程中保留有限的贡献，公开结果分别为单位矩阵和已知平移。第三个用例验证先投影后得到有限右端并恢复已知矩阵。[复跑入口](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#方程溢出回退)

## 参考资料

[^source]: [原文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_finite_range.cpp)
