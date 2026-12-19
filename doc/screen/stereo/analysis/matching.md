# 立体匹配与代价聚合

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

按视差维并行或按图像行分块，保留相邻列的递推关系。

检查并列最优、最大视差、左右边界、亚像素拟合及置信度筛选。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `doStereoRatioFilter`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L47) · 推荐优化

两种匹配器都传入连续代价数组，排除邻域后可按段并行求次小。

输入来自 [块匹配](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_block_based.cpp#L48) 与 [自适应匹配](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_adaptive_cost_so.cpp#L54)，当 dbest 靠近端点时须单查两个半开区间，不能把潜在的越界读取当作参考值。

只要原比较实现可用，先从两个非空范围开始验证，分别比较整数与浮点代价，不能改变相等时返回的最佳编号。

**批量操作**　分别归约最佳视差邻域两旁的最小代价。

**验收**　仅覆盖两段均可解引用的区间，边缘 dbest 单查原指针范围，保留比例等号和负二返回。

## `AdaptiveCostSOStereoMatching::compute_impl`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_adaptive_cost_so.cpp#L54) · 推荐优化

前一列完成后当前各视差可共同读取旧列与相邻视差。

源码中的主要遍历范围为 `d < width_`、`j <= radius_`、`j < 256`、`y < height_ - radius_`、`x < width_`。

**批量操作**　按视差并行形成自适应代价、前后向转移与极值。

**相关计算**　[`doStereoRatioFilter`](matching.md#dostereoratiofilter)。

**验收**　先归约旧列最小值，再做邻差惩罚，双向合并后保持最佳位置和次优过滤。

## `BlockBasedStereoMatching::compute_impl`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_block_based.cpp#L48) · 推荐优化

滑动状态在不同视差间独立，整数差值可扩宽累加。

源码中的主要遍历范围为 `d < width_`、`x < max_disp_ + x_off_ + n`、`d < max_disp_`、`y < n`、`x < width_ - radius_`。

**批量操作**　沿视差批算绝对差、滑窗增减和最小值。

**相关计算**　[`doStereoRatioFilter`](matching.md#dostereoratiofilter)。

**验收**　保持窗口初始化、加减次序和首个最佳视差，峰值检查及插值仍逐位置处理。

## `GrayStereoMatching::preProcessing`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L337) · 推荐优化

各列状态独立，横向滚动和完成后可分块减均值。

源码中的主要遍历范围为 `x < n`、`y < n`、`x < width_ - radius`、`y <= radius`、`x < width_`。

**批量操作**　跨列更新竖向窗口和并批量限幅。

**验收**　保持行间更新与水平进位，核对边框、整除和截断。

## `GrayStereoMatching::imgFlip`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L399) · 推荐优化

暂存行已消除源和目标覆盖，可用负步长减少逐像素搬移。

源码中的主要遍历范围为 `j < height_`、`i < width_`。

**批量操作**　反向读取行内像素并批量写回。

**验收**　覆盖单列与奇数宽度。

## `GrayStereoMatching::compute(PointCloud<RGB>& ref, PointCloud<RGB>& trg)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L415) · 推荐优化

两个输入各自按相同通道公式生成整帧灰度。

源码中的主要遍历范围为 `j < ref.height`、`i < ref.width`。

**批量操作**　批量拆色并求左右图灰度。

**相关计算**　[`GrayStereoMatching::compute(unsigned char* ref_img, unsigned char* trg_img, int width, int height)`](matching.md#graystereomatchingcomputeunsigned-char-ref_img-unsigned-char-trg_img-int-width-int-height)。

**验收**　保留通道求和类型和比例，再对照最终视差图。

## `GrayStereoMatching::compute(unsigned char* ref_img, unsigned char* trg_img, int width, int height)`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L461) · 推荐优化

匹配调用完成后有独立整图的搬移和加法。

源码中的主要遍历范围为 `j < height_`、`i < width_`。

**批量操作**　反转回配结果并条件更新正视差偏移。

**相关计算**　[`GrayStereoMatching::preProcessing`](matching.md#graystereomatchingpreprocessing)、[`GrayStereoMatching::imgFlip`](matching.md#graystereomatchingimgflip)、[`StereoMatching::leftRightCheck`](disparity.md#stereomatchingleftrightcheck)。

**验收**　检查左右一致性开关、负哨兵和乘 16 的偏移值。

## 本页定义

`stereo/include/pcl/stereo/stereo_matching.h`

- [`template <class T> short int pcl::doStereoRatioFilter(const T* const acc, short int dbest, T sad_min, int ratio_filter, int maxdisp, int precision = 100)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/include/pcl/stereo/stereo_matching.h#L47)，代表函数。

`stereo/src/stereo_adaptive_cost_so.cpp`

- [`void pcl::AdaptiveCostSOStereoMatching::compute_impl(unsigned char* ref_img, unsigned char* trg_img)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_adaptive_cost_so.cpp#L54)，代表函数。

`stereo/src/stereo_block_based.cpp`

- [`void pcl::BlockBasedStereoMatching::compute_impl(unsigned char* ref_img, unsigned char* trg_img)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_block_based.cpp#L48)，代表函数。

`stereo/src/stereo_matching.cpp`

- [`void pcl::GrayStereoMatching::preProcessing(unsigned char* img, unsigned char* pp_img)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L337)，代表函数。
- [`void pcl::GrayStereoMatching::imgFlip(unsigned char*& img)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L399)，代表函数。
- [`void pcl::GrayStereoMatching::compute(pcl::PointCloud<pcl::RGB>& ref, pcl::PointCloud<pcl::RGB>& trg)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L415)，代表函数。
- [`void pcl::GrayStereoMatching::compute(unsigned char* ref_img, unsigned char* trg_img, int width, int height)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/src/stereo_matching.cpp#L461)，代表函数。
