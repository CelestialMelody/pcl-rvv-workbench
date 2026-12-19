# 绘制前的顶点整理

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

顶点、颜色均在主机侧构造，按源记录顺序检查传给绘制阶段的两份数组。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `simulation::PolygonMeshModel::PolygonMeshModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L113) · 推荐优化

消息解包后每个长面有独立顶点表，彩色分支可并行扩宽并除以 255，无色分支写固定红色。

**批量操作**　按面下标聚集坐标并展开四通道颜色。

**相关计算**　[`fromPCLPointCloud2`](../../common/analysis/layout.md#frompclpointcloud2)。

**验收**　对照长面、重复顶点、短三角面、两种颜色分支与 alpha，计入逐面分配和解包。

## `simulation::PointCloudModel::PointCloudModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L205) · 推荐优化

在绘制前已有整云 XYZRGB，主机逐点拆出三坐标并将颜色除以 255，输出两组连续数组。

遍历范围见 `i < pc->size()`。

从点记录拆出坐标并归一化 RGB。

同一点一次读取生成三通道坐标和四通道颜色，跨点并行转换及除以 255。

**批量操作**　从点记录拆出坐标并归一化 RGB。

**验收**　与普通实现逐项对照，核对颜色端点、常量 alpha 与缓冲长度。

## 本页定义

`simulation/src/model.cpp`

- [`pcl::simulation::PolygonMeshModel::PolygonMeshModel(GLenum mode, pcl::PolygonMesh::Ptr plg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L113)，代表函数。
- [`pcl::simulation::PointCloudModel::PointCloudModel( GLenum mode, pcl::PointCloud<pcl::PointXYZRGB>::Ptr pc)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/simulation/src/model.cpp#L205)，代表函数。
