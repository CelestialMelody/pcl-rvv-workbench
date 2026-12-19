# 识别假设的覆盖评分

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

SAOptimize 完成各模型向场景的散加后，读取完整计数与权重表，对每种假设状态独立核对。

检查计数为零、一和多次解释，重复点、空场景及得分并列。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `GlobalHypothesesVerification::getTotalExplainedInformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L387) · 推荐优化

连续解释次数同时决定权重与重复数的贡献。

源码中的遍历范围为 `i < explained_.size()`。

**批量操作**　按两种门槛分别累计解释得分和重复量。

**验收**　次数大于零才累加加权值，大于一则把完整次数加入 duplicity。

## `GlobalHypothesesVerification::getTotalBadInformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L406) · 暂缓优化

模型指针分散，转换与点乘可能受读取延迟限制。

遍历范围见 `i < recog_models.size ()`。

批量累计模型外点加权量。

模型指针分散，转换与点乘可能受读取延迟限制。

**批量操作**　批量累计模型外点加权量。

**复筛**　按调用记录有效长度和索引跨度，比较含整理的整次耗时。

长批次可抵消间接读取则投入，短散批次占主导则关闭。

对照项包括零权、大计数和累计顺序。

## `GlobalHypothesesVerification::getUnexplainedInformationInNeighborhood`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L415) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的遍历范围为 `i < unexplained.size()`。

**批量操作**　批量求尚未解释的邻域贡献。

**验收**　仅在 unexplained 为正且 explained 等于零时累加。

## `GlobalHypothesesVerification::SAOptimize`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/hv_go.hpp#L378) · 推荐优化

当前批次的输入在更新前已确定，分块计算局部贡献，保留冲突写入和下一轮依赖。

源码中的主要遍历范围为 `cc_indices`、`j < recognition_models_.size()`、`i < recog_model->explained_.size()`、`i < recog_model->unexplained_in_neighborhood.size()`、`complete_cloud_occupancy_by_RM_`。

**批量操作**　汇总重复占据与初始模型得分。

**相关计算**　[`GlobalHypothesesVerification::getTotalExplainedInformation`](votes.md#globalhypothesesverificationgettotalexplainedinformation)、[`GlobalHypothesesVerification::getUnexplainedInformationInNeighborhood`](votes.md#globalhypothesesverificationgetunexplainedinformationinneighborhood)。

**验收**　按大于一累加原次数，保留后续模拟退火和单模型增量更新顺序。

## 本页定义

`recognition/include/pcl/recognition/hv/hv_go.h`

- [`float pcl::GlobalHypothesesVerification::getTotalExplainedInformation(std::vector<int> & explained_, std::vector<float> & explained_by_RM_distance_weighted, int * duplicity_)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L387)，代表函数。
- [`float pcl::GlobalHypothesesVerification::getTotalBadInformation(std::vector<RecognitionModelPtr> & recog_models)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L406)，代表函数。
- [`float pcl::GlobalHypothesesVerification::getUnexplainedInformationInNeighborhood(std::vector<float> & unexplained, std::vector<int> & explained)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/hv/hv_go.h#L415)，代表函数。

`recognition/include/pcl/recognition/impl/hv/hv_go.hpp`

- [`template<typename ModelT, typename SceneT> void pcl::GlobalHypothesesVerification<ModelT, SceneT>::SAOptimize(std::vector<int> & cc_indices, std::vector<bool> & initial_solution)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/include/pcl/recognition/impl/hv/hv_go.hpp#L378)，代表函数。
