# 体素特征与类别回填

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

体素化或分类完成后已有固定长度的数组，分开核对输入准备和输出映射。

检查缺失字段、无标签、重复标签、空云与低置信度记录。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `CrfSegmentation::createDataVectorFromVoxelGrid`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L190) · 推荐优化

同一体素的字段可在一次加载后分流到特征数组，按启用的特征逐组验证。

源码中的主要遍历范围为 `i < filtered_cloud_->size()`、`i < filtered_normal_->size()`。

**批量操作**　成批形成坐标、颜色及可选法向数组。

**验收**　保持字段存在性检查、体素坐标和法向布局。

## `CrfSegmentation::createUnaryPotentials`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L315) · 暂缓优化

按簇散写和映射查找可能压过字段转换。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L315)中的 `k < filtered_anno_->size()`、`c_idx < static_cast<int>(labels.size())`、`i < n_labels` 核对批量边界。

**批量操作**　分批生成体素特征或彩色标签输出。

**复筛**　检查连续点号比例和同址冲突，长连续段才做，随机覆盖为主则停。

## `CrfSegmentation::segmentPoints`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L381) · 推荐优化

推断完成后每个体素独立映射回标签表。

源码中的主要遍历范围为 `labels`、`i < N`。

**批量操作**　按推断结果聚集标签并写入点记录。

**相关计算**　[`CrfSegmentation::createDataVectorFromVoxelGrid`](label.md#crfsegmentationcreatedatavectorfromvoxelgrid)、[`DenseCrf::mapInference`](../../ml/analysis/crf.md#densecrfmapinference)。

**验收**　复用 ml 推断，检查输出云其余字段。

## `UnaryClassifier::convertCloud(PointXYZ)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L79) · 推荐优化

源字段偏移固定，保留点的坐标可按掩码紧凑写。

源码中的遍历范围为 `i < in->size()`。

**批量操作**　批量抽取 XYZ、初始化或按标签压缩。

**验收**　保留缺字段和默认标签路径，检查输出宽高。

## `UnaryClassifier::convertCloud(PointXYZRGBL)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L100) · 推荐优化

源字段偏移固定，保留点的坐标可按掩码紧凑写。

源码中的遍历范围为 `i < in->size()`。

**批量操作**　批量抽取 XYZ、初始化或按标签压缩。

**验收**　保留缺字段和默认标签路径，检查输出宽高。

## `UnaryClassifier::getCloudWithLabel`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L160) · 推荐优化

源字段偏移固定，保留点的坐标可按掩码紧凑写。

源码中的遍历范围为 `(*in)`。

**批量操作**　批量抽取 XYZ、初始化或按标签压缩。

**验收**　保留缺字段和默认标签路径，检查输出宽高。

## `UnaryClassifier::assignLabels`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L320) · 推荐优化

距离与最近中心下标同序，筛选后只更新命中点。

源码中的遍历范围为 `i < out->size()`。

**批量操作**　按距离阈值成批换算类别编号。

**验收**　严格小于才写回，保留浮点商取整数部分再加二。

## 本页定义

`segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp`

- [`template <typename PointT> void pcl::CrfSegmentation<PointT>::createDataVectorFromVoxelGrid ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L190)，代表函数。
- [`template <typename PointT> void pcl::CrfSegmentation<PointT>::createUnaryPotentials (std::vector<float> &unary, std::vector<int> &labels, unsigned int n_labels)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L315)，代表函数。
- [`template <typename PointT> void pcl::CrfSegmentation<PointT>::segmentPoints (pcl::PointCloud<pcl::PointXYZRGBL> &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L381)，代表函数。

`segmentation/include/pcl/segmentation/impl/unary_classifier.hpp`

- [`template <typename PointT> void pcl::UnaryClassifier<PointT>::convertCloud (typename pcl::PointCloud<PointT>::Ptr in, pcl::PointCloud<pcl::PointXYZ>::Ptr out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L79)，代表函数。
- [`template <typename PointT> void pcl::UnaryClassifier<PointT>::convertCloud (typename pcl::PointCloud<PointT>::Ptr in, pcl::PointCloud<pcl::PointXYZRGBL>::Ptr out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L100)，代表函数。
- [`template <typename PointT> void pcl::UnaryClassifier<PointT>::getCloudWithLabel (typename pcl::PointCloud<PointT>::Ptr in, pcl::PointCloud<pcl::PointXYZ>::Ptr out, int label_num)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L160)，代表函数。
- [`template <typename PointT> void pcl::UnaryClassifier<PointT>::assignLabels (pcl::Indices &indi, std::vector<float> &dist, int n_feature_means, float feature_threshold, pcl::PointCloud<pcl::PointXYZRGBL>::Ptr out)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/unary_classifier.hpp#L320)，代表函数。
