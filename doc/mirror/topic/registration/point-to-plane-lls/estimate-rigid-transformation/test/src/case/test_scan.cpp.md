# PCL 扫描点平移测试

真实几何来自 PCL 的 `test/bun0.pcd`。对 397 个源点各用 12 个近邻拟合目标法线，再按同一下标加一段给定平移[^source]。

```cpp
normals.setInputCloud(source);
normals.setKSearch(12);
normals.compute(target);
```

每根目标法线须有限。旋转预期为单位阵，平移预期为施加的三轴偏移。最大绝对偏差超过 1e-5 会使测试失败。[复跑入口](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#刚体变换矩阵)

## 参考资料

[^source]: [原文件](../../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/test/src/case/test_scan.cpp)
