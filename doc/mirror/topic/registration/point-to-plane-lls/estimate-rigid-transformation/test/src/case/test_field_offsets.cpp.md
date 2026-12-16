# 核对注册坐标和法线的偏移

测试在坐标前、坐标之间或法线之间放入数值 100，以暴露错误的起始地址或连续加载[^source]。

```cpp
checkOffsets<OffsetSource, GappedTarget>();
checkOffsets<GappedSource, pcl::PointNormal>();
```

使用 129 对点和已知小转角、平移验证矩阵。向量模式还要求内部求解直接成功并返回与公开入口相同的矩阵。[复跑入口](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#字段偏移)

## 参考资料

[^source]: [原文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_field_offsets.cpp)
