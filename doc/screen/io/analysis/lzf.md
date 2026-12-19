# LZF 图像的解包与打包

[模块总览](../report.md) · [逐文件覆盖](../coverage.md)

编解码前后的原始平面可按行连续访问，压缩算法保留，OMP 入口限单线程。

逐像素核对字节序、颜色、深度缺测、点数与文件往返结果。

以同一输入和类型下的 RV64 普通路径为对照，检查短批、整批及尾段，完整计时包括准备、回退和写回。

## `io::LZFDepth16ImageReader::read`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L60) · 推荐优化

像素共享焦距与中心，坐标生成可合并有效性掩码。

源码中的主要遍历范围为 `v < cloud.height`、`u < cloud.width`。

**批量操作**　对解压后的深度值成批投影。

**验收**　按原深度比例检查零值、无效点和传感器姿态。

## `io::LZFDepth16ImageReader::readOMP`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L125) · 推荐优化

像素共享焦距与中心，坐标生成可合并有效性掩码。

源码中的遍历范围为 `i < static_cast< int>(cloud.size())`。

**批量操作**　对解压后的深度值成批投影。

**验收**　按原深度比例检查零值、无效点和传感器姿态。

## `io::LZFRGB24ImageReader::read`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L206) · 推荐优化

平面或去马赛克缓冲的通道位置固定，适合交错搬移。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　同步装入多点的三个颜色通道。

**验收**　保留 Bayer 插值调用与 RGB 次序，检查已有坐标不被覆盖。

## `io::LZFRGB24ImageReader::readOMP`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L255) · 推荐优化

平面或去马赛克缓冲的通道位置固定，适合交错搬移。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　同步装入多点的三个颜色通道。

**验收**　保留 Bayer 插值调用与 RGB 次序，检查已有坐标不被覆盖。

## `io::LZFYUV422ImageReader::read`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L311) · 推荐优化

每对像素共用 U 和 V 的整数乘积。

源码中的遍历范围为 `i < wh2`。

**批量操作**　一组色度配对两路亮度并行转 RGB。

**验收**　保留移位前偏置、符号扩展及裁剪，检查每对的第二个像素。

## `io::LZFYUV422ImageReader::readOMP`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L369) · 推荐优化

每对像素共用 U 和 V 的整数乘积。

源码中的遍历范围为 `i < wh2`。

**批量操作**　一组色度配对两路亮度并行转 RGB。

**验收**　保留移位前偏置、符号扩展及裁剪，检查每对的第二个像素。

## `io::LZFBayer8ImageReader::read`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L435) · 推荐优化

平面或去马赛克缓冲的通道位置固定，适合交错搬移。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　同步装入多点的三个颜色通道。

**验收**　保留 Bayer 插值调用与 RGB 次序，检查已有坐标不被覆盖。

## `io::LZFBayer8ImageReader::readOMP`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L485) · 推荐优化

平面或去马赛克缓冲的通道位置固定，适合交错搬移。

源码中的遍历范围为 `i < cloud.size()`。

**批量操作**　同步装入多点的三个颜色通道。

**验收**　保留 Bayer 插值调用与 RGB 次序，检查已有坐标不被覆盖。

## `io::LZFRGB24ImageWriter::write`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L224) · 推荐优化

压缩前每组数据走相同的固定偏移重排。

源码中的遍历范围为 `i < width * height`。

**批量操作**　按像素组拆分交错通道到压缩前平面。

**验收**　比较解压后的平面内容与文件尺寸。

## `io::LZFYUV422ImageWriter::write`

[函数定义](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L283) · 推荐优化

压缩前每组数据走相同的固定偏移重排。

源码中的遍历范围为 `i < wh2`。

**批量操作**　按像素组拆分交错通道到压缩前平面。

**验收**　比较解压后的平面内容与文件尺寸。

## 本页定义

`io/include/pcl/io/impl/lzf_image_io.hpp`

- [`template <typename PointT> bool pcl::io::LZFDepth16ImageReader::read ( const std::string &filename, pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L60)，代表函数。
- [`template <typename PointT> bool pcl::io::LZFDepth16ImageReader::readOMP (const std::string &filename, pcl::PointCloud<PointT> &cloud, unsigned int num_threads)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L125)，代表函数。
- [`template <typename PointT> bool pcl::io::LZFRGB24ImageReader::read ( const std::string &filename, pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L206)，代表函数。
- [`template <typename PointT> bool pcl::io::LZFRGB24ImageReader::readOMP ( const std::string &filename, pcl::PointCloud<PointT> &cloud, unsigned int num_threads)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L255)，代表函数。
- [`template <typename PointT> bool pcl::io::LZFYUV422ImageReader::read ( const std::string &filename, pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L311)，代表函数。
- [`template <typename PointT> bool pcl::io::LZFYUV422ImageReader::readOMP ( const std::string &filename, pcl::PointCloud<PointT> &cloud, unsigned int num_threads)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L369)，代表函数。
- [`template <typename PointT> bool pcl::io::LZFBayer8ImageReader::read ( const std::string &filename, pcl::PointCloud<PointT> &cloud)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L435)，代表函数。
- [`template <typename PointT> bool pcl::io::LZFBayer8ImageReader::readOMP ( const std::string &filename, pcl::PointCloud<PointT> &cloud, unsigned int num_threads)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/include/pcl/io/impl/lzf_image_io.hpp#L485)，代表函数。

`io/src/lzf_image_io.cpp`

- [`bool pcl::io::LZFRGB24ImageWriter::write (const char *data, std::uint32_t width, std::uint32_t height, const std::string &filename)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L224)，代表函数。
- [`bool pcl::io::LZFYUV422ImageWriter::write (const char *data, std::uint32_t width, std::uint32_t height, const std::string &filename)`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/src/lzf_image_io.cpp#L283)，代表函数。
