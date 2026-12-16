# 成对点云和已知矩阵

本头文件为测试构造源目标点对。固定种子生成坐标及法线，坐标为二分数，小转角和平移也是二分数[^source]。

```cpp
const Eigen::Vector3f q = p + rotation.cross(p) + translation;
```

对每个点积约束取这个目标坐标，线性最小二乘的解就是构造时的小转角和平移。用独立的角轴旋转组合出预期的输出矩阵。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#刚体变换矩阵)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/include/lls_fixture.hpp)
