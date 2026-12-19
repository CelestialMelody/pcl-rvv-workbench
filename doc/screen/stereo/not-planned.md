# 不做优化

本组共 71 个函数定义

[模块总览](report.md) · [逐文件覆盖](coverage.md)

## stereo/include/pcl/stereo/impl/disparity_map_converter.hpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> pcl::DisparityMapConverter<PointT>::DisparityMapConverter()` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L49) | — | 函数体为空，仅保留接口或初始化列表。 |
| `template <typename PointT> pcl::DisparityMapConverter<PointT>::~DisparityMapConverter() = default` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L54) | — | 显式默认定义，未提供自有计算体。 |
| `template <typename PointT> inline void pcl::DisparityMapConverter<PointT>::setImageCenterX(const float center_x)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L57) | — | 仅更新 `center_x_`，无逐项遍历。 |
| `template <typename PointT> inline float pcl::DisparityMapConverter<PointT>::getImageCenterX() const` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L64) | — | 仅返回 `center_x_` 的当前值。 |
| `template <typename PointT> inline void pcl::DisparityMapConverter<PointT>::setImageCenterY(const float center_y)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L71) | — | 仅更新 `center_y_`，无逐项遍历。 |
| `template <typename PointT> inline float pcl::DisparityMapConverter<PointT>::getImageCenterY() const` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L78) | — | 仅返回 `center_y_` 的当前值。 |
| `template <typename PointT> inline void pcl::DisparityMapConverter<PointT>::setFocalLength(const float focal_length)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L85) | — | 仅更新 `focal_length_`，无逐项遍历。 |
| `template <typename PointT> inline float pcl::DisparityMapConverter<PointT>::getFocalLength() const` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L92) | — | 仅返回 `focal_length_` 的当前值。 |
| `template <typename PointT> inline void pcl::DisparityMapConverter<PointT>::setBaseline(const float baseline)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L99) | — | 仅更新 `baseline_`，无逐项遍历。 |
| `template <typename PointT> inline float pcl::DisparityMapConverter<PointT>::getBaseline() const` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L106) | — | 仅返回 `baseline_` 的当前值。 |
| `template <typename PointT> inline void pcl::DisparityMapConverter<PointT>::setDisparityThresholdMin( const float disparity_threshold_min)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L113) | — | 仅更新 `disparity_threshold_min_`，无逐项遍历。 |
| `template <typename PointT> inline float pcl::DisparityMapConverter<PointT>::getDisparityThresholdMin() const` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L121) | — | 仅返回 `disparity_threshold_min_` 的当前值。 |
| `template <typename PointT> inline void pcl::DisparityMapConverter<PointT>::setDisparityThresholdMax( const float disparity_threshold_max)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L128) | — | 仅更新 `disparity_threshold_max_`，无逐项遍历。 |
| `template <typename PointT> inline float pcl::DisparityMapConverter<PointT>::getDisparityThresholdMax() const` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L136) | — | 仅返回 `disparity_threshold_max_` 的当前值。 |
| `template <typename PointT> void pcl::DisparityMapConverter<PointT>::setImage( const pcl::PointCloud<pcl::RGB>::ConstPtr& image)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L143) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> pcl::PointCloud<pcl::RGB>::Ptr pcl::DisparityMapConverter<PointT>::getImage()` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L157) | — | 本层调用 `image_pointer`，没有独立的批量读写。 |
| `template <typename PointT> bool pcl::DisparityMapConverter<PointT>::loadDisparityMap(const std::string& file_name)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L166) | — | 按格式逐项处理记录，游标和下一次读写取决于当前内容。 |
| `template <typename PointT> bool pcl::DisparityMapConverter<PointT>::loadDisparityMap(const std::string& file_name, const std::size_t width, const std::size_t height)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L195) | — | 本层调用 `loadDisparityMap`，没有独立的批量读写。 |
| `template <typename PointT> void pcl::DisparityMapConverter<PointT>::setDisparityMap( const std::vector<float>& disparity_map)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L209) | — | 仅更新 `disparity_map_`，无逐项遍历。 |
| `template <typename PointT> void pcl::DisparityMapConverter<PointT>::setDisparityMap( const std::vector<float>& disparity_map, const std::size_t width, const std::size_t height)` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L217) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `template <typename PointT> std::vector<float> pcl::DisparityMapConverter<PointT>::getDisparityMap()` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L230) | — | 仅返回 `disparity_map_` 的当前值。 |
| `template <typename PointT> pcl::PointXYZ pcl::DisparityMapConverter<PointT>::translateCoordinates(std::size_t row, std::size_t column, float disparity) const` | [`stereo/include/pcl/stereo/impl/disparity_map_converter.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/impl/disparity_map_converter.hpp#L294) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## stereo/include/pcl/stereo/stereo_grabber.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <typename PointT> pcl::StereoGrabber<PointT>::StereoGrabber( const std::pair<std::string, std::string>& pair_files, float frames_per_second, bool repeat)` | [`stereo/include/pcl/stereo/stereo_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_grabber.h#L148) | — | 仅更新 `signal_`，无逐项遍历。 |
| `template <typename PointT> pcl::StereoGrabber<PointT>::StereoGrabber( const std::vector<std::pair<std::string, std::string>>& files, float frames_per_second, bool repeat)` | [`stereo/include/pcl/stereo/stereo_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_grabber.h#L159) | — | 仅更新 `signal_`，无逐项遍历。 |
| `template <typename PointT> void pcl::StereoGrabber<PointT>::publish(const pcl::PCLPointCloud2& blob, const Eigen::Vector4f& origin, const Eigen::Quaternionf& orientation) const` | [`stereo/include/pcl/stereo/stereo_grabber.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_grabber.h#L170) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |

## stereo/include/pcl/stereo/stereo_matching.h

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `template <class T> inline short int pcl::doStereoPeakFilter(const T* const acc, short int dbest, int peak_filter, int maxdisp)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L67) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `void pcl::StereoMatching::setMaxDisparity(int max_disp)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L120) | — | 仅更新 `max_disp_`，无逐项遍历。 |
| `void pcl::StereoMatching::setXOffset(int x_off)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L131) | — | 仅更新 `x_off_`，无逐项遍历。 |
| `void pcl::StereoMatching::setRatioFilter(int ratio_filter)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L143) | — | 仅更新 `ratio_filter_`，无逐项遍历。 |
| `void pcl::StereoMatching::setPeakFilter(int peak_filter)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L154) | — | 仅更新 `peak_filter_`，无逐项遍历。 |
| `void pcl::StereoMatching::setPreProcessing(bool is_pre_proc)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L165) | — | 仅更新 `is_pre_proc_`，无逐项遍历。 |
| `void pcl::StereoMatching::setLeftRightCheck(bool is_lr_check)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L178) | — | 仅更新 `is_lr_check_`，无逐项遍历。 |
| `void pcl::StereoMatching::setLeftRightCheckThreshold(int lr_check_th)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L191) | — | 仅更新 `lr_check_th_`，无逐项遍历。 |
| `inline short int pcl::StereoMatching::computeStereoSubpixel(int dbest, int s1, int s2, int s3)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L343) | — | 在一次调用中处理单个对象或固定字段，没有独立数组遍历。 |
| `inline short int pcl::StereoMatching::computeStereoSubpixel(int dbest, float s1, float s2, float s3)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L352) | — | 本层调用 `floor`，没有独立的批量读写。 |
| `pcl::BlockBasedStereoMatching::~BlockBasedStereoMatching() override = default` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L431) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::BlockBasedStereoMatching::setRadius(int radius)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L437) | — | 仅更新 `radius_`，无逐项遍历。 |
| `pcl::AdaptiveCostSOStereoMatching::~AdaptiveCostSOStereoMatching() override = default` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L468) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::AdaptiveCostSOStereoMatching::setRadius(int radius)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L474) | — | 仅更新 `radius_`，无逐项遍历。 |
| `void pcl::AdaptiveCostSOStereoMatching::setGammaS(int gamma_s)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L485) | — | 仅更新 `gamma_s_`，无逐项遍历。 |
| `void pcl::AdaptiveCostSOStereoMatching::setGammaC(int gamma_c)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L496) | — | 仅更新 `gamma_c_`，无逐项遍历。 |
| `void pcl::AdaptiveCostSOStereoMatching::setSmoothWeak(int smoothness_weak)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L505) | — | 仅更新 `smoothness_weak_`，无逐项遍历。 |
| `void pcl::AdaptiveCostSOStereoMatching::setSmoothStrong(int smoothness_strong)` | [`stereo/include/pcl/stereo/stereo_matching.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L514) | — | 仅更新 `smoothness_strong_`，无逐项遍历。 |

## stereo/src/digital_elevation_map.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::DigitalElevationMapBuilder::DigitalElevationMapBuilder() = default` | [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L41) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::DigitalElevationMapBuilder::~DigitalElevationMapBuilder() = default` | [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L43) | — | 显式默认定义，未提供自有计算体。 |
| `void pcl::DigitalElevationMapBuilder::setResolution(std::size_t resolution_column, std::size_t resolution_disparity)` | [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L45) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `size_t pcl::DigitalElevationMapBuilder::getColumnResolution() const` | [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L53) | — | 仅返回 `resolution_column_` 的当前值。 |
| `size_t pcl::DigitalElevationMapBuilder::getDisparityResolution() const` | [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L59) | — | 仅返回 `resolution_disparity_` 的当前值。 |
| `void pcl::DigitalElevationMapBuilder::setMinPointsInCell(std::size_t min_points_in_cell)` | [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L65) | — | 仅更新 `min_points_in_cell_`，无逐项遍历。 |
| `size_t pcl::DigitalElevationMapBuilder::getMinPointsInCell() const` | [`stereo/src/digital_elevation_map.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/digital_elevation_map.cpp#L71) | — | 仅返回 `min_points_in_cell_` 的当前值。 |

## stereo/src/stereo_adaptive_cost_so.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::AdaptiveCostSOStereoMatching::AdaptiveCostSOStereoMatching()` | [`stereo/src/stereo_adaptive_cost_so.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_adaptive_cost_so.cpp#L42) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |

## stereo/src/stereo_block_based.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::BlockBasedStereoMatching::BlockBasedStereoMatching()` | [`stereo/src/stereo_block_based.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_block_based.cpp#L42) | — | 仅更新 `radius_`，无逐项遍历。 |

## stereo/src/stereo_grabber.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::StereoGrabberBase::StereoGrabberImpl::StereoGrabberImpl( pcl::StereoGrabberBase& grabber, const std::pair<std::string, std::string>& pair_files, float frames_per_second, bool repeat)` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L72) | — | 仅更新 `pair_iterator_`，无逐项遍历。 |
| `pcl::StereoGrabberBase::StereoGrabberImpl::StereoGrabberImpl( pcl::StereoGrabberBase& grabber, const std::vector<std::pair<std::string, std::string>>& files, float frames_per_second, bool repeat)` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L90) | — | 仅更新 `pair_iterator_`，无逐项遍历。 |
| `void pcl::StereoGrabberBase::StereoGrabberImpl::readAhead()` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L108) | — | 本层调用 `end`，没有独立的批量读写。 |
| `void pcl::StereoGrabberBase::StereoGrabberImpl::trigger()` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L124) | — | 本层调用 `publish`，没有独立的批量读写。 |
| `pcl::StereoGrabberBase::StereoGrabberBase( const std::pair<std::string, std::string>& pair_files, float frames_per_second, bool repeat)` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L138) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::StereoGrabberBase::StereoGrabberBase( const std::vector<std::pair<std::string, std::string>>& files, float frames_per_second, bool repeat)` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L146) | — | 函数体为空，仅保留接口或初始化列表。 |
| `pcl::StereoGrabberBase::~StereoGrabberBase() noexcept` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L154) | — | 释放对象资源，未承担逐元素数值变换。 |
| `void pcl::StereoGrabberBase::start()` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L161) | — | 本层调用 `start`，没有独立的批量读写。 |
| `void pcl::StereoGrabberBase::stop()` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L173) | — | 本层调用 `stop`，没有独立的批量读写。 |
| `void pcl::StereoGrabberBase::trigger()` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L183) | — | 本层调用 `trigger`，没有独立的批量读写。 |
| `bool pcl::StereoGrabberBase::isRunning() const` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L192) | — | 仅返回 `impl_->running_` 的当前值。 |
| `std::string pcl::StereoGrabberBase::getName() const` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L199) | — | 处理单个对象的参数或状态，没有跨记录的计算。 |
| `void pcl::StereoGrabberBase::rewind()` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L206) | — | 仅更新 `impl_->pair_iterator_`，无逐项遍历。 |
| `float pcl::StereoGrabberBase::getFramesPerSecond() const` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L213) | — | 仅返回 `impl_->frames_per_second_` 的当前值。 |
| `bool pcl::StereoGrabberBase::isRepeatOn() const` | [`stereo/src/stereo_grabber.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_grabber.cpp#L220) | — | 仅返回 `impl_->repeat_` 的当前值。 |

## stereo/src/stereo_matching.cpp

| 函数 | 源码文件 | 向量化机会 | 不做原因 |
| --- | --- | --- | --- |
| `pcl::StereoMatching::StereoMatching()` | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L44) | — | 初始化一个实例及其成员，批量计算在后续接口执行。 |
| `pcl::StereoMatching::~StereoMatching()` | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L70) | — | 释放对象资源，未承担逐元素数值变换。 |
| `pcl::GrayStereoMatching::GrayStereoMatching() = default` | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L331) | — | 显式默认定义，未提供自有计算体。 |
| `pcl::GrayStereoMatching::~GrayStereoMatching() = default` | [`stereo/src/stereo_matching.cpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L334) | — | 显式默认定义，未提供自有计算体。 |
