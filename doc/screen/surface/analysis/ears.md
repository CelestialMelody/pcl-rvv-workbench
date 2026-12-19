# 耳切多边形判定

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

边界点的相邻关系按索引循环取得。拓扑删除仍按原顺序。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `EarClipping::isEar`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L150) · 暂缓优化

首个命中即退出，预取整批可能做多余测试。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L150)中的 `k < static_cast<int>(vertices.size())` 核对批量边界。

**批量操作**　按块测试其余顶点是否进入当前三角形。

**复筛**　记录退出位置和顶点数，长扫描占优则试，早退占优则停。

## 本页定义

`surface/src/ear_clipping.cpp`

- [`bool pcl::EarClipping::isEar (int u, int v, int w, const Indices& vertices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/src/ear_clipping.cpp#L150)，代表函数。
