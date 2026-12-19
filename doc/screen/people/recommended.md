# 推荐优化

本组共 10 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`people::GroundBasedPeopleDetectionApp::extractRGBFromPointCloud`](analysis/classifier.md#peoplegroundbasedpeopledetectionappextractrgbfrompointcloud) | [`people/include/pcl/people/impl/ground_based_people_detection_app.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp#L221) | 分批拆出 RGB 或分块转置翻转图像 | 像素源位置由行列确定，可用分段或跨步访问重排。 |
| [`people::GroundBasedPeopleDetectionApp::swapDimensions`](analysis/classifier.md#peoplegroundbasedpeopledetectionappswapdimensions) | [`people/include/pcl/people/impl/ground_based_people_detection_app.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp#L242) | 分批拆出 RGB 或分块转置翻转图像 | 像素源位置由行列确定，可用分段或跨步访问重排。 |
| [`people::PersonClassifier::resize`](analysis/classifier.md#peoplepersonclassifierresize) | [`people/include/pcl/people/impl/person_classifier.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp#L108) | 同时插值多列 RGB | 每个输出像素读相邻四点，可共享行权重。 |
| [`people::PersonClassifier::evaluate`](analysis/classifier.md#peoplepersonclassifierevaluate) | [`people/include/pcl/people/impl/person_classifier.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp#L211) | 并行拆分归一通道并归约分类器点积 | HOG 前独立形成三平面，之后权重与描述子连续配对。 |
| [`people::PersonCluster::init`](analysis/classifier.md#peoplepersonclusterinit) | [`people/include/pcl/people/impl/person_cluster.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_cluster.hpp#L58) | 对簇内点批量求界或计算离地高度 | 同一地面参数作用于多个点，可以合并乘加与极值。 |
| [`people::HOG::gradMag`](analysis/hog.md#peoplehoggradmag) | [`people/src/hog.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L69) | 同批挑选最强通道并计算幅度和方向表下标 | 每行的梯度平方比较相互独立，方向查表可以聚集。 |
| [`people::HOG::normalization`](analysis/hog.md#peoplehognormalization) | [`people/src/hog.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L331) | 对方向箱累计能量并计算邻块归一与裁剪 | 按方向共享空间布局，可跨行加载相邻块。 |
| [`people::HOG::compute`](analysis/hog.md#peoplehogcompute) | [`people/src/hog.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372) | 批量抽取内部单元并按描述子次序重排 | 特征计算后内部网格位置固定，可按行批量重排到描述子。 |
| [`people::HOG::grad1`](analysis/hog.md#peoplehoggrad1) | [`people/src/hog.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L407) | 同步计算一列的水平与垂直差分 | 相邻行连续，前后列指针与比例在内区固定。 |
| [`people::HOG::gradQuantize`](analysis/hog.md#peoplehoggradquantize) | [`people/src/hog.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L520) | 成批量化方向并分配相邻两箱权重 | 每个像素独立生成两个偏移和两个贡献。 |

## 定义归属

### `people::GroundBasedPeopleDetectionApp::extractRGBFromPointCloud`

`people/include/pcl/people/impl/ground_based_people_detection_app.hpp`

- 代表函数　[`template <typename PointT> void pcl::people::GroundBasedPeopleDetectionApp<PointT>::extractRGBFromPointCloud (PointCloudPtr input_cloud, pcl::PointCloud<pcl::RGB>::Ptr& output_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp#L221)

### `people::GroundBasedPeopleDetectionApp::swapDimensions`

`people/include/pcl/people/impl/ground_based_people_detection_app.hpp`

- 代表函数　[`template <typename PointT> void pcl::people::GroundBasedPeopleDetectionApp<PointT>::swapDimensions (pcl::PointCloud<pcl::RGB>::Ptr& cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/ground_based_people_detection_app.hpp#L242)

### `people::PersonClassifier::resize`

`people/include/pcl/people/impl/person_classifier.hpp`

- 代表函数　[`template <typename PointT> void pcl::people::PersonClassifier<PointT>::resize (PointCloudPtr& input_image, PointCloudPtr& output_image, int width, int height)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp#L108)

### `people::PersonClassifier::evaluate`

`people/include/pcl/people/impl/person_classifier.hpp`

- 代表函数　[`template <typename PointT> double pcl::people::PersonClassifier<PointT>::evaluate (float height_person, float xc, float yc, PointCloudPtr& image)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_classifier.hpp#L211)

### `people::PersonCluster::init`

`people/include/pcl/people/impl/person_cluster.hpp`

- 代表函数　[`template <typename PointT> void pcl::people::PersonCluster<PointT>::init ( const PointCloudPtr& input_cloud, const pcl::PointIndices& indices, const Eigen::VectorXf& ground_coeffs, float sqrt_ground_coeffs, bool head_centroid, bool vertical)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/include/pcl/people/impl/person_cluster.hpp#L58)

### `people::HOG::gradMag`

`people/src/hog.cpp`

- 代表函数　[`void pcl::people::HOG::gradMag( float *I, int h, int w, int d, float *M, float *O ) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L69)

### `people::HOG::normalization`

`people/src/hog.cpp`

- 代表函数　[`void pcl::people::HOG::normalization (float *H, int h, int w, int bin_size, int n_orients, float clip, float *G) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L331)

### `people::HOG::compute`

`people/src/hog.cpp`

- 参数适配或转发，共用同一结果　[`void pcl::people::HOG::compute (float *I, int h, int w, int n_channels, int bin_size, int n_orients, bool soft_bin, float *descriptor)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L359)
- 代表函数　[`void pcl::people::HOG::compute (float *I, float *descriptor) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372)

### `people::HOG::grad1`

`people/src/hog.cpp`

- 代表函数　[`void pcl::people::HOG::grad1 (float *I, float *Gx, float *Gy, int h, int w, int x) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L407)

### `people::HOG::gradQuantize`

`people/src/hog.cpp`

- 代表函数　[`void pcl::people::HOG::gradQuantize (float *O, float *M, int *O0, int *O1, float *M0, float *M1, int n_orients, int nb, int n, float norm) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L520)
