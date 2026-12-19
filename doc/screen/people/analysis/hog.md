# 人体梯度直方图

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

HOG::compute 的梯度、方向量化和归一化按列存放，RV64 使用非 SSE2 分支。

以单通道和多通道、列高非四倍数及方向跨零的图像逐槽对照。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `people::HOG::gradMag`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L69) · 推荐优化

每行的梯度平方比较相互独立，方向查表可以聚集。

源码中的主要遍历范围为 `x<w`、`c<d`、`y<d*h4/4`、`y<h4/4`、`y<h`。

由 [HOG 计算](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372) 的一帧通道或描述子供批，图像索引按列连续，SSE2 快路的近似和对齐要求不作为普通路径约定。

**批量操作**　同批挑选最强通道并计算幅度和方向表下标。

**相关计算**　[`people::HOG::grad1`](hog.md#peoplehoggrad1)。

**验收**　保留通道并列规则、零梯度和符号，SSE 倒数近似仅供参考。

## `people::HOG::gradHist`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L169) · 暂缓优化

相同桶的加法和空间插值会冲突。

可从[定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L169)中的 `x<w0`、`y < h0`、`inner_loop < bin_size`、`y<bin_size/2` 核对批量边界。

**批量操作**　把直方图更新按互不相交的单元分组。

**相关计算**　[`people::HOG::gradQuantize`](hog.md#peoplehoggradquantize)。

**复筛**　统计每组可分离的写地址，独立单元足够则试，热点桶占优则停。

## `people::HOG::normalization`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L331) · 推荐优化

按方向共享空间布局，可跨行加载相邻块。

源码中的主要遍历范围为 `o<n_orients`、`x<nb`、`x<wb-1`、`y<hb-1`、`x<wb`。

由 [HOG 计算](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372) 的一帧通道或描述子供批，图像索引按列连续，SSE2 快路的近似和对齐要求不作为普通路径约定。

**批量操作**　对方向箱累计能量并计算邻块归一与裁剪。

**验收**　保留四邻块的 epsilon、裁剪上限和边缘分支。

## `people::HOG::compute`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372) · 推荐优化

特征计算后内部网格位置固定，可按行批量重排到描述子。

源码中的主要遍历范围为 `l <(n_orients_ * 4)`、`j <(w_ / bin_size_ - 1)`、`i <(h_ / bin_size_ - 1)`。

**批量操作**　批量抽取内部单元并按描述子次序重排。

**相关计算**　[`people::HOG::gradMag`](hog.md#peoplehoggradmag)、[`people::HOG::gradQuantize`](hog.md#peoplehoggradquantize)、[`people::HOG::normalization`](hog.md#peoplehognormalization)。

**验收**　核对描述子长度、边框跳过以及方向和块排列。

## `people::HOG::grad1`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L407) · 推荐优化

相邻行连续，前后列指针与比例在内区固定。

源码中的主要遍历范围为 `y < h`、`y < y1`、`y+4 < h-1`、`y < h-1`、`y<y1`。

由 [HOG 计算](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372) 的一帧通道或描述子供批，图像索引按列连续，SSE2 快路的近似和对齐要求不作为普通路径约定。

**批量操作**　同步计算一列的水平与垂直差分。

**验收**　首尾单边差分和内部半比例分开处理。

## `people::HOG::gradQuantize`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L520) · 推荐优化

每个像素独立生成两个偏移和两个贡献。

源码中的主要遍历范围为 `i <= n-4`、`i < n`。

由 [HOG 计算](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372) 的一帧通道或描述子供批，图像索引按列连续，SSE2 快路的近似和对齐要求不作为普通路径约定。

**批量操作**　成批量化方向并分配相邻两箱权重。

**验收**　核对末箱回绕、截断和权重之和。

## 本页定义

`people/src/hog.cpp`

- [`void pcl::people::HOG::gradMag( float *I, int h, int w, int d, float *M, float *O ) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L69)，代表函数。
- [`void pcl::people::HOG::gradHist( float *M, float *O, int h, int w, int bin_size, int n_orients, bool soft_bin, float *H ) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L169)，代表函数。
- [`void pcl::people::HOG::normalization (float *H, int h, int w, int bin_size, int n_orients, float clip, float *G) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L331)，代表函数。
- [`void pcl::people::HOG::compute (float *I, int h, int w, int n_channels, int bin_size, int n_orients, bool soft_bin, float *descriptor)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L359)，参数适配或转发，共用同一结果。
- [`void pcl::people::HOG::compute (float *I, float *descriptor) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L372)，代表函数。
- [`void pcl::people::HOG::grad1 (float *I, float *Gx, float *Gy, int h, int w, int x) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L407)，代表函数。
- [`void pcl::people::HOG::gradQuantize (float *O, float *M, int *O0, int *O1, float *M0, float *M1, int n_orients, int nb, int n, float norm) const`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/src/hog.cpp#L520)，代表函数。
