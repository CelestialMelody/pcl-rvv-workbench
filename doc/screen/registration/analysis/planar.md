# 二维刚体配准

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `registration::TransformationEstimation2D::estimateRigidTransformation(迭代器)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L123) · 推荐优化

两端质心求出并复位后，角度只用相关矩阵左上四项，可按点对保序累加，省掉完整矩阵写回。

**批量操作**　按对应点生成平面相关项，省去两份去中心矩阵。

[相关矩阵](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L156)只以 H01−H10 和 H00+H11 求角。

沿用质心计算，独立验收省去中间矩阵后的差异。

**验收**　核对整云、单索引、双索引和对应表，保留质心 z 清零、atan2 参数次序、迭代器终态与平移，比较普通 Eigen 路径。

## 本页定义

`registration/include/pcl/registration/impl/transformation_estimation_2D.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L46)，构造点对迭代器后转发。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L67)，构造点对迭代器后转发。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L88)，构造点对迭代器后转发。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L110)，构造点对迭代器后转发。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimation2D<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_2D.hpp#L123)，代表函数。
