# 距离图的像素统计与重采样

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按图像宽度分块，读写同一底层数据时保留原分支。

核对无观测、正负无穷、NaN、奇数宽高和图像偏移。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `RangeImage::get1dPointAverage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L808) · 暂缓优化

失效样本或中断会缩短实际扫描。

源码中的遍历范围为 `step<no_of_points`。

**批量操作**　按同一射线成批计算平均值所需分量。

**复筛**　记录给定步长下首个中断位置，比较前缀掩码与额外读取成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `RangeImage::getAverageEuclideanDistance`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L863) · 暂缓优化

失效样本或中断会缩短实际扫描。

源码中的遍历范围为 `i<max_steps`。

**批量操作**　按同一射线成批计算平均值所需分量。

**复筛**　记录给定步长下首个中断位置，比较前缀掩码与额外读取成本。

若存在可达的批次且节省超过整理、分流及回退成本，转入推荐，否则列为不做。

## `RangeImage::getSurfaceInformation`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L971) · 推荐优化

窗口半径可调，逐行有效性判断及几何量独立，后续排序或求解不限制前段。

源码中的主要遍历范围为 `y2<=y+radius`、`x2<=x+radius`、`neighbor_idx<neighbor_counter`、`neighbor_idx2<neighbor_counter`。

**批量操作**　按窗口行计算有效邻点的距离并紧凑写表。

**验收**　边缘按原坐标检查，保留距离排序、近邻截断与后续法向统计。

## `RangeImage::getSquaredDistanceOfNthNeighbor`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1058) · 推荐优化

窗口半径可调，逐行有效性判断及几何量独立，后续排序或求解不限制前段。

源码中的主要遍历范围为 `y2<=y+radius`、`x2<=x+radius`。

**批量操作**　按窗口行计算有效邻点的距离并紧凑写表。

**验收**　边缘按原坐标检查，保留距离排序、近邻截断与后续法向统计。

## `RangeImage::getCurvature`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1107) · 暂缓优化

仅窗口判界和有限性可直接分块，VectorAverage::add 逐点更新均值和协方差。

**批量操作**　批量判断窗口位置有效性并按原序送入累计器。

**复筛**　检查有效掩码生成与压缩后顺序累加的总成本，预筛净省时才做，否则停止。

## `RangeImage::getAverageViewPoint`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1132) · 推荐优化

每个点提供一组视点坐标，三分量共用有效计数。

源码中的遍历范围为 `point_cloud.points`。

**批量操作**　同步验证视点的三个分量并归约。

**验收**　任一分量非有限则整点跳过，检查零计数输出。

## `BearingAngleImage::generateBAImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/bearing_angle_image.cpp#L88) · 推荐优化

上下两行的错位读取固定，角度前后的代数与写回均能分批执行。

源码中的主要遍历范围为 `i < height - 1`、`j < width - 1`。

**批量操作**　跨列计算对角点对的三组模方与灰度打包。

**验收**　保留 getAngle 中两处零模判断和逐项 acos，核对首行、末列、颜色字节与坐标来源。

## `RangeImage::recalculate3DPointPositions`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L264) · 暂缓优化

具体投影、局部邻域和逐点角度开销决定可合批比例。

源码中的主要遍历范围为 `y < static_cast<int>(height)`、`x < static_cast<int>(width)`。

**批量操作**　对相邻像素批算射线方向或角度输入。

**复筛**　分投影类型核对可直接取样的内区与角度计算成本，验证特殊射线及缺测点。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `RangeImage::getRangesArray`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L279) · 推荐优化

固定步长允许跳过其他点字段，减少逐点取值和条件分支。

源码中的遍历范围为 `i<arraySize`。

**批量操作**　跨点读取距离字段并抽取、判别或归约。

**验收**　抽取时原值照存，替换时仅处理无穷，极值只接收有限量。

## `RangeImage::getIntegralImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L291) · 暂缓优化

左侧积分值存在递推且浮点重排影响后续窗口差分。

源码中的主要遍历范围为 `y < static_cast<int>(height)`、`x < static_cast<int>(width)`。

**批量操作**　成批构造距离与有效计数的行前缀。

**复筛**　检查跨块进位误差和整数计数开销能否同时满足下游窗口精度与节省。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `RangeImage::setUnseenToMaxRange`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L336) · 推荐优化

固定步长允许跳过其他点字段，减少逐点取值和条件分支。

源码中的遍历范围为 `points`。

原测试为 isinf，正负无穷都写正无穷，NaN 和任意有限值保持不变。

**批量操作**　跨点读取距离字段并抽取、判别或归约。

**验收**　抽取时原值照存，替换时仅处理无穷，极值只接收有限量。

## `RangeImage::getHalfImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L345) · 推荐优化

各输出块的采样偏移规则一致。

源码中的主要遍历范围为 `dst_y < static_cast<int>(half_image.height)`、`dst_x < static_cast<int>(half_image.width)`、`src_x<=src_x_max`、`src_y<=src_y_max`。

**批量操作**　跨目标像素并行选择源块代表点。

**验收**　保持块内原比较次序，核对无观测与等距时选中的完整点。

## `RangeImage::getSubImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L387) · 推荐优化

各输出块的采样偏移规则一致。

源码中的主要遍历范围为 `dst_y < static_cast<int>(sub_image.height)`、`dst_x < static_cast<int>(sub_image.width)`、`src_x<=src_x_max`、`src_y<=src_y_max`。

**批量操作**　跨目标像素并行选择源块代表点。

**验收**　保持块内原比较次序，核对无观测与等距时选中的完整点。

## `RangeImage::getMinMaxRanges`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L432) · 推荐优化

固定步长允许跳过其他点字段，减少逐点取值和条件分支。

源码中的遍历范围为 `points`。

**批量操作**　跨点读取距离字段并抽取、判别或归约。

**验收**　抽取时原值照存，替换时仅处理无穷，极值只接收有限量。

## `RangeImage::getSurfaceAngleChangeImages`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L715) · 暂缓优化

具体投影、局部邻域和逐点角度开销决定可合批比例。

源码中的主要遍历范围为 `y<static_cast<int>(height)`、`x<static_cast<int>(width)`。

**批量操作**　对相邻像素批算射线方向或角度输入。

**复筛**　分投影类型核对可直接取样的内区与角度计算成本，验证特殊射线及缺测点。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `RangeImage::getAcutenessValueImages`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L733) · 暂缓优化

具体投影、局部邻域和逐点角度开销决定可合批比例。

源码中的主要遍历范围为 `y<static_cast<int>(height)`、`x<static_cast<int>(width)`。

**批量操作**　对相邻像素批算射线方向或角度输入。

**复筛**　分投影类型核对可直接取样的内区与角度计算成本，验证特殊射线及缺测点。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `RangeImage::getImpactAngleImageBasedOnLocalNormals`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L753) · 暂缓优化

具体投影、局部邻域和逐点角度开销决定可合批比例。

源码中的主要遍历范围为 `y<static_cast<int>(height)`、`x<static_cast<int>(width)`。

**批量操作**　对相邻像素批算射线方向或角度输入。

**复筛**　分投影类型核对可直接取样的内区与角度计算成本，验证特殊射线及缺测点。

若能证明结果等价且保留独立批量工作，转入推荐，否则维持普通路径并列为不做。

## `RangeImage::extractFarRanges`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L805) · 推荐优化

字段定位完成后每点执行同样的解包和判别。

源码中的主要遍历范围为 `d < static_cast<int>(point_cloud_data.fields.size())`、`point_idx < point_cloud_data.width*point_cloud_data.height`。

**批量操作**　用字段掩码提取远点并按序紧凑写入。

**验收**　覆盖缺字段、视点和无效坐标组合，核对输出数量和次序。

## `RangeImage::getBlurredImageUsingIntegralImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L916) · 推荐优化

积分图四角或小窗口内的相对偏移固定。

源码中的主要遍历范围为 `y<static_cast<int>(height)`、`x<static_cast<int>(width)`。

**批量操作**　对相邻输出成批计算窗口范围均值。

**验收**　保留无效中心和分母判断，较大半径沿用积分图分流，计时包括重算坐标。

## `RangeImage::getBlurredImage`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L962) · 推荐优化

窗口半径可调，逐行有效性判断及几何量独立，后续排序或求解不限制前段。

源码中的主要遍历范围为 `y < static_cast<int>(height)`、`x < static_cast<int>(width)`、`y2<y+blur_radius`、`x2<x+blur_radius`。

**批量操作**　对相邻输出成批计算窗口范围均值。

**相关计算**　[`RangeImage::getBlurredImageUsingIntegralImage`](range.md#rangeimagegetblurredimageusingintegralimage)。

**验收**　保留无效中心和分母判断，较大半径沿用积分图分流，计时包括重算坐标。

## 本页定义

`common/include/pcl/range_image/impl/range_image.hpp`

- [`void pcl::RangeImage::get1dPointAverage (int x, int y, int delta_x, int delta_y, int no_of_points, PointWithRange& average_point) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L808)，代表函数。
- [`float pcl::RangeImage::getAverageEuclideanDistance (int x, int y, int offset_x, int offset_y, int max_steps) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L863)，代表函数。
- [`bool pcl::RangeImage::getSurfaceInformation (int x, int y, int radius, const Eigen::Vector3f& point, int no_of_closest_neighbors, int step_size, float& max_closest_neighbor_distance_squared, Eigen::Vector3f& normal, Eigen::Vector3f& mean, Eigen::Vector3f& eigen_values, Eigen::Vector3f* normal_all_neighbors, Eigen::Vector3f* mean_all_neighbors, Eigen::Vector3f* eigen_values_all_neighbors) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L971)，代表函数。
- [`float pcl::RangeImage::getSquaredDistanceOfNthNeighbor (int x, int y, int radius, int n, int step_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1058)，代表函数。
- [`float pcl::RangeImage::getCurvature (int x, int y, int radius, int step_size) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1107)，代表函数。
- [`template <typename PointCloudTypeWithViewpoints> Eigen::Vector3f pcl::RangeImage::getAverageViewPoint (const PointCloudTypeWithViewpoints& point_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/include/pcl/range_image/impl/range_image.hpp#L1132)，代表函数。

`common/src/bearing_angle_image.cpp`

- [`void pcl::BearingAngleImage::generateBAImage (PointCloud<PointXYZ>& point_cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/bearing_angle_image.cpp#L88)，代表函数。

`common/src/range_image.cpp`

- [`void pcl::RangeImage::recalculate3DPointPositions ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L264)，代表函数。
- [`float* pcl::RangeImage::getRangesArray () const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L279)，代表函数。
- [`void pcl::RangeImage::getIntegralImage (float*& integral_image, int*& valid_points_num_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L291)，代表函数。
- [`void pcl::RangeImage::setUnseenToMaxRange ()`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L336)，代表函数。
- [`void pcl::RangeImage::getHalfImage (RangeImage& half_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L345)，代表函数。
- [`void pcl::RangeImage::getSubImage (int sub_image_image_offset_x, int sub_image_image_offset_y, int sub_image_width, int sub_image_height, int combine_pixels, RangeImage& sub_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L387)，代表函数。
- [`void pcl::RangeImage::getMinMaxRanges (float& min_range, float& max_range) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L432)，代表函数。
- [`void pcl::RangeImage::getSurfaceAngleChangeImages (int radius, float*& angle_change_image_x, float*& angle_change_image_y) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L715)，代表函数。
- [`void pcl::RangeImage::getAcutenessValueImages (int pixel_distance, float*& acuteness_value_image_x, float*& acuteness_value_image_y) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L733)，代表函数。
- [`float* pcl::RangeImage::getImpactAngleImageBasedOnLocalNormals (int radius) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L753)，代表函数。
- [`void pcl::RangeImage::extractFarRanges (const pcl::PCLPointCloud2& point_cloud_data, PointCloud<PointWithViewpoint>& far_ranges)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L805)，代表函数。
- [`void pcl::RangeImage::getBlurredImageUsingIntegralImage (int blur_radius, float* integral_image, int* valid_points_num_image, RangeImage& blurred_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L916)，代表函数。
- [`void pcl::RangeImage::getBlurredImage (int blur_radius, RangeImage& blurred_image) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/src/range_image.cpp#L962)，代表函数。
