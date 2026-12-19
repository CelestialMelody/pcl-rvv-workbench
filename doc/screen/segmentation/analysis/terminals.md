# 图割端点权重与分量选择

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `GrabCut::initGraph`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L264) · 暂缓优化

未知点要查两套混合模型并求负对数，已知点只取常量，图节点和邻边仍按原序建立。

**批量操作**　按三值标记分块准备端点权重。

**复筛**　按未知比例核对两套概率、对数定义域、点号与图节点映射及调用轨迹，批处理纯计算后整次省时才试，否则不做。

## `segmentation::grabcut::learnGMMs`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/src/grabcut_segmentation.cpp#L787) · 推荐优化

分配阶段模型固定，各点可独立取最大概率，下一遍按分量写拟合器才有冲突。

**批量操作**　批量计算固定高斯分量下的颜色概率并保留最佳编号。

**验收**　对照两类样本、概率并列、全零时首项和非连续索引，保留第二遍累加顺序并比较更新的模型。

## 本页定义

`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`

- [`template <typename PointT> void pcl::GrabCut<PointT>::initGraph ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L264)，代表函数。

`segmentation/src/grabcut_segmentation.cpp`

- [`void pcl::segmentation::grabcut::learnGMMs (const Image& image, const Indices& indices, const std::vector<SegmentationValue>& hard_segmentation, std::vector<std::size_t>& components, GMM& background_GMM, GMM& foreground_GMM)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/src/grabcut_segmentation.cpp#L787)，代表函数。
