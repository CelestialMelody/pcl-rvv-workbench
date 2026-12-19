# 对应点的变换估计

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

ConstCloudIterator 可由整云、索引或对应表构造，先覆盖能直接取块的已知布局，其他迭代器按原顺序消费。

同时比较矩阵中间量和最终刚体变换，包含无效法向、退化对应和非单位权重。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `registration::TransformationEstimationDualQuaternion::estimateRigidTransformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L131) · 推荐优化

C1 与 C2 共用同一批坐标，多个积可同时形成。

源码中的主要遍历范围为 `i < npts`、`i < 3`、`j < 3`。

**批量操作**　按点对生成坐标交叉积并累计双四元数矩阵。

**验收**　保留乘积类型，检查特征求解与最后平移。

## `registration::TransformationEstimationLM::estimateRigidTransformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L218) · 推荐优化

求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。

源码中的遍历范围为 `i < nr_correspondences`。

**批量操作**　从对应记录批量抽取权重或两端下标。

**验收**　保持原字段与对应序列，计时包括后续求解。

## `registration::TransformationEstimationLM::OptimizationFunctor::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L239) · 暂缓优化

可替换的 warp 与距离函数可能依赖逐点状态。

源码中的遍历范围为 `i < values()`。

**批量操作**　跨点并行变换并写入残差。

**复筛**　核查实际注册对象能否识别为固定纯变换和无状态评分并保持调用语义。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `registration::TransformationEstimationLM::OptimizationFunctorWithIndices::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L267) · 暂缓优化

可替换的 warp 与距离函数可能依赖逐点状态。

源码中的遍历范围为 `i < values()`。

**批量操作**　跨点并行变换并写入残差。

**复筛**　核查实际注册对象能否识别为固定纯变换和无状态评分并保持调用语义。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `registration::TransformationEstimationPointToPlaneLLS::estimateRigidTransformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L166) · 推荐优化

每个对应同时贡献多个乘积，能在读入一批数据后复用各分量。

源码中的遍历范围为 `source_it.isValid() && target_it.isValid()`。

将每对样本的叉积三项与目标法向组成六分量行，分组累加 ATA 的一个三角区及 ATb，求逆和构造变换保持原路径。

**批量操作**　批量构造点到平面的六项方程并累计正规矩阵。

非有限点对同步前进。

叉积先按 float 运算再赋给 double，核对 21 个独立矩阵项和 6 个右端项。

调试日志开启才复位迭代器并重扫损失，另以同一有效点序列验收。

**验收**　对照普通求解器的有效点对、矩阵、变换、迭代器终态和调试损失，分别计时整云、子集和配对输入。

## `registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(cloud_src, cloud_tgt, correspondences)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L143) · 推荐优化

求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。

源码中的遍历范围为 `i < correspondences.size()`。

**批量操作**　从对应记录批量抽取权重或两端下标。

本重载先从 correspondences[i].weight 生成连续 Scalar 数组。

只评取权，核对一一对应及转换精度，后续迭代器求解单列。

**相关计算**　[`registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(source_it, target_it, weights_it)`](estimation.md#registrationtransformationestimationpointtoplanellsweightedestimaterigidtransformationsource_it-target_it-weights_it)。

**验收**　保持原字段与对应序列，计时包括后续求解。

## `registration::TransformationEstimationPointToPlaneLLSWeighted::estimateRigidTransformation(source_it, target_it, weights_it)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L193) · 推荐优化

每个对应同时贡献多个乘积，能在读入一批数据后复用各分量。

源码中的遍历范围为 `source_it.isValid() && target_it.isValid()`。

将每对样本的叉积三项与目标法向组成六分量行，分组累加 ATA 的一个三角区及 ATb，求逆和构造变换保持原路径。

权重先乘入目标法向并以 float 参与后续计算，跳过无效点时三个迭代器都需前进，不能只在最后给矩阵贡献乘一次权重。

**批量操作**　批量构造点到平面的六项方程并累计正规矩阵。

**验收**　检查零权、非有限点和重复对应，跳过时权重同步前进，比较正规方程及最终变换。

## `registration::TransformationEstimationPointToPlaneWeighted::estimateRigidTransformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L248) · 推荐优化

求解前已有完整对应或内点列表，可分块抽取需要的字段，分别核对布局转换和求解输出。

源码中的遍历范围为 `i < nr_correspondences`。

**批量操作**　从对应记录批量抽取权重或两端下标。

**验收**　保持原字段与对应序列，计时包括后续求解。

## `registration::TransformationEstimationPointToPlaneWeighted::OptimizationFunctor::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L276) · 暂缓优化

可替换的 warp 与距离函数可能依赖逐点状态。

源码中的遍历范围为 `i < values()`。

**批量操作**　跨点并行变换并写入残差。

**复筛**　核查实际注册对象能否识别为固定纯变换和无状态评分并保持调用语义。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `registration::TransformationEstimationPointToPlaneWeighted::OptimizationFunctorWithIndices::operator()`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L307) · 暂缓优化

可替换的 warp 与距离函数可能依赖逐点状态。

源码中的遍历范围为 `i < values()`。

**批量操作**　跨点并行变换并写入残差。

**复筛**　核查实际注册对象能否识别为固定纯变换和无状态评分并保持调用语义。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `registration::TransformationEstimationPointToPointRobust::estimateRigidTransformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L103) · 推荐优化

自适应尺度在整表共享，可省单独重读距离求最大值。

源码中的遍历范围为 `i < npts`。

**批量操作**　并行生成平方距离并合并尺度极值与权重统计。

**相关计算**　[`registration::TransformationEstimationPointToPointRobust::computeWeighted3DCentroid`](estimation.md#registrationtransformationestimationpointtopointrobustcomputeweighted3dcentroid)。

**验收**　负 sigma 使用自适应分支，逐项指数保持，检查小权重和时的均匀回退及游标复位。

## `registration::TransformationEstimationPointToPointRobust::computeWeighted3DCentroid`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L226) · 推荐优化

权重列与源或目标点按位置配对。

源码中的遍历范围为 `cloud_iterator.isValid()`。

**批量操作**　同时归约加权坐标和有效权重。

**验收**　保留 epsilon、无效点和齐次分量。

## `registration::TransformationEstimationSVD::estimateRigidTransformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L128) · 暂缓优化

其余路径已复用公共统计，单纯装列受迭代器访问方式限制。

源码中的遍历范围为 `i < npts`。

**批量操作**　分块装配 Umeyama 输入矩阵。

**复筛**　验证能否在不额外暂存的情况下从源目标游标取得两个连续块。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `registration::TransformationEstimationSymmetricPointToPlaneLLS::estimateRigidTransformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L150) · 推荐优化

每对法向独立决定符号并产生六维贡献。

源码中的遍历范围为 `source_it.isValid() && target_it.isValid()`。

同向约束开启时由法向点积符号决定和或差，以两点之和叉乘合成法向得到前三项，末端仍做 LDLT。

**批量操作**　对齐两侧法向并累计对称方程。

**验收**　核对方向开关、点积零、无效项和 LDLT 后的变换。

## 本页定义

`registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L52)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L74)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L95)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L118)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationDualQuaternion<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_dual_quaternion.hpp#L131)，代表函数。

`registration/include/pcl/registration/impl/transformation_estimation_lm.hpp`

- [`template <typename PointSource, typename PointTarget, typename MatScalar> inline void pcl::registration::TransformationEstimationLM<PointSource, PointTarget, MatScalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L218)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename MatScalar> int pcl::registration::TransformationEstimationLM<PointSource, PointTarget, MatScalar>::OptimizationFunctor::operator()(const VectorX& x, VectorX& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L239)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename MatScalar> int pcl::registration::TransformationEstimationLM<PointSource, PointTarget, MatScalar>::OptimizationFunctorWithIndices::operator()(const VectorX& x, VectorX& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_lm.hpp#L267)，代表函数。

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L51)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L73)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L96)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L120)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp#L166)，代表函数。

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L50)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L80)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L111)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L143)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPlaneLLSWeighted<PointSource, PointTarget, Scalar>::estimateRigidTransformation( ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, typename std::vector<Scalar>::const_iterator& weights_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls_weighted.hpp#L193)，代表函数。

`registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp`

- [`template <typename PointSource, typename PointTarget, typename MatScalar> inline void pcl::registration::TransformationEstimationPointToPlaneWeighted<PointSource, PointTarget, MatScalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L248)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename MatScalar> int pcl::registration::TransformationEstimationPointToPlaneWeighted< PointSource, PointTarget, MatScalar>::OptimizationFunctor::operator()(const VectorX& x, VectorX& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L276)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename MatScalar> int pcl::registration::TransformationEstimationPointToPlaneWeighted< PointSource, PointTarget, MatScalar>::OptimizationFunctorWithIndices::operator()(const VectorX& x, VectorX& fvec) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_weighted.hpp#L307)，代表函数。

`registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L23)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L45)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L67)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L90)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L103)，代表函数。
- [`template <typename PointSource, typename PointTarget, typename Scalar> template <typename PointT> inline unsigned int pcl::registration::TransformationEstimationPointToPointRobust<PointSource, PointTarget, Scalar>::computeWeighted3DCentroid(ConstCloudIterator<PointT>& cloud_iterator, const Eigen::Matrix<Scalar, Eigen::Dynamic, 1>& weights, Eigen::Matrix<Scalar, 4, 1>& centroid) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_point_to_point_robust.hpp#L226)，代表函数。

`registration/include/pcl/registration/impl/transformation_estimation_svd.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L51)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L72)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L93)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L115)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSVD<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_svd.hpp#L128)，代表函数。

`registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp`

- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L47)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L69)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::Indices& indices_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Indices& indices_tgt, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L92)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(const pcl::PointCloud<PointSource>& cloud_src, const pcl::PointCloud<PointTarget>& cloud_tgt, const pcl::Correspondences& correspondences, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L116)，参数适配或转发，共用同一结果。
- [`template <typename PointSource, typename PointTarget, typename Scalar> inline void pcl::registration::TransformationEstimationSymmetricPointToPlaneLLS<PointSource, PointTarget, Scalar>::estimateRigidTransformation(ConstCloudIterator<PointSource>& source_it, ConstCloudIterator<PointTarget>& target_it, Matrix4& transformation_matrix) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/include/pcl/registration/impl/transformation_estimation_symmetric_point_to_plane_lls.hpp#L150)，代表函数。
