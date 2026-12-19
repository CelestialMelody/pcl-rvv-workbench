# 二维角点窗口与响应

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

每个像素由局部二阶矩产生响应，优先共用矩计算。这里单查系数到分数的阶段。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `HarrisKeypoint2D::computeSecondMomentMatrix`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L107) · 推荐优化

同一窗口已确定，可同步归约平方与交叉项。

源码中的主要遍历范围为 `xx < endx`、`yy < endy`。

**批量操作**　跨窗口样本形成三项梯度矩。

[四种响应](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L229)对 XYZ 有限的中心调用同一助手。

按相邻中心并行，保留每个窗口先 xx 后 yy 的累加顺序，三个 float 分量依次是 Ix²、IxIy、Iy² 的和，不除以样本数。

两轴取裁边后的左闭右开区间，上界为中心加半窗。

[梯度准备](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L182)未在所有边缘写齐两方向导数，助手还会静态缓存首次宽高。

先用尺寸固定、两张梯度表完全赋值的对照，隔离未初始化读取和变尺寸风险。

**验收**　逐项比较内区、四边四角、非方窗、短行和尾块的三个和及舍入。

核对非有限中心跳过、非有限梯度传播，以及四种响应和选点，分开计时共享累加和各响应。

## `HarrisKeypoint2D::responseHarris`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L306) · 暂缓优化

单个窗口助手逐次返回三个系数，额外缓存可能超过节省。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L306)中的 `index < output_size` 核对批量边界。

**批量操作**　多像素同时计算行列式、迹和最终响应。

依赖共享二阶矩，先核对三个和，再只评估本层响应与输出。

复制 XYZ，非有限中心保持零响应。

迹非零时按原顺序计算 0.04 + det − 0.04 × trace × trace。

**相关计算**　[`HarrisKeypoint2D::computeSecondMomentMatrix`](harris.md#harriskeypoint2dcomputesecondmomentmatrix)。

**复筛**　以同一批窗口比较融合与单独写回，核对零迹、非有限值、边界和尾段。

能直接复用寄存器中的三个和且整次响应还有增益才做，额外缓存抵消节省则不做。

## `HarrisKeypoint2D::responseNoble`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L352) · 暂缓优化

单个窗口助手逐次返回三个系数，额外缓存可能超过节省。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L352)中的 `index < output_size` 核对批量边界。

**批量操作**　多像素同时计算行列式、迹和最终响应。

依赖共享二阶矩，先核对三个和，再只评估本层响应与输出。

复制 XYZ，非有限中心保持零响应。

迹非零时计算 det / trace。

**相关计算**　[`HarrisKeypoint2D::computeSecondMomentMatrix`](harris.md#harriskeypoint2dcomputesecondmomentmatrix)。

**复筛**　以同一批窗口比较融合与单独写回，核对零迹、非有限值、边界和尾段。

能直接复用寄存器中的三个和且整次响应还有增益才做，额外缓存抵消节省则不做。

## `HarrisKeypoint2D::responseLowe`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L398) · 暂缓优化

单个窗口助手逐次返回三个系数，额外缓存可能超过节省。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L398)中的 `index < output_size` 核对批量边界。

**批量操作**　多像素同时计算行列式、迹和最终响应。

依赖共享二阶矩，先核对三个和，再只评估本层响应与输出。

复制 XYZ，非有限中心保持零响应。

迹非零时计算 det / (trace × trace)。

**相关计算**　[`HarrisKeypoint2D::computeSecondMomentMatrix`](harris.md#harriskeypoint2dcomputesecondmomentmatrix)。

**复筛**　以同一批窗口比较融合与单独写回，核对零迹、非有限值、边界和尾段。

能直接复用寄存器中的三个和且整次响应还有增益才做，额外缓存抵消节省则不做。

## `HarrisKeypoint2D::responseTomasi`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L444) · 暂缓优化

单个窗口助手逐次返回三个系数，额外缓存可能超过节省。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L444)中的 `index < output_size` 核对批量边界。

**批量操作**　多像素同时计算行列式、迹和最终响应。

依赖共享二阶矩，先核对三个和，再只评估本层响应与输出。

复制 XYZ，非有限中心保持零响应。

保留平方差、交叉项和开方求较小特征值，不套用零迹分支。

**相关计算**　[`HarrisKeypoint2D::computeSecondMomentMatrix`](harris.md#harriskeypoint2dcomputesecondmomentmatrix)。

**复筛**　以同一批窗口比较融合与单独写回，核对零迹、非有限值、边界和尾段。

能直接复用寄存器中的三个和且整次响应还有增益才做，额外缓存抵消节省则不做。

## 本页定义

`keypoints/include/pcl/keypoints/impl/harris_2d.hpp`

- [`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::computeSecondMomentMatrix (std::size_t index, float* coefficients) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L107)，代表函数。
- [`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::responseHarris (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L306)，代表函数。
- [`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::responseNoble (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L352)，代表函数。
- [`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::responseLowe (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L398)，代表函数。
- [`template <typename PointInT, typename PointOutT, typename IntensityT> void pcl::HarrisKeypoint2D<PointInT, PointOutT, IntensityT>::responseTomasi (PointCloudOut &output) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/include/pcl/keypoints/impl/harris_2d.hpp#L444)，代表函数。
