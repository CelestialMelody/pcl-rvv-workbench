# 点云渲染的属性构造

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

保持 VTK 连接与属性次序，先确认能使用连续数据区。

对照抽样间隔、无效点、显示长度和线段方向。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `visualization::PCLVisualizer::addPointCloudNormals`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L865) · 暂缓优化

VTK 插入和连接编号可能依赖逐次返回值。

源码中的主要遍历范围为 `y < normals->height`、`x < normals->width`、`(j < nr_normals) &&(i < static_cast<vtkIdType>(cloud->size()))`。

**批量操作**　跨样本计算线段端点并成批填充。

**复筛**　核对目标数据数组能否预分配且等价恢复点号、线序和修改通知。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `visualization::PCLVisualizer::addPointCloudPrincipalCurvatures`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1005) · 暂缓优化

VTK 插入和连接编号可能依赖逐次返回值。

源码中的遍历范围为 `i < cloud->size()`。

**批量操作**　跨样本计算线段端点并成批填充。

**复筛**　核对目标数据数组能否预分配且等价恢复点号、线序和修改通知。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `visualization::PCLVisualizer::addPointCloudIntensityGradients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1109) · 暂缓优化

VTK 插入和连接编号可能依赖逐次返回值。

源码中的遍历范围为 `j < nr_gradients`。

**批量操作**　跨样本计算线段端点并成批填充。

**复筛**　核对目标数据数组能否预分配且等价恢复点号、线序和修改通知。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `visualization::PCLVisualizer::addCorrespondences(vector<int>)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1181) · 暂缓优化

VTK 插入和连接编号可能依赖逐次返回值。

源码中的遍历范围为 `corrs`。

**批量操作**　跨样本计算线段端点并成批填充。

**复筛**　核对目标数据数组能否预分配且等价恢复点号、线序和修改通知。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `visualization::PCLVisualizer::addCorrespondences(Correspondences)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1204) · 暂缓优化

VTK 插入和连接编号可能依赖逐次返回值。

源码中的遍历范围为 `i < correspondences.size()`。

**批量操作**　跨样本计算线段端点并成批填充。

**复筛**　核对目标数据数组能否预分配且等价恢复点号、线序和修改通知。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## 本页定义

`visualization/include/pcl/visualization/impl/pcl_visualizer.hpp`

- [`template <typename PointT, typename PointNT> bool pcl::visualization::PCLVisualizer::addPointCloudNormals ( const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const typename pcl::PointCloud<PointNT>::ConstPtr &normals, int level, float scale, const std::string &id, int viewport)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L865)，代表函数。
- [`template <typename PointT, typename PointNT> bool pcl::visualization::PCLVisualizer::addPointCloudPrincipalCurvatures ( const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const typename pcl::PointCloud<PointNT>::ConstPtr &normals, const pcl::PointCloud<pcl::PrincipalCurvatures>::ConstPtr &pcs, int level, float scale, const std::string &id, int viewport)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1005)，代表函数。
- [`template <typename PointT, typename GradientT> bool pcl::visualization::PCLVisualizer::addPointCloudIntensityGradients ( const typename pcl::PointCloud<PointT>::ConstPtr &cloud, const typename pcl::PointCloud<GradientT>::ConstPtr &gradients, int level, double scale, const std::string &id, int viewport)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1109)，代表函数。
- [`template <typename PointT> bool pcl::visualization::PCLVisualizer::addCorrespondences ( const typename pcl::PointCloud<PointT>::ConstPtr &source_points, const typename pcl::PointCloud<PointT>::ConstPtr &target_points, const std::vector<int> &correspondences, const std::string &id, int viewport)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1181)，代表函数。
- [`template <typename PointT> bool pcl::visualization::PCLVisualizer::addCorrespondences ( const typename pcl::PointCloud<PointT>::ConstPtr &source_points, const typename pcl::PointCloud<PointT>::ConstPtr &target_points, const pcl::Correspondences &correspondences, int nth, const std::string &id, int viewport, bool overwrite)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/include/pcl/visualization/impl/pcl_visualizer.hpp#L1204)，代表函数。
