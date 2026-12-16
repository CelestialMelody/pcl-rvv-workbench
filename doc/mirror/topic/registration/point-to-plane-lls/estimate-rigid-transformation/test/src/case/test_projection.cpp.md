# 用切向位移检查最终变换

这组公开调用将前 66 对点沿 x 平移 −1，末两对的目标点沿切平面移动。几何上两类约束指向同一个刚体变换[^source]。

```cpp
EXPECT_LE((translation + Vector::UnitX()).cwiseAbs().maxCoeff(), 1e-6f) << translation;
EXPECT_LE((rotation - Eigen::Matrix3f::Identity()).cwiseAbs().maxCoeff(), 1e-6f) << rotation;
```

前两项同时运行普通和向量模式，覆盖 63、64、65、68 对点。在相邻的可表示坐标上，向量模式直接调用普通迭代器作为参考，要求矩阵最大元素差不超过 `1e-4`，并确认向量求解实际成功。原来相对几何真值的断言作为独立诊断保留。[复跑入口](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#切向位移与投影精度)

## 参考资料

[^source]: [原文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_projection.cpp)
