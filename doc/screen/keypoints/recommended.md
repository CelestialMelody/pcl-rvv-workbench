# 推荐优化

本组共 12 项

[模块总览](report.md) · [逐文件覆盖](coverage.md)

| 函数 | 源码文件 | 向量化机会 | 推荐理由 |
| --- | --- | --- | --- |
| [`AgastKeypoint2D::detectKeypoints(PointCloudOut &output)`](analysis/image.md#agastkeypoint2ddetectkeypointspointcloudout-output) | [`keypoints/include/pcl/keypoints/impl/agast_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/agast_2d.hpp#L67) | 成批从点记录提取检测器图像 | 检测前整幅图已有规则点记录，强度抽取独立于角点搜索，先限定已知字段访问器。 |
| [`BriskKeypoint2D::detectKeypoints`](analysis/image.md#briskkeypoint2ddetectkeypoints) | [`keypoints/include/pcl/keypoints/impl/brisk_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/brisk_2d.hpp#L68) | 成批从点记录提取检测器图像 | 检测前整幅图已有规则点记录，强度抽取独立于角点搜索，先限定已知字段访问器。 |
| [`HarrisKeypoint2D::computeSecondMomentMatrix`](analysis/harris.md#harriskeypoint2dcomputesecondmomentmatrix) | [`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L107) | 跨窗口样本形成三项梯度矩 | 同一窗口已确定，可同步归约平方与交叉项。 |
| [`HarrisKeypoint3D::calculateNormalCovar`](analysis/response.md#harriskeypoint3dcalculatenormalcovar) | [`keypoints/include/pcl/keypoints/impl/harris_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_3d.hpp#L102) | 并行累加邻居法向或坐标外积 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`HarrisKeypoint3D::responseCurvature`](analysis/response.md#harriskeypoint3dresponsecurvature) | [`keypoints/include/pcl/keypoints/impl/harris_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_3d.hpp#L438) | 批量复制坐标并将曲率写成响应 | 坐标和曲率同下标配对，无须逐点构造再追加。 |
| [`HarrisKeypoint6D::calculateCombinedCovar`](analysis/response.md#harriskeypoint6dcalculatecombinedcovar) | [`keypoints/include/pcl/keypoints/impl/harris_6d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_6d.hpp#L75) | 并行累加邻居法向或坐标外积 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`ISSKeypoint3D::getScatterMatrix`](analysis/response.md#isskeypoint3dgetscattermatrix) | [`keypoints/include/pcl/keypoints/impl/iss_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/iss_3d.hpp#L164) | 并行累加邻居法向或坐标外积 | 点表确定后可复用一批分量形成各项贡献，间接读与保序归约计入整次成本。 |
| [`TrajkovicKeypoint2D::detectKeypoints`](analysis/image.md#trajkovickeypoint2ddetectkeypoints) | [`keypoints/include/pcl/keypoints/impl/trajkovic_2d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/trajkovic_2d.hpp#L85) | 跨窗口中心并行计算方向差与角点响应 | 每个候选中心的方向差独立，先在内区按行计算，再按原顺序做抑制和收集。 |
| [`TrajkovicKeypoint3D::detectKeypoints`](analysis/image.md#trajkovickeypoint3ddetectkeypoints) | [`keypoints/include/pcl/keypoints/impl/trajkovic_3d.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/trajkovic_3d.hpp#L97) | 跨窗口中心并行计算方向差与角点响应 | 每个候选中心的方向差独立，先在内区按行计算，再按原顺序做抑制和收集。 |
| [`AgastKeypoint2D::detectKeypoints(PointCloud<PointUV> &output)`](analysis/image.md#agastkeypoint2ddetectkeypointspointcloudpointuv-output) | [`keypoints/src/agast_2d.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L44) | 成批从点记录提取检测器图像 | 检测前整幅图已有规则点记录，强度抽取独立于角点搜索，先限定已知字段访问器。 |
| [`NarfKeypoint::calculateSparseInterestImage`](analysis/narf.md#narfkeypointcalculatesparseinterestimage) | [`keypoints/src/narf_keypoint.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L422) | 分块检查量程与边界标志，连续写入 0 或 2 | 邻域扩展前有独立的整图扫描，按像素合并判定可减少分支和有效像素的重复写入。 |
| [`NarfKeypoint::calculateInterestPoints`](analysis/narf.md#narfkeypointcalculateinterestpoints) | [`keypoints/src/narf_keypoint.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L703) | 按行并行筛选量程和兴趣值，再检查局部极大值 | 排序前已取得整幅兴趣图，成批比较可减少逐像素分支，按行序交回通过的中心。 |

## 定义归属

### `AgastKeypoint2D::detectKeypoints(PointCloudOut &output)`

`keypoints/include/pcl/keypoints/impl/agast_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT> void pcl::AgastKeypoint2D<PointInT, PointOutT>::detectKeypoints (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/agast_2d.hpp#L67)

### `BriskKeypoint2D::detectKeypoints`

`keypoints/include/pcl/keypoints/impl/brisk_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::BriskKeypoint2D<PointInT, PointOutT, IntensityT>::detectKeypoints (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/brisk_2d.hpp#L68)

### `HarrisKeypoint2D::computeSecondMomentMatrix`

`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::computeSecondMomentMatrix (std::size_t index, float* coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L107)

### `HarrisKeypoint3D::calculateNormalCovar`

`keypoints/include/pcl/keypoints/impl/harris_3d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename NormalT> void pcl::HarrisKeypoint3D<PointInT, PointOutT, NormalT>::calculateNormalCovar (const pcl::Indices& neighbors, float* coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_3d.hpp#L102)

### `HarrisKeypoint3D::responseCurvature`

`keypoints/include/pcl/keypoints/impl/harris_3d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename NormalT> void pcl::HarrisKeypoint3D<PointInT, PointOutT, NormalT>::responseCurvature (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_3d.hpp#L438)

### `HarrisKeypoint6D::calculateCombinedCovar`

`keypoints/include/pcl/keypoints/impl/harris_6d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename NormalT> void pcl::HarrisKeypoint6D<PointInT, PointOutT, NormalT>::calculateCombinedCovar (const pcl::Indices& neighbors, float* coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_6d.hpp#L75)

### `ISSKeypoint3D::getScatterMatrix`

`keypoints/include/pcl/keypoints/impl/iss_3d.hpp`

- 代表函数　[`template<typename PointInT, typename PointOutT, typename NormalT> void pcl::ISSKeypoint3D<PointInT, PointOutT, NormalT>::getScatterMatrix (const int& current_index, Eigen::Matrix3d &cov_m)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/iss_3d.hpp#L164)

### `TrajkovicKeypoint2D::detectKeypoints`

`keypoints/include/pcl/keypoints/impl/trajkovic_2d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::TrajkovicKeypoint2D<PointInT, PointOutT, IntensityT>::detectKeypoints (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/trajkovic_2d.hpp#L85)

### `TrajkovicKeypoint3D::detectKeypoints`

`keypoints/include/pcl/keypoints/impl/trajkovic_3d.hpp`

- 代表函数　[`template <typename PointInT, typename PointOutT, typename NormalT> void pcl::TrajkovicKeypoint3D<PointInT, PointOutT, NormalT>::detectKeypoints (PointCloudOut &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/trajkovic_3d.hpp#L97)

### `AgastKeypoint2D::detectKeypoints(PointCloud<PointUV> &output)`

`keypoints/src/agast_2d.cpp`

- 代表函数　[`void pcl::AgastKeypoint2D<pcl::PointXYZ, pcl::PointUV>::detectKeypoints (pcl::PointCloud<pcl::PointUV> &output)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/agast_2d.cpp#L44)

### `NarfKeypoint::calculateSparseInterestImage`

`keypoints/src/narf_keypoint.cpp`

- 代表函数　[`void pcl::NarfKeypoint::calculateSparseInterestImage ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L422)

### `NarfKeypoint::calculateInterestPoints`

`keypoints/src/narf_keypoint.cpp`

- 代表函数　[`void pcl::NarfKeypoint::calculateInterestPoints ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/src/narf_keypoint.cpp#L703)
