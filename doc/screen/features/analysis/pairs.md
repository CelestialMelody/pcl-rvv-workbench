# 点对几何与颜色特征

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

由 PFH、FPFH、PPF 或彩色点对的外层循环固定第一个点，第二点在点云或邻接表中变化。

与逐对调用比较所有输出、返回标志、重合点、平行法向和颜色零分母。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `CPPFEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cppf.hpp#L60) · 推荐优化

固定参考点后可复用变换，跳过自身，逐对检查有效标志、角度和结果位置。

源码中的主要遍历范围为 `*indices_`、`j < input_->size()`。

**批量操作**　跨目标点计算参考系变换与方向角输入。

**验收**　先复用点对公式，再合批旋转和角度符号修正，保留自配对占位及稠密标志。

## `PPFEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppf.hpp#L61) · 推荐优化

固定参考点后可复用变换，跳过自身，逐对检查有效标志、角度和结果位置。

源码中的主要遍历范围为 `index_i < indices_->size()`、`j < input_->size()`。

**批量操作**　跨目标点计算参考系变换与方向角输入。

**相关计算**　[`computePairFeatures`](pairs.md#computepairfeatures)。

**验收**　先复用点对公式，再合批旋转和角度符号修正，保留自配对占位及稠密标志。

## `PPFRGBEstimation::computeFeature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L58) · 推荐优化

固定参考点后可复用变换，跳过自身，逐对检查有效标志、角度和结果位置。

源码中的主要遍历范围为 `index_i < indices_->size()`、`j < input_->size()`。

**批量操作**　跨目标点计算参考系变换与方向角输入。

**相关计算**　[`computeRGBPairFeatures`](pairs.md#computergbpairfeatures)。

**验收**　先复用点对公式，再合批旋转和角度符号修正，保留自配对占位及稠密标志。

## `computePairFeatures`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/pfh.cpp#L44) · 推荐优化

描述子调用者固定一端并连续遍历另一端，能复用坐标和法向，逐对验收成功位及各分量。

供批的调用点包括 [`FPFHEstimation::computePointSPFHSignature`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L63)、[`PFHEstimation::computePointPFHSignature`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfh.hpp#L60)、[`PPFEstimation::computeFeature`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppf.hpp#L61)，逐对比较后再核对箱号。

对重合点共享公式写零并返回假，但两条包装函数都直接返回真，需要分入口对照返回值及直方图。

**批量操作**　并行构造点对局部坐标及夹角输入。

**验收**　保留 acos 决定的交换、退化返回和 atan2，FPFH 与 PFH 包装层仍按自身约定返回。

## `computeRGBPairFeatures`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/pfh.cpp#L106) · 推荐优化

描述子调用者固定一端并连续遍历另一端，能复用坐标和法向，逐对验收成功位及各分量。

供批的调用点包括 [`PFHRGBEstimation::computePointPFHRGBSignature`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfhrgb.hpp#L63)、[`PPFRGBEstimation::computeFeature`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L58)、[`PPFRGBRegionEstimation::computeFeature`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L122)，逐对比较后再核对箱号。

**批量操作**　相对固定点成批计算几何项和通道比。

**验收**　核对大于一时的负倒数及退化路径，保留角度调用。

## 本页定义

`features/include/pcl/features/impl/cppf.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::CPPFEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/cppf.hpp#L60)，代表函数。

`features/include/pcl/features/impl/fpfh.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::FPFHEstimation<PointInT, PointNT, PointOutT>::computePairFeatures ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, int p_idx, int q_idx, float &f1, float &f2, float &f3, float &f4)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/fpfh.hpp#L51)，取点后转交共享公式，包装层保留自身返回约定。

`features/include/pcl/features/impl/pfh.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::PFHEstimation<PointInT, PointNT, PointOutT>::computePairFeatures ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, int p_idx, int q_idx, float &f1, float &f2, float &f3, float &f4)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfh.hpp#L48)，取点后转交共享公式，包装层保留自身返回约定。

`features/include/pcl/features/impl/pfhrgb.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> bool pcl::PFHRGBEstimation<PointInT, PointNT, PointOutT>::computeRGBPairFeatures ( const pcl::PointCloud<PointInT> &cloud, const pcl::PointCloud<PointNT> &normals, int p_idx, int q_idx, float &f1, float &f2, float &f3, float &f4, float &f5, float &f6, float &f7)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/pfhrgb.hpp#L46)，取点后转交共享公式，包装层保留自身返回约定。

`features/include/pcl/features/impl/ppf.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PPFEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppf.hpp#L61)，代表函数。

`features/include/pcl/features/impl/ppfrgb.hpp`

- [`template <typename PointInT, typename PointNT, typename PointOutT> void pcl::PPFRGBEstimation<PointInT, PointNT, PointOutT>::computeFeature (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/include/pcl/features/impl/ppfrgb.hpp#L58)，代表函数。

`features/src/pfh.cpp`

- [`bool pcl::computePairFeatures (const Eigen::Vector4f &p1, const Eigen::Vector4f &n1, const Eigen::Vector4f &p2, const Eigen::Vector4f &n2, float &f1, float &f2, float &f3, float &f4)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/pfh.cpp#L44)，代表函数。
- [`bool pcl::computeRGBPairFeatures (const Eigen::Vector4f &p1, const Eigen::Vector4f &n1, const Eigen::Vector4i &colors1, const Eigen::Vector4f &p2, const Eigen::Vector4f &n2, const Eigen::Vector4i &colors2, float &f1, float &f2, float &f3, float &f4, float &f5, float &f6, float &f7)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/src/pfh.cpp#L106)，代表函数。
