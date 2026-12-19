# 暂缓优化

本组共 6 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 暂缓原因 |
| --- | --- | --- | --- |
| [`CrfSegmentation::createUnaryPotentials`](analysis/label.md#crfsegmentationcreateunarypotentials) | [`segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L315) | 分批生成体素特征或彩色标签输出 | 按簇散写和映射查找可能压过字段转换。 |
| [`GrabCut::updateHardSegmentation`](analysis/graph.md#grabcutupdatehardsegmentation) | [`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L216) | 按三值标记并行更新标签并计数变化 | 标签映射和变化计数可并行，先确认实际掩码存储与状态写回能否合批。 |
| [`GrabCut::initGraph`](analysis/terminals.md#grabcutinitgraph) | [`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L264) | 按三值标记分块准备端点权重 | 未知点要查两套混合模型并求负对数，已知点只取常量，图节点和邻边仍按原序建立。 |
| [`GrabCut::computeNLinksNonOrganized`](analysis/graph.md#grabcutcomputenlinksnonorganized) | [`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L329) | 沿已知邻接表计算色差和边权 | 不规则邻接表的有效连续长度及动态写入成本未知。 |
| [`GrabCut::computeBetaNonOrganized`](analysis/graph.md#grabcutcomputebetanonorganized) | [`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L382) | 沿已知邻接表计算色差和边权 | 不规则邻接表的有效连续长度及动态写入成本未知。 |
| [`OrganizedMultiPlaneSegmentation::refine`](analysis/planes.md#organizedmultiplanesegmentationrefine) | [`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L320) | 分块计算候选平面距离和标签判定 | 相邻标签更新与区域增长可能改变后续输入。 |

## 定义归属

### `CrfSegmentation::createUnaryPotentials`

`segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::CrfSegmentation<PointT>::createUnaryPotentials (std::vector<float> &unary, std::vector<int> &labels, unsigned int n_labels)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/crf_segmentation.hpp#L315)

### `GrabCut::updateHardSegmentation`

`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`

- 代表函数　[`template <typename PointT> int pcl::GrabCut<PointT>::updateHardSegmentation ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L216)

### `GrabCut::initGraph`

`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::GrabCut<PointT>::initGraph ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L264)

### `GrabCut::computeNLinksNonOrganized`

`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::GrabCut<PointT>::computeNLinksNonOrganized ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L329)

### `GrabCut::computeBetaNonOrganized`

`segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp`

- 代表函数　[`template <typename PointT> void pcl::GrabCut<PointT>::computeBetaNonOrganized ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/grabcut_segmentation.hpp#L382)

### `OrganizedMultiPlaneSegmentation::refine`

`segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp`

- 代表函数　[`template<typename PointT, typename PointNT, typename PointLT> void pcl::OrganizedMultiPlaneSegmentation<PointT, PointNT, PointLT>::refine (std::vector<ModelCoefficients>& model_coefficients, std::vector<PointIndices>& inlier_indices, PointCloudLPtr& labels, std::vector<pcl::PointIndices>& label_indices)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/include/pcl/segmentation/impl/organized_multi_plane_segmentation.hpp#L320)
