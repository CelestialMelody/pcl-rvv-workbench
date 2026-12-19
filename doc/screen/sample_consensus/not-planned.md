# 不做优化

本组共 288 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## sample_consensus/include/pcl/sample_consensus/impl/prosac.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template<typename PointT> bool pcl::ProgressiveSampleConsensus<PointT>::computeModel (int debug_verbosity_level)` | [`sample_consensus/include/pcl/sample_consensus/impl/prosac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/prosac.hpp#L55) | — | 循环围绕 `sort` 的逐项结果组织，未识别出可单独合批的后处理。 |

## sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::RandomSampleConsensus<PointT>::computeModel (int)` | [`sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/ransac.hpp#L56) | — | 采样和最佳模型更新串行，逐点内点数交给模型的 countWithinDistance。 |

## sample_consensus/include/pcl/sample_consensus/impl/rransac.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::RandomizedRandomSampleConsensus<PointT>::computeModel (int debug_verbosity_level)` | [`sample_consensus/include/pcl/sample_consensus/impl/rransac.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/rransac.hpp#L47) | — | 抽样依赖当前模型和预检结果，全量统计交给模型实现。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelCircle2D<PointT>::isSampleGood(const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L49) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> bool pcl::SampleConsensusModelCircle2D<PointT>::computeModelCoefficients (const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L80) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::SampleConsensusModelCircle2D<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L323) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> bool pcl::SampleConsensusModelCircle2D<PointT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L421) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |
| `template <typename PointT> bool pcl::SampleConsensusModelCircle2D<PointT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle.hpp#L449) | — | 本层调用 `isModelValid`，没有独立的批量读写。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelCircle3D<PointT>::isSampleGood ( const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L49) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> bool pcl::SampleConsensusModelCircle3D<PointT>::computeModelCoefficients (const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L78) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::SampleConsensusModelCircle3D<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L279) | — | 仅把少量模型系数转回浮点，残差在独立回调中计算。 |
| `template <typename PointT> bool pcl::SampleConsensusModelCircle3D<PointT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L418) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |
| `template <typename PointT> bool pcl::SampleConsensusModelCircle3D<PointT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_circle3d.hpp#L464) | — | 本层调用 `isModelValid`，没有独立的批量读写。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelCone<PointT, PointNT>::isSampleGood(const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L47) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelCone<PointT, PointNT>::computeModelCoefficients ( const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L59) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelCone<PointT, PointNT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L471) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |
| `template <typename PointT, typename PointNT> double pcl::SampleConsensusModelCone<PointT, PointNT>::pointToAxisDistance ( const Eigen::Vector4f &pt, const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L514) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelCone<PointT, PointNT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cone.hpp#L524) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelCylinder<PointT, PointNT>::isSampleGood (const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L49) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelCylinder<PointT, PointNT>::computeModelCoefficients ( const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L74) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelCylinder<PointT, PointNT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L400) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |
| `template <typename PointT, typename PointNT> double pcl::SampleConsensusModelCylinder<PointT, PointNT>::pointToLineDistance ( const Eigen::Vector4f &pt, const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L425) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT, typename PointNT> void pcl::SampleConsensusModelCylinder<PointT, PointNT>::projectPointToCylinder ( const Eigen::Vector4f &pt, const Eigen::VectorXf &model_coefficients, Eigen::Vector4f &pt_proj) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L435) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelCylinder<PointT, PointNT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_cylinder.hpp#L453) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelEllipse3D<PointT>::isSampleGood ( const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L21) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> bool pcl::SampleConsensusModelEllipse3D<PointT>::computeModelCoefficients (const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L49) | — | 按 `i < static_cast<size_t>(eigvals.size())` 调用 `normalized`，暂未识别出可省去的独立数值操作或数据重排。 |
| `template <typename PointT> bool pcl::SampleConsensusModelEllipse3D<PointT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L613) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |
| `template <typename PointT> bool pcl::SampleConsensusModelEllipse3D<PointT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_ellipse3d.hpp#L671) | — | 本层调用 `isModelValid`，没有独立的批量读写。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelLine<PointT>::isSampleGood (const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L50) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::SampleConsensusModelLine<PointT>::computeModelCoefficients ( const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L75) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::SampleConsensusModelLine<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L202) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> bool pcl::SampleConsensusModelLine<PointT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_line.hpp#L324) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_parallel_plane.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelNormalParallelPlane<PointT, PointNT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_parallel_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_parallel_plane.hpp#L47) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelParallelLine<PointT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_line.hpp#L92) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelParallelPlane<PointT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_parallel_plane.hpp#L91) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelPerpendicularPlane<PointT>::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_perpendicular_plane.hpp#L92) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelPlane<PointT>::isSampleGood (const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L50) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT> bool pcl::SampleConsensusModelPlane<PointT>::computeModelCoefficients ( const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L80) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::SampleConsensusModelPlane<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L311) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> bool pcl::SampleConsensusModelPlane<PointT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_plane.hpp#L449) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelRegistration<PointT>::isSampleGood (const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L47) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::SampleConsensusModelRegistration<PointT>::computeModelCoefficients (const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L68) | — | 循环只覆盖固定少量元素，例如 `i < 3`，缺少可直接展开的长批次。 |
| `template <typename PointT> void pcl::SampleConsensusModelRegistration<PointT>::optimizeModelCoefficients (const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration.hpp#L252) | — | 循环围绕 `find` 的逐项结果组织，未识别出可单独合批的后处理。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelRegistration2D<PointT>::isSampleGood (const Indices&samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_registration_2d.hpp#L44) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelSphere<PointT>::isSampleGood (const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L47) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::SampleConsensusModelSphere<PointT>::computeModelCoefficients ( const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L59) | — | 循环只覆盖固定少量元素，例如 `i < 4`，缺少可直接展开的长批次。 |
| `template <typename PointT> bool pcl::SampleConsensusModelSphere<PointT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_sphere.hpp#L456) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> bool pcl::SampleConsensusModelStick<PointT>::isSampleGood (const Indices &samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L50) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> bool pcl::SampleConsensusModelStick<PointT>::computeModelCoefficients ( const Indices &samples, Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L72) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> void pcl::SampleConsensusModelStick<PointT>::optimizeModelCoefficients ( const Indices &inliers, const Eigen::VectorXf &model_coefficients, Eigen::VectorXf &optimized_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L248) | — | 已有容器或块内存操作，未找到额外的跨元素算术。 |
| `template <typename PointT> bool pcl::SampleConsensusModelStick<PointT>::doSamplesVerifyModel ( const std::set<index_t> &indices, const Eigen::VectorXf &model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_stick.hpp#L374) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |

## sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelTorus<PointT, PointNT>::isSampleGood( const Indices& samples) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L52) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `float crossDot(const Eigen::Vector3f& v1, const Eigen::Vector3f& v2, const Eigen::Vector3f& v3)` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L88) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelTorus<PointT, PointNT>::computeModelCoefficients( const Indices& samples, Eigen::VectorXf& model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L96) | — | 循环围绕 `solve` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `template <typename PointT, typename PointNT> void pcl::SampleConsensusModelTorus<PointT, PointNT>::optimizeModelCoefficients( const Indices& inliers, const Eigen::VectorXf& model_coefficients, Eigen::VectorXf& optimized_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L364) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelTorus<PointT, PointNT>::doSamplesVerifyModel( const std::set<index_t>& indices, const Eigen::VectorXf& model_coefficients, const double threshold) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L534) | — | 按有序样本集逐项检查，首个失败即退出，完整索引评分另有模型入口。 |
| `template <typename PointT, typename PointNT> bool pcl::SampleConsensusModelTorus<PointT, PointNT>::isModelValid( const Eigen::VectorXf& model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/impl/sac_model_torus.hpp#L554) | — | 本层调用 `isModelValid`，没有独立的批量读写。 |

## sample_consensus/include/pcl/sample_consensus/lmeds.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::LeastMedianSquares::LeastMedianSquares (const SampleConsensusModelPtr &model)` | [`sample_consensus/include/pcl/sample_consensus/lmeds.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/lmeds.h#L78) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `pcl::LeastMedianSquares::LeastMedianSquares (const SampleConsensusModelPtr &model, double threshold)` | [`sample_consensus/include/pcl/sample_consensus/lmeds.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/lmeds.h#L89) | — | 仅更新 `max_iterations_`，无逐项遍历。 |

## sample_consensus/include/pcl/sample_consensus/mlesac.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::MaximumLikelihoodSampleConsensus::MaximumLikelihoodSampleConsensus (const SampleConsensusModelPtr &model)` | [`sample_consensus/include/pcl/sample_consensus/mlesac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/mlesac.h#L78) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `pcl::MaximumLikelihoodSampleConsensus::MaximumLikelihoodSampleConsensus (const SampleConsensusModelPtr &model, double threshold)` | [`sample_consensus/include/pcl/sample_consensus/mlesac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/mlesac.h#L90) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `inline void pcl::MaximumLikelihoodSampleConsensus::setEMIterations (int iterations)` | [`sample_consensus/include/pcl/sample_consensus/mlesac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/mlesac.h#L107) | — | 仅更新 `iterations_EM_`，无逐项遍历。 |
| `inline int pcl::MaximumLikelihoodSampleConsensus::getEMIterations () const` | [`sample_consensus/include/pcl/sample_consensus/mlesac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/mlesac.h#L111) | — | 仅返回 `iterations_EM_` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/msac.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::MEstimatorSampleConsensus::MEstimatorSampleConsensus (const SampleConsensusModelPtr &model)` | [`sample_consensus/include/pcl/sample_consensus/msac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/msac.h#L80) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `pcl::MEstimatorSampleConsensus::MEstimatorSampleConsensus (const SampleConsensusModelPtr &model, double threshold)` | [`sample_consensus/include/pcl/sample_consensus/msac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/msac.h#L91) | — | 仅更新 `max_iterations_`，无逐项遍历。 |

## sample_consensus/include/pcl/sample_consensus/prosac.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::ProgressiveSampleConsensus::ProgressiveSampleConsensus (const SampleConsensusModelPtr &model)` | [`sample_consensus/include/pcl/sample_consensus/prosac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/prosac.h#L75) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `pcl::ProgressiveSampleConsensus::ProgressiveSampleConsensus (const SampleConsensusModelPtr &model, double threshold)` | [`sample_consensus/include/pcl/sample_consensus/prosac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/prosac.h#L86) | — | 仅更新 `max_iterations_`，无逐项遍历。 |

## sample_consensus/include/pcl/sample_consensus/ransac.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RandomSampleConsensus::RandomSampleConsensus (const SampleConsensusModelPtr &model)` | [`sample_consensus/include/pcl/sample_consensus/ransac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/ransac.h#L86) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `pcl::RandomSampleConsensus::RandomSampleConsensus (const SampleConsensusModelPtr &model, double threshold)` | [`sample_consensus/include/pcl/sample_consensus/ransac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/ransac.h#L97) | — | 仅更新 `max_iterations_`，无逐项遍历。 |

## sample_consensus/include/pcl/sample_consensus/rmsac.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RandomizedMEstimatorSampleConsensus::RandomizedMEstimatorSampleConsensus (const SampleConsensusModelPtr &model)` | [`sample_consensus/include/pcl/sample_consensus/rmsac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rmsac.h#L76) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `pcl::RandomizedMEstimatorSampleConsensus::RandomizedMEstimatorSampleConsensus (const SampleConsensusModelPtr &model, double threshold)` | [`sample_consensus/include/pcl/sample_consensus/rmsac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rmsac.h#L89) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `inline void pcl::RandomizedMEstimatorSampleConsensus::setFractionNrPretest (double nr_pretest)` | [`sample_consensus/include/pcl/sample_consensus/rmsac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rmsac.h#L108) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline double pcl::RandomizedMEstimatorSampleConsensus::getFractionNrPretest () const` | [`sample_consensus/include/pcl/sample_consensus/rmsac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rmsac.h#L116) | — | 仅返回 `fraction_nr_pretest_` 的当前值。 |
| `inline void pcl::RandomizedMEstimatorSampleConsensus::setNrSamplesPretest (std::size_t nr_pretest)` | [`sample_consensus/include/pcl/sample_consensus/rmsac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rmsac.h#L123) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline std::size_t pcl::RandomizedMEstimatorSampleConsensus::getNrSamplesPretest () const` | [`sample_consensus/include/pcl/sample_consensus/rmsac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rmsac.h#L131) | — | 仅返回 `nr_samples_pretest_` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/rransac.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::RandomizedRandomSampleConsensus::RandomizedRandomSampleConsensus (const SampleConsensusModelPtr &model)` | [`sample_consensus/include/pcl/sample_consensus/rransac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rransac.h#L80) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `pcl::RandomizedRandomSampleConsensus::RandomizedRandomSampleConsensus (const SampleConsensusModelPtr &model, double threshold)` | [`sample_consensus/include/pcl/sample_consensus/rransac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rransac.h#L93) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `inline void pcl::RandomizedRandomSampleConsensus::setFractionNrPretest (double nr_pretest)` | [`sample_consensus/include/pcl/sample_consensus/rransac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rransac.h#L112) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline double pcl::RandomizedRandomSampleConsensus::getFractionNrPretest () const` | [`sample_consensus/include/pcl/sample_consensus/rransac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rransac.h#L120) | — | 仅返回 `fraction_nr_pretest_` 的当前值。 |
| `inline void pcl::RandomizedRandomSampleConsensus::setNrSamplesPretest (std::size_t nr_pretest)` | [`sample_consensus/include/pcl/sample_consensus/rransac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rransac.h#L127) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline std::size_t pcl::RandomizedRandomSampleConsensus::getNrSamplesPretest () const` | [`sample_consensus/include/pcl/sample_consensus/rransac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/rransac.h#L135) | — | 仅返回 `nr_samples_pretest_` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensus::SampleConsensus () = default` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L66) | — | 显式默认定义，未提供自有计算体。 |
| `SampleConsensus (const pcl::SampleConsensus::SampleConsensusModelPtr &model, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L77) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `SampleConsensus (const pcl::SampleConsensus::SampleConsensusModelPtr &model, double threshold, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L98) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `void pcl::SampleConsensus::setSampleConsensusModel (const SampleConsensusModelPtr &model)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L119) | — | 仅更新 `sac_model_`，无逐项遍历。 |
| `SampleConsensusModelPtr pcl::SampleConsensus::getSampleConsensusModel () const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L126) | — | 仅返回 `sac_model_` 的当前值。 |
| `virtual pcl::SampleConsensus::~SampleConsensus () = default` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L133) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::SampleConsensus::setDistanceThreshold (double threshold)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L138) | — | 仅更新 `threshold_`，无逐项遍历。 |
| `inline double pcl::SampleConsensus::getDistanceThreshold () const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L142) | — | 仅返回 `threshold_` 的当前值。 |
| `inline void pcl::SampleConsensus::setMaxIterations (int max_iterations)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L148) | — | 仅更新 `max_iterations_`，无逐项遍历。 |
| `inline int pcl::SampleConsensus::getMaxIterations () const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L152) | — | 仅返回 `max_iterations_` 的当前值。 |
| `inline void pcl::SampleConsensus::setProbability (double probability)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L159) | — | 仅更新 `probability_`，无逐项遍历。 |
| `inline double pcl::SampleConsensus::getProbability () const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L163) | — | 仅返回 `probability_` 的当前值。 |
| `inline void pcl::SampleConsensus::setNumberOfThreads (const int nr_threads = -1)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L170) | — | 仅更新 `threads_`，无逐项遍历。 |
| `inline int pcl::SampleConsensus::getNumberOfThreads () const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L174) | — | 仅返回 `threads_` 的当前值。 |
| `virtual bool pcl::SampleConsensus::refineModel (const double sigma = 3.0, const unsigned int max_iterations = 1000)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L188) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `inline void pcl::SampleConsensus::getRandomSamples (const IndicesPtr &indices, std::size_t nr_samples, std::set<index_t> &indices_subset)` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L289) | — | 循环围绕 `insert` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `inline void pcl::SampleConsensus::getModel (Indices &model) const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L303) | — | 仅更新 `model`，无逐项遍历。 |
| `inline const Indices& pcl::SampleConsensus::getModel() const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L310) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensus::getInliers (Indices &inliers) const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L316) | — | 仅更新 `inliers`，无逐项遍历。 |
| `inline const Indices& pcl::SampleConsensus::getInliers() const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L322) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensus::getModelCoefficients (Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L328) | — | 仅更新 `model_coefficients`，无逐项遍历。 |
| `inline const Eigen::VectorXf& pcl::SampleConsensus::getModelCoefficients() const` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L335) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline double pcl::SampleConsensus::rnd ()` | [`sample_consensus/include/pcl/sample_consensus/sac.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac.h#L373) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## sample_consensus/include/pcl/sample_consensus/sac_model.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModel::SampleConsensusModel (bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L86) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModel::SampleConsensusModel (const PointCloudConstPtr &cloud, const Indices &indices, const bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L110) | — | 仅空下标时 iota，随后复制给洗牌缓冲，优先比较普通初始化与复制。 |
| `pcl::SampleConsensusModel::SampleConsensusModel (const PointCloudConstPtr &cloud, const bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L150) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::SampleConsensusModel::~SampleConsensusModel () = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L154) | — | 显式默认定义，未提供自有计算体。 |
| `virtual void pcl::SampleConsensusModel::getSamples (int &iterations, Indices &samples)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L161) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `inline virtual void pcl::SampleConsensusModel::setInputCloud (const PointCloudConstPtr &cloud)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L291) | — | 空下标才填连续号并复制给洗牌缓冲，未发现额外转换或筛选。 |
| `inline PointCloudConstPtr pcl::SampleConsensusModel::getInputCloud () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L308) | — | 仅返回 `input_` 的当前值。 |
| `inline void pcl::SampleConsensusModel::setIndices (const IndicesPtr &indices)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L314) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensusModel::setIndices (const Indices &indices)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L324) | — | 本层调用 `reset`，没有独立的批量读写。 |
| `inline IndicesPtr pcl::SampleConsensusModel::getIndices () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L332) | — | 仅返回 `indices_` 的当前值。 |
| `inline const std::string& pcl::SampleConsensusModel::getClassName () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L340) | — | 仅返回 `model_name_` 的当前值。 |
| `inline unsigned int pcl::SampleConsensusModel::getSampleSize () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L347) | — | 仅返回 `sample_size_` 的当前值。 |
| `static unsigned int pcl::SampleConsensusModel::getMaxSampleChecks()` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L353) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline unsigned int pcl::SampleConsensusModel::getModelSize () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L362) | — | 仅返回 `model_size_` 的当前值。 |
| `inline void pcl::SampleConsensusModel::setRadiusLimits (const double &min_radius, const double &max_radius)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L374) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensusModel::getRadiusLimits (double &min_radius, double &max_radius) const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L387) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensusModel::setModelConstraints (std::function<bool(const Eigen::VectorXf &)> function)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L398) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensusModel::setSamplesMaxDist (const double &radius, SearchPtr search)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L413) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensusModel::getSamplesMaxDist (double &radius) const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L424) | — | 仅更新 `radius`，无逐项遍历。 |
| `inline double pcl::SampleConsensusModel::computeVariance (const std::vector<double> &error_sqr_dists) const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L435) | — | 循环仅组织当前对象的局部处理，未找到可独立验收的批量变换。 |
| `inline double pcl::SampleConsensusModel::computeVariance () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L449) | — | 本层调用 `empty`，没有独立的批量读写。 |
| `inline void pcl::SampleConsensusModel::drawIndexSample (Indices &sample)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L465) | — | 抽样次序及状态影响下一次选择，未分离出另一个规整扫描。 |
| `inline void pcl::SampleConsensusModel::drawIndexSampleRadius (Indices &sample)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L482) | — | 循环围绕 `radiusSearch` 的逐项结果组织，未识别出可单独合批的后处理。 |
| `virtual bool pcl::SampleConsensusModel::isModelValid (const Eigen::VectorXf &model_coefficients) const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L526) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline int pcl::SampleConsensusModel::rnd ()` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L595) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `pcl::SampleConsensusModelFromNormals::SampleConsensusModelFromNormals ()` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L622) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::SampleConsensusModelFromNormals::~SampleConsensusModelFromNormals () = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L625) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::SampleConsensusModelFromNormals::setNormalDistanceWeight (const double w)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L632) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline double pcl::SampleConsensusModelFromNormals::getNormalDistanceWeight () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L644) | — | 仅返回 `normal_distance_weight_` 的当前值。 |
| `inline void pcl::SampleConsensusModelFromNormals::setInputNormals (const PointCloudNConstPtr &normals)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L652) | — | 仅更新 `normals_`，无逐项遍历。 |
| `inline PointCloudNConstPtr pcl::SampleConsensusModelFromNormals::getInputNormals () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L659) | — | 仅返回 `normals_` 的当前值。 |
| `pcl::Functor::Functor ()` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L693) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::Functor::Functor (int m_data_points)` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L698) | — | 函数体为空，仅保留接口或初始化列表。 |
| `virtual pcl::Functor::~Functor () = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L700) | — | 显式默认定义，未提供自有计算体。 |
| `int pcl::Functor::values () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model.h#L703) | — | 仅返回 `m_data_points_` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_circle.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelCircle2D::SampleConsensusModelCircle2D (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L87) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelCircle2D::SampleConsensusModelCircle2D (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L100) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `SampleConsensusModelCircle2D (const pcl::SampleConsensusModelCircle2D::SampleConsensusModelCircle2D &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L113) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelCircle2D::~SampleConsensusModelCircle2D () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L121) | — | 显式默认定义，未提供自有计算体。 |
| `inline SampleConsensusModelCircle2D& pcl::SampleConsensusModelCircle2D::operator = (const SampleConsensusModelCircle2D &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L126) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `inline pcl::SacModel pcl::SampleConsensusModelCircle2D::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L204) | — | 仅返回 `SACMODEL_CIRCLE2D` 的当前值。 |
| `pcl::SampleConsensusModelCircle2D::OptimizationFunctor::OptimizationFunctor (const pcl::SampleConsensusModelCircle2D<PointT> *model, const Indices& indices)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle.h#L259) | — | 函数体为空，仅保留接口或初始化列表。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelCircle3D::SampleConsensusModelCircle3D (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L81) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelCircle3D::SampleConsensusModelCircle3D (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L95) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelCircle3D::~SampleConsensusModelCircle3D () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L106) | — | 显式默认定义，未提供自有计算体。 |
| `SampleConsensusModelCircle3D (const pcl::SampleConsensusModelCircle3D::SampleConsensusModelCircle3D &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L111) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline SampleConsensusModelCircle3D& pcl::SampleConsensusModelCircle3D::operator = (const SampleConsensusModelCircle3D &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L121) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `inline pcl::SacModel pcl::SampleConsensusModelCircle3D::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L199) | — | 仅返回 `SACMODEL_CIRCLE3D` 的当前值。 |
| `pcl::SampleConsensusModelCircle3D::OptimizationFunctor::OptimizationFunctor (const pcl::SampleConsensusModelCircle3D<PointT> *model, const Indices& indices)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_circle3d.h#L226) | — | 函数体为空，仅保留接口或初始化列表。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_cone.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelCone::SampleConsensusModelCone (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L90) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelCone::SampleConsensusModelCone (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L108) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `SampleConsensusModelCone (const pcl::SampleConsensusModelCone::SampleConsensusModelCone &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L126) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelCone::~SampleConsensusModelCone () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L136) | — | 显式默认定义，未提供自有计算体。 |
| `inline SampleConsensusModelCone& pcl::SampleConsensusModelCone::operator = (const SampleConsensusModelCone &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L141) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `inline void pcl::SampleConsensusModelCone::setEpsAngle (double ea)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L156) | — | 仅更新 `eps_angle_`，无逐项遍历。 |
| `inline double pcl::SampleConsensusModelCone::getEpsAngle () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L160) | — | 仅返回 `eps_angle_` 的当前值。 |
| `inline void pcl::SampleConsensusModelCone::setAxis (const Eigen::Vector3f &ax)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L166) | — | 仅更新 `axis_`，无逐项遍历。 |
| `inline Eigen::Vector3f pcl::SampleConsensusModelCone::getAxis () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L170) | — | 仅返回 `axis_` 的当前值。 |
| `inline void pcl::SampleConsensusModelCone::setMinMaxOpeningAngle (const double &min_angle, const double &max_angle)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L178) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensusModelCone::getMinMaxOpeningAngle (double &min_angle, double &max_angle) const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L189) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline pcl::SacModel pcl::SampleConsensusModelCone::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cone.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cone.h#L270) | — | 仅返回 `SACMODEL_CONE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelCylinder::SampleConsensusModelCylinder (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L91) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelCylinder::SampleConsensusModelCylinder (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L107) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `SampleConsensusModelCylinder (const pcl::SampleConsensusModelCylinder::SampleConsensusModelCylinder &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L123) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelCylinder::~SampleConsensusModelCylinder () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L134) | — | 显式默认定义，未提供自有计算体。 |
| `inline SampleConsensusModelCylinder& pcl::SampleConsensusModelCylinder::operator = (const SampleConsensusModelCylinder &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L139) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `inline void pcl::SampleConsensusModelCylinder::setEpsAngle (const double ea)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L152) | — | 仅更新 `eps_angle_`，无逐项遍历。 |
| `inline double pcl::SampleConsensusModelCylinder::getEpsAngle () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L156) | — | 仅返回 `eps_angle_` 的当前值。 |
| `inline void pcl::SampleConsensusModelCylinder::setAxis (const Eigen::Vector3f &ax)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L162) | — | 仅更新 `axis_`，无逐项遍历。 |
| `inline Eigen::Vector3f pcl::SampleConsensusModelCylinder::getAxis () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L166) | — | 仅返回 `axis_` 的当前值。 |
| `inline pcl::SacModel pcl::SampleConsensusModelCylinder::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L242) | — | 仅返回 `SACMODEL_CYLINDER` 的当前值。 |
| `inline void pcl::SampleConsensusModelCylinder::projectPointToLine (const Eigen::Vector4f &pt, const Eigen::Vector4f &line_pt, const Eigen::Vector4f &line_dir, Eigen::Vector4f &pt_proj) const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_cylinder.h#L262) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `inline void pcl::internal::get_ellipse_point (const Eigen::VectorXf& par, float th, float& x, float& y)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L32) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline float pcl::internal::golden_section_search (const Eigen::VectorXf& par, float u, float v, float th_min, float th_max, float epsilon)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L54) | — | 迭代含数据相关跳转，当前路径未分离出固定读写次序的数值段。 |
| `inline Eigen::Vector2f pcl::internal::dvec2ellipse (const Eigen::VectorXf& par, float u, float v, float& th_opt)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L102) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `pcl::SampleConsensusModelEllipse3D::SampleConsensusModelEllipse3D (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L199) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelEllipse3D::SampleConsensusModelEllipse3D (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L212) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelEllipse3D::~SampleConsensusModelEllipse3D () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L223) | — | 显式默认定义，未提供自有计算体。 |
| `SampleConsensusModelEllipse3D (const pcl::SampleConsensusModelEllipse3D::SampleConsensusModelEllipse3D &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L228) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline SampleConsensusModelEllipse3D& pcl::SampleConsensusModelEllipse3D::operator = (const SampleConsensusModelEllipse3D &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L238) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `inline pcl::SacModel pcl::SampleConsensusModelEllipse3D::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_ellipse3d.h#L316) | — | 仅返回 `SACMODEL_ELLIPSE3D` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_line.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelLine::SampleConsensusModelLine (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_line.h#L81) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelLine::SampleConsensusModelLine (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_line.h#L94) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelLine::~SampleConsensusModelLine () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_line.h#L105) | — | 显式默认定义，未提供自有计算体。 |
| `inline pcl::SacModel pcl::SampleConsensusModelLine::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_line.h#L179) | — | 仅返回 `SACMODEL_LINE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelNormalParallelPlane::SampleConsensusModelNormalParallelPlane (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L110) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelNormalParallelPlane::SampleConsensusModelNormalParallelPlane (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L129) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelNormalParallelPlane::~SampleConsensusModelNormalParallelPlane () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L145) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::SampleConsensusModelNormalParallelPlane::setAxis (const Eigen::Vector3f &ax)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L150) | — | 本层调用 `normalize`，没有独立的批量读写。 |
| `inline Eigen::Vector3f pcl::SampleConsensusModelNormalParallelPlane::getAxis () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L154) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `inline void pcl::SampleConsensusModelNormalParallelPlane::setEpsAngle (const double ea)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L161) | — | 本层调用 `abs`，没有独立的批量读写。 |
| `inline double pcl::SampleConsensusModelNormalParallelPlane::getEpsAngle () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L165) | — | 仅返回 `eps_angle_` 的当前值。 |
| `inline void pcl::SampleConsensusModelNormalParallelPlane::setDistanceFromOrigin (const double d)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L171) | — | 仅更新 `distance_from_origin_`，无逐项遍历。 |
| `inline double pcl::SampleConsensusModelNormalParallelPlane::getDistanceFromOrigin () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L175) | — | 仅返回 `distance_from_origin_` 的当前值。 |
| `inline void pcl::SampleConsensusModelNormalParallelPlane::setEpsDist (const double delta)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L181) | — | 仅更新 `eps_dist_`，无逐项遍历。 |
| `inline double pcl::SampleConsensusModelNormalParallelPlane::getEpsDist () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L185) | — | 仅返回 `eps_dist_` 的当前值。 |
| `inline pcl::SacModel pcl::SampleConsensusModelNormalParallelPlane::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_parallel_plane.h#L189) | — | 仅返回 `SACMODEL_NORMAL_PARALLEL_PLANE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelNormalPlane::SampleConsensusModelNormalPlane (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h#L101) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelNormalPlane::SampleConsensusModelNormalPlane (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h#L116) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelNormalPlane::~SampleConsensusModelNormalPlane () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h#L128) | — | 显式默认定义，未提供自有计算体。 |
| `inline pcl::SacModel pcl::SampleConsensusModelNormalPlane::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_plane.h#L159) | — | 仅返回 `SACMODEL_NORMAL_PLANE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelNormalSphere::SampleConsensusModelNormalSphere (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h#L95) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelNormalSphere::SampleConsensusModelNormalSphere (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h#L110) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelNormalSphere::~SampleConsensusModelNormalSphere () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h#L122) | — | 显式默认定义，未提供自有计算体。 |
| `inline pcl::SacModel pcl::SampleConsensusModelNormalSphere::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_normal_sphere.h#L152) | — | 仅返回 `SACMODEL_NORMAL_SPHERE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelParallelLine::SampleConsensusModelParallelLine (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h#L81) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelParallelLine::SampleConsensusModelParallelLine (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h#L97) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelParallelLine::~SampleConsensusModelParallelLine () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h#L110) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::SampleConsensusModelParallelLine::setAxis (const Eigen::Vector3f &ax)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h#L115) | — | 本层调用 `normalize`，没有独立的批量读写。 |
| `inline Eigen::Vector3f pcl::SampleConsensusModelParallelLine::getAxis () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h#L119) | — | 仅返回 `axis_` 的当前值。 |
| `inline void pcl::SampleConsensusModelParallelLine::setEpsAngle (const double ea)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h#L125) | — | 仅更新 `eps_angle_`，无逐项遍历。 |
| `inline double pcl::SampleConsensusModelParallelLine::getEpsAngle () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h#L129) | — | 仅返回 `eps_angle_` 的当前值。 |
| `inline pcl::SacModel pcl::SampleConsensusModelParallelLine::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_line.h#L160) | — | 仅返回 `SACMODEL_PARALLEL_LINE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelParallelPlane::SampleConsensusModelParallelPlane (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h#L81) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelParallelPlane::SampleConsensusModelParallelPlane (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h#L98) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelParallelPlane::~SampleConsensusModelParallelPlane () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h#L112) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::SampleConsensusModelParallelPlane::setAxis (const Eigen::Vector3f &ax)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h#L117) | — | 仅更新 `axis_`，无逐项遍历。 |
| `inline Eigen::Vector3f pcl::SampleConsensusModelParallelPlane::getAxis () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h#L121) | — | 仅返回 `axis_` 的当前值。 |
| `inline void pcl::SampleConsensusModelParallelPlane::setEpsAngle (const double ea)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h#L128) | — | 本层调用 `abs`，没有独立的批量读写。 |
| `inline double pcl::SampleConsensusModelParallelPlane::getEpsAngle () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h#L132) | — | 仅返回 `eps_angle_` 的当前值。 |
| `inline pcl::SacModel pcl::SampleConsensusModelParallelPlane::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_parallel_plane.h#L164) | — | 仅返回 `SACMODEL_PARALLEL_PLANE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelPerpendicularPlane::SampleConsensusModelPerpendicularPlane (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h#L86) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelPerpendicularPlane::SampleConsensusModelPerpendicularPlane (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h#L102) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelPerpendicularPlane::~SampleConsensusModelPerpendicularPlane () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h#L115) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::SampleConsensusModelPerpendicularPlane::setAxis (const Eigen::Vector3f &ax)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h#L120) | — | 仅更新 `axis_`，无逐项遍历。 |
| `inline Eigen::Vector3f pcl::SampleConsensusModelPerpendicularPlane::getAxis () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h#L124) | — | 仅返回 `axis_` 的当前值。 |
| `inline void pcl::SampleConsensusModelPerpendicularPlane::setEpsAngle (const double ea)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h#L131) | — | 仅更新 `eps_angle_`，无逐项遍历。 |
| `inline double pcl::SampleConsensusModelPerpendicularPlane::getEpsAngle () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h#L135) | — | 仅返回 `eps_angle_` 的当前值。 |
| `inline pcl::SacModel pcl::SampleConsensusModelPerpendicularPlane::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_perpendicular_plane.h#L167) | — | 仅返回 `SACMODEL_PERPENDICULAR_PLANE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_plane.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename Point> inline void pcl::projectPoint (const Point &p, const Eigen::Vector4f &model_coefficients, Point &q)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L61) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `template <typename Point> inline double pcl::pointToPlaneDistanceSigned (const Point &p, double a, double b, double c, double d)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L88) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename Point> inline double pcl::pointToPlaneDistanceSigned (const Point &p, const Eigen::Vector4f &plane_coefficients)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L99) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `template <typename Point> inline double pcl::pointToPlaneDistance (const Point &p, double a, double b, double c, double d)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L113) | — | 本层调用 `abs`，没有独立的批量读写。 |
| `template <typename Point> inline double pcl::pointToPlaneDistance (const Point &p, const Eigen::Vector4f &plane_coefficients)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L124) | — | 本层调用 `abs`，没有独立的批量读写。 |
| `pcl::SampleConsensusModelPlane::SampleConsensusModelPlane (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L162) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelPlane::SampleConsensusModelPlane (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L175) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelPlane::~SampleConsensusModelPlane () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L186) | — | 显式默认定义，未提供自有计算体。 |
| `inline pcl::SacModel pcl::SampleConsensusModelPlane::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_plane.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_plane.h#L260) | — | 仅返回 `SACMODEL_PLANE` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_registration.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelRegistration::SampleConsensusModelRegistration (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L80) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelRegistration::SampleConsensusModelRegistration (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L98) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelRegistration::~SampleConsensusModelRegistration () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L113) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::SampleConsensusModelRegistration::setInputCloud (const PointCloudConstPtr &cloud) override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L118) | — | 本层调用 `setInputCloud`，没有独立的批量读写。 |
| `inline void pcl::SampleConsensusModelRegistration::setInputTarget (const PointCloudConstPtr &target)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L129) | — | 目标表 iota 只填顺序号，后续映射另有容器操作。 |
| `inline void pcl::SampleConsensusModelRegistration::setInputTarget (const PointCloudConstPtr &target, const Indices &indices_tgt)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L144) | — | 本层调用 `reset`，没有独立的批量读写。 |
| `void pcl::SampleConsensusModelRegistration::projectPoints (const Indices &, const Eigen::VectorXf &, PointCloud &, bool = true) const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L198) | — | 函数体为空，仅保留接口或初始化列表。 |
| `bool pcl::SampleConsensusModelRegistration::doSamplesVerifyModel (const std::set<index_t> &, const Eigen::VectorXf &, const double) const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L205) | — | 仅返回 `false` 的当前值。 |
| `inline pcl::SacModel pcl::SampleConsensusModelRegistration::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L214) | — | 仅返回 `SACMODEL_REGISTRATION` 的当前值。 |
| `inline void pcl::SampleConsensusModelRegistration::computeSampleDistanceThreshold (const PointCloudConstPtr &cloud)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L232) | — | 循环只覆盖固定少量元素，例如 `i < 3`，缺少可直接展开的长批次。 |
| `inline void pcl::SampleConsensusModelRegistration::computeSampleDistanceThreshold (const PointCloudConstPtr &cloud, const Indices &indices)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L264) | — | 循环只覆盖固定少量元素，例如 `i < 3`，缺少可直接展开的长批次。 |
| `void pcl::SampleConsensusModelRegistration::computeOriginalIndexMapping ()` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration.h#L310) | — | 按数据选择邻域或桶位置，同址更新和边界分支限制直接合批。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelRegistration2D::SampleConsensusModelRegistration2D (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h#L77) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelRegistration2D::SampleConsensusModelRegistration2D (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h#L94) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `virtual pcl::SampleConsensusModelRegistration2D::~SampleConsensusModelRegistration2D () = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h#L108) | — | 显式默认定义，未提供自有计算体。 |
| `inline void pcl::SampleConsensusModelRegistration2D::setProjectionMatrix (const Eigen::Matrix3f &projection_matrix)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h#L141) | — | 仅更新 `projection_matrix_`，无逐项遍历。 |
| `inline Eigen::Matrix3f pcl::SampleConsensusModelRegistration2D::getProjectionMatrix () const` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h#L146) | — | 仅返回 `projection_matrix_` 的当前值。 |
| `inline void pcl::SampleConsensusModelRegistration2D::computeSampleDistanceThreshold (const PointCloudConstPtr&)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h#L164) | — | 函数体为空，仅保留接口或初始化列表。 |
| `inline void pcl::SampleConsensusModelRegistration2D::computeSampleDistanceThreshold (const PointCloudConstPtr&, const Indices&)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_registration_2d.h#L191) | — | 函数体为空，仅保留接口或初始化列表。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelSphere::SampleConsensusModelSphere (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h#L92) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelSphere::SampleConsensusModelSphere (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h#L106) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelSphere::~SampleConsensusModelSphere () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h#L117) | — | 显式默认定义，未提供自有计算体。 |
| `SampleConsensusModelSphere (const pcl::SampleConsensusModelSphere::SampleConsensusModelSphere &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h#L122) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `inline SampleConsensusModelSphere& pcl::SampleConsensusModelSphere::operator = (const SampleConsensusModelSphere &source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h#L132) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `inline pcl::SacModel pcl::SampleConsensusModelSphere::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h#L212) | — | 仅返回 `SACMODEL_SPHERE` 的当前值。 |
| `bool pcl::SampleConsensusModelSphere::isModelValid (const Eigen::VectorXf &model_coefficients) const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_sphere.h#L221) | — | 本层调用 `isModelValid`，没有独立的批量读写。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_stick.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelStick::SampleConsensusModelStick (const PointCloudConstPtr &cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_stick.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_stick.h#L90) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelStick::SampleConsensusModelStick (const PointCloudConstPtr &cloud, const Indices &indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_stick.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_stick.h#L104) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelStick::~SampleConsensusModelStick () override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_stick.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_stick.h#L115) | — | 显式默认定义，未提供自有计算体。 |
| `inline pcl::SacModel pcl::SampleConsensusModelStick::getModelType () const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_stick.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_stick.h#L189) | — | 仅返回 `SACMODEL_STICK` 的当前值。 |

## sample_consensus/include/pcl/sample_consensus/sac_model_torus.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::SampleConsensusModelTorus::SampleConsensusModelTorus(const PointCloudConstPtr& cloud, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L89) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelTorus::SampleConsensusModelTorus(const PointCloudConstPtr& cloud, const Indices& indices, bool random = false)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L104) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `SampleConsensusModelTorus(const pcl::SampleConsensusModelTorus::SampleConsensusModelTorus& source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L118) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::SampleConsensusModelTorus::~SampleConsensusModelTorus() override = default` | [`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L126) | — | 显式默认定义，未提供自有计算体。 |
| `inline SampleConsensusModelTorus& pcl::SampleConsensusModelTorus::operator=(const SampleConsensusModelTorus& source)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L131) | — | 逐成员复制单个对象，容器成员沿用原赋值操作。 |
| `inline pcl::SacModel pcl::SampleConsensusModelTorus::getModelType() const override` | [`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L214) | — | 仅返回 `SACMODEL_TORUS` 的当前值。 |
| `pcl::SampleConsensusModelTorus::OptimizationFunctor::OptimizationFunctor(const pcl::SampleConsensusModelTorus<PointT, PointNT>* model, const Indices& indices)` | [`sample_consensus/include/pcl/sample_consensus/sac_model_torus.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/include/pcl/sample_consensus/sac_model_torus.h#L255) | — | 函数体为空，仅保留接口或初始化列表。 |

## sample_consensus/src/sac_model_cone.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `int pcl::internal::optimizeModelCoefficientsCone (Eigen::VectorXf& coeff, const Eigen::ArrayXf& pts_x, const Eigen::ArrayXf& pts_y, const Eigen::ArrayXf& pts_z)` | [`sample_consensus/src/sac_model_cone.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cone.cpp#L42) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `pcl::internal::optimizeModelCoefficientsCone::ConeOptimizationFunctor::ConeOptimizationFunctor (const Eigen::ArrayXf& x, const Eigen::ArrayXf& y, const Eigen::ArrayXf& z)` | [`sample_consensus/src/sac_model_cone.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cone.cpp#L54) | — | 函数体为空，仅保留接口或初始化列表。 |

## sample_consensus/src/sac_model_cylinder.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `int pcl::internal::optimizeModelCoefficientsCylinder (Eigen::VectorXf& coeff, const Eigen::ArrayXf& pts_x, const Eigen::ArrayXf& pts_y, const Eigen::ArrayXf& pts_z)` | [`sample_consensus/src/sac_model_cylinder.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L42) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `pcl::internal::optimizeModelCoefficientsCylinder::CylinderOptimizationFunctor::CylinderOptimizationFunctor (const Eigen::ArrayXf& x, const Eigen::ArrayXf& y, const Eigen::ArrayXf& z, const Eigen::Vector3f& ref_pt, const Eigen::Vector3f& ref_dir, const Eigen::Vector3f& u, const Eigen::Vector3f& v)` | [`sample_consensus/src/sac_model_cylinder.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_cylinder.cpp#L54) | — | 函数体为空，仅保留接口或初始化列表。 |

## sample_consensus/src/sac_model_ellipse3d.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `int pcl::internal::optimizeModelCoefficientsEllipse3D (Eigen::VectorXf &coeff, const Eigen::ArrayXf &pts_x, const Eigen::ArrayXf &pts_y, const Eigen::ArrayXf &pts_z)` | [`sample_consensus/src/sac_model_ellipse3d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_ellipse3d.cpp#L18) | — | 局部求解器的残差循环已按 operator() 单列，本层负责调用 Eigen 求解器。 |
| `pcl::internal::optimizeModelCoefficientsEllipse3D::Ellipse3DOptimizationFunctor::Ellipse3DOptimizationFunctor (const Eigen::ArrayXf& x, const Eigen::ArrayXf& y, const Eigen::ArrayXf& z)` | [`sample_consensus/src/sac_model_ellipse3d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_ellipse3d.cpp#L23) | — | 函数体为空，仅保留接口或初始化列表。 |

## sample_consensus/src/sac_model_sphere.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `int pcl::internal::optimizeModelCoefficientsSphere (Eigen::VectorXf& coeff, const Eigen::ArrayXf& pts_x, const Eigen::ArrayXf& pts_y, const Eigen::ArrayXf& pts_z)` | [`sample_consensus/src/sac_model_sphere.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_sphere.cpp#L42) | — | 由现有向量或矩阵表达式求值，未分离出额外可消除的遍历。 |
| `pcl::internal::optimizeModelCoefficientsSphere::SphereOptimizationFunctor::SphereOptimizationFunctor (const Eigen::ArrayXf& x, const Eigen::ArrayXf& y, const Eigen::ArrayXf& z)` | [`sample_consensus/src/sac_model_sphere.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_sphere.cpp#L54) | — | 函数体为空，仅保留接口或初始化列表。 |
| `int pcl::internal::optimizeModelCoefficientsSphere::SphereOptimizationFunctor::operator() (const Eigen::VectorXf &x, Eigen::VectorXf &fvec) const` | [`sample_consensus/src/sac_model_sphere.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/src/sac_model_sphere.cpp#L58) | — | 平方、求和、开方和减半径已组成单个 Eigen 数组赋值，未见独立中间数组可消除。 |
