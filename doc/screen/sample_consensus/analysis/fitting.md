# 非线性模型精化

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

求解器本身由 Eigen 控制，只改每次固定参数下的残差形成或求解前的样本整理。

对照逐点残差、最终系数、退出状态与退化样本。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `SampleConsensusModelCone::optimizeModelCoefficients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L331) · 推荐优化

求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。

源码中的遍历范围为 `inliers`。

**批量操作**　按内点下标成批拆出三个坐标数组。

**验收**　保留最少样本与模型检查，数组交给原求解器，计时含优化过程。

## `SampleConsensusModelCylinder::optimizeModelCoefficients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L268) · 推荐优化

求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。

源码中的遍历范围为 `inliers`。

**批量操作**　按内点下标成批拆出三个坐标数组。

**验收**　保留最少样本与模型检查，数组交给原求解器，计时含优化过程。

## `SampleConsensusModelEllipse3D::optimizeModelCoefficients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L430) · 推荐优化

求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。

源码中的遍历范围为 `inliers`。

**批量操作**　按内点下标成批拆出三个坐标数组。

**验收**　保留最少样本与模型检查，数组交给原求解器，计时含优化过程。

## `SampleConsensusModelSphere::optimizeModelCoefficients`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L336) · 推荐优化

求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。

源码中的遍历范围为 `inliers`。

**批量操作**　按内点下标成批拆出三个坐标数组。

**验收**　保留最少样本与模型检查，数组交给原求解器，计时含优化过程。

## `SampleConsensusModelCircle2D::OptimizationFunctor::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L267) · 推荐优化

一次求值共享参数，fvec 可顺序输出。

源码中的遍历范围为 `i < values()`。

**批量操作**　按优化器样本序批量形成残差向量。

**验收**　保留距离正负、归一化和局部坐标变换，对比迭代次数。

## `SampleConsensusModelCircle3D::OptimizationFunctor::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L234) · 推荐优化

一次求值共享参数，fvec 可顺序输出。

源码中的遍历范围为 `i < values()`。

**批量操作**　按优化器样本序批量形成残差向量。

**验收**　保留距离正负、归一化和局部坐标变换，对比迭代次数。

## `SampleConsensusModelTorus::OptimizationFunctor::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L265) · 推荐优化

一次求值共享参数，fvec 可顺序输出。

源码中的遍历范围为 `j < indices_.size()`。

**批量操作**　按优化器样本序批量形成残差向量。

**验收**　保留距离正负、归一化和局部坐标变换，对比迭代次数。

## `internal::optimizeModelCoefficientsCone::ConeOptimizationFunctor::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cone.cpp#L58) · 推荐优化

具名 Eigen 动态数组保存中间向量，分块融合可减少写回和重读，须对照普通构建的实际物化。

计算位置见[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cone.cpp#L58)。

调用位置见[`internal::optimizeModelCoefficientsCone`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cone.cpp#L42)。

数学调用先保留原精度。

若逐项调用主导，再核对实际自变量范围、特殊值、目标向量映射和误差，能保持下游判定才替换，否则只做外围运算。

**批量操作**　融合坐标差、轴向乘积和范数计算。

**验收**　残差或雅可比逐项核对，测试近轴点及归一化，比较临时数组与完整求解成本。

## `internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L60) · 推荐优化

具名 Eigen 动态数组保存中间向量，分块融合可减少写回和重读，须对照普通构建的实际物化。

计算位置见[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L60)。

调用位置见[`internal::optimizeModelCoefficientsCylinder`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L42)。

**批量操作**　融合坐标差、轴向乘积和范数计算。

**验收**　残差或雅可比逐项核对，测试近轴点及归一化，比较临时数组与完整求解成本。

## `internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::df`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L77) · 推荐优化

具名 Eigen 动态数组保存中间向量，分块融合可减少写回和重读，须对照普通构建的实际物化。

计算位置见[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L77)。

调用位置见[`internal::optimizeModelCoefficientsCylinder`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L42)。

**批量操作**　融合坐标差、轴向乘积和范数计算。

**验收**　残差或雅可比逐项核对，测试近轴点及归一化，比较临时数组与完整求解成本。

## 本页定义

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCone<PointT, PointNT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L331)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`

- [`template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L268)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelEllipse3D<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L430)，代表函数。

`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`

- [`template <typename PointT> void pcl::SampleConsensusModelSphere<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L336)，代表函数。

`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`

- [`int pcl::SampleConsensusModelCircle2D::OptimizationFunctor::operator() (const Eigen::VectorXf &x, Eigen::VectorXf &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L267)，代表函数。

`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`

- [`int pcl::SampleConsensusModelCircle3D::OptimizationFunctor::operator() (const Eigen::VectorXd &x, Eigen::VectorXd &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L234)，代表函数。

`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`

- [`int pcl::SampleConsensusModelTorus::OptimizationFunctor::operator()(const Eigen::VectorXd& xs, Eigen::VectorXd& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L265)，代表函数。

`sample_consensus/src/sac_model_cone.cpp`

- [`int pcl::internal::optimizeModelCoefficientsCone::ConeOptimizationFunctor::operator() (const Eigen::VectorXf &x, Eigen::VectorXf &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cone.cpp#L58)，代表函数。

`sample_consensus/src/sac_model_cylinder.cpp`

- [`int pcl::internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::operator() (const Eigen::VectorXf &x, Eigen::VectorXf &fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L60)，代表函数。
- [`int pcl::internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::df(const Eigen::VectorXf &x, Eigen::MatrixXf& jac) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L77)，代表函数。
