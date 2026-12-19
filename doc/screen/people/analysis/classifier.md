# 人体候选区域与分类

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按候选窗口或整幅彩色图的确定尺寸处理像素，保持通道顺序。

核对窗口越界补边、旋转方向、样本尺寸及最终置信度。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `people::GroundBasedPeopleDetectionApp::extractRGBFromPointCloud`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp#L221) · 推荐优化

像素源位置由行列确定，可用分段或跨步访问重排。

源码中的主要遍历范围为 `j < input_cloud->width`、`i < input_cloud->height`。

**批量操作**　分批拆出 RGB 或分块转置翻转图像。

**验收**　检查非方形图四角与输出宽高。

## `people::GroundBasedPeopleDetectionApp::swapDimensions`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp#L242) · 推荐优化

像素源位置由行列确定，可用分段或跨步访问重排。

源码中的主要遍历范围为 `i < cloud->width`、`j < cloud->height`。

**批量操作**　分批拆出 RGB 或分块转置翻转图像。

**验收**　检查非方形图四角与输出宽高。

## `people::PersonClassifier::resize`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp#L108) · 推荐优化

每个输出像素读相邻四点，可共享行权重。

源码中的主要遍历范围为 `i < height`、`j < width`。

**批量操作**　同时插值多列 RGB。

**验收**　核对 ceil、floor 的端点、通道窄化和缩放比例。

## `people::PersonClassifier::evaluate`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp#L211) · 推荐优化

HOG 前独立形成三平面，之后权重与描述子连续配对。

源码中的主要遍历范围为 `row < sample->height`、`col < sample->width`、`i < SVM_weights_.size()`。

由 [HOG 计算](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372) 的一帧通道或描述子供批，图像索引按列连续，SSE2 快路的近似和对齐要求不作为普通路径约定。

**批量操作**　并行拆分归一通道并归约分类器点积。

**相关计算**　[`people::PersonClassifier::resize`](classifier.md#peoplepersonclassifierresize)、[`people::HOG::compute`](hog.md#peoplehogcompute)。

**验收**　保留窗口缩放与偏置扣除，检查空模型和无效窗口。

## `people::PersonCluster::init`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_cluster.hpp#L58) · 推荐优化

同一地面参数作用于多个点，可以合并乘加与极值。

源码中的遍历范围为 `(points_indices_.indices)`。

**批量操作**　对簇内点批量求界或计算离地高度。

**验收**　区分竖直选项、中心和最高点的取法。

## 本页定义

`people/include/pcl/people/impl/ground_based_people_detection_app.hpp`

- [`template <typename PointT> void pcl::people::GroundBasedPeopleDetectionApp<PointT>::extractRGBFromPointCloud (PointCloudPtr input_cloud, pcl::PointCloud<pcl::RGB>::Ptr& output_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp#L221)，代表函数。
- [`template <typename PointT> void pcl::people::GroundBasedPeopleDetectionApp<PointT>::swapDimensions (pcl::PointCloud<pcl::RGB>::Ptr& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp#L242)，代表函数。

`people/include/pcl/people/impl/person_classifier.hpp`

- [`template <typename PointT> void pcl::people::PersonClassifier<PointT>::resize (PointCloudPtr& input_image, PointCloudPtr& output_image, int width, int height)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp#L108)，代表函数。
- [`template <typename PointT> double pcl::people::PersonClassifier<PointT>::evaluate (float height_person, float xc, float yc, PointCloudPtr& image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp#L211)，代表函数。

`people/include/pcl/people/impl/person_cluster.hpp`

- [`template <typename PointT> void pcl::people::PersonCluster<PointT>::init ( const PointCloudPtr& input_cloud, const pcl::PointIndices& indices, const Eigen::VectorXf& ground_coeffs, float sqrt_ground_coeffs, bool head_centroid, bool vertical)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_cluster.hpp#L58)，代表函数。
