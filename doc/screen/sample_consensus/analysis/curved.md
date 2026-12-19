# 曲面最近点与残差

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

模型参数固定时可跨样本计算局部坐标，迭代或归一化必须保留退化输入分支。

核对投影点、轴上点、法向近平行和最接近阈值的残差。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `SampleConsensusModelEllipse3D::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L246) · 暂缓优化

逐点角度搜索会分叉且三角函数实现未明。

源码中的遍历范围为 `*indices_`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　跨点批算椭圆局部变换和最近点候选。

**复筛**　统计 dvec2ellipse 内各点迭代路径并验证角度函数误差和最优位置一致性。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `SampleConsensusModelEllipse3D::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L310) · 暂缓优化

逐点角度搜索会分叉且三角函数实现未明。

源码中的遍历范围为 `*indices_`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　跨点批算椭圆局部变换和最近点候选。

**复筛**　统计 dvec2ellipse 内各点迭代路径并验证角度函数误差和最优位置一致性。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `SampleConsensusModelEllipse3D::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L375) · 暂缓优化

逐点角度搜索会分叉且三角函数实现未明。

源码中的遍历范围为 `*indices_`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　跨点批算椭圆局部变换和最近点候选。

**复筛**　统计 dvec2ellipse 内各点迭代路径并验证角度函数误差和最优位置一致性。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `SampleConsensusModelEllipse3D::projectPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L465) · 暂缓优化

逐点角度搜索会分叉且三角函数实现未明。

源码中的主要遍历范围为 `i < projected_points.size()`、`inliers`、`i < inliers.size()`。

比较复制全云后按原下标覆写和只生成内点云两条路径，重复下标的写入顺序不得变化。

**批量操作**　跨点批算椭圆局部变换和最近点候选。

**复筛**　统计 dvec2ellipse 内各点迭代路径并验证角度函数误差和最优位置一致性。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `SampleConsensusModelTorus::getDistancesToModel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L274) · 推荐优化

共享环面投影以外，入口还要按点生成残差、判阈值或回写字段，按各自输出验收。

源码中的遍历范围为 `i < indices_->size()`。

该入口按样本顺序写满距离向量，需要给每一个位置保留结果，不能直接复用阈值筛选的跳过规则。

**批量操作**　批量求环面最近点并形成误差。

**相关计算**　[`SampleConsensusModelTorus::projectPointToTorus`](normal.md#sampleconsensusmodeltorusprojectpointtotorus)。

**验收**　保留法向分母分支，选择和计数比较平方量，输出距离及选中误差取根。

## `SampleConsensusModelTorus::selectWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L301) · 推荐优化

共享环面投影以外，入口还要按点生成残差、判阈值或回写字段，按各自输出验收。

源码中的遍历范围为 `i < indices_->size()`。

按每块掩码的命中数推进写指针，对下标和 error_sqr_dists_ 同步压缩，单查两者在零命中和验模失败后的状态。

**批量操作**　批量求环面最近点并形成误差。

**相关计算**　[`SampleConsensusModelTorus::projectPointToTorus`](normal.md#sampleconsensusmodeltorusprojectpointtotorus)。

**验收**　保留法向分母分支，选择和计数比较平方量，输出距离及选中误差取根。

## `SampleConsensusModelTorus::countWithinDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L336) · 推荐优化

共享环面投影以外，入口还要按点生成残差、判阈值或回写字段，按各自输出验收。

源码中的遍历范围为 `i < indices_->size()`。

只累加每批命中位数，最后与逐点计数比较，不引入选择入口的写回成本。

**批量操作**　批量求环面最近点并形成误差。

**相关计算**　[`SampleConsensusModelTorus::projectPointToTorus`](normal.md#sampleconsensusmodeltorusprojectpointtotorus)。

**验收**　保留法向分母分支，选择和计数比较平方量，输出距离及选中误差取根。

## `internal::optimizeModelCoefficientsEllipse3D::Ellipse3DOptimizationFunctor::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_ellipse3d.cpp#L26) · 暂缓优化

逐点角度搜索会分叉且三角函数实现未明。

源码中的遍历范围为 `i < values()`。

**批量操作**　跨点批算椭圆局部变换和最近点候选。

**复筛**　统计 dvec2ellipse 内各点迭代路径并验证角度函数误差和最优位置一致性。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## 本页定义

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelEllipse3D<PointT>::getDistancesToModel (const Eigen::VectorXf &model_coefficients, std::vector<double> &distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L246)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelEllipse3D<PointT>::selectWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold, Indices &inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L310)，代表函数。
- [`template <typename PointT> std::size_t pcl::SampleConsensusModelEllipse3D<PointT>::countWithinDistance ( const Eigen::VectorXf &model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L375)，代表函数。
- [`template <typename PointT> void pcl::SampleConsensusModelEllipse3D<PointT>::projectPoints ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, PointCloud &projected_points, bool copy_data_fields) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L465)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::getDistancesToModel( const Eigen::VectorXf& model_coefficients, std::vector<double>& distances) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L274)，代表函数。
- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::selectWithinDistance( const Eigen::VectorXf& model_coefficients, const double threshold, Indices& inliers)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L301)，代表函数。
- [`template <typename PointT, typename PointNT> std::size_t pcl::SampleConsensusModelTorus<PointT, PointNT>::countWithinDistance( const Eigen::VectorXf& model_coefficients, const double threshold) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L336)，代表函数。

`sample_consensus/src/sac_model_ellipse3d.cpp`

- [`int pcl::internal::optimizeModelCoefficientsEllipse3D::Ellipse3DOptimizationFunctor::operator() (const Eigen::VectorXd &x, Eigen::VectorXd &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_ellipse3d.cpp#L26)，代表函数。
