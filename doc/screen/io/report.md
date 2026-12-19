# io 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 65 | 65 |
| [暂缓优化](deferred.md) | 18 | 18 |
| [不做优化](not-planned.md) | — | 1266 |
| 合计 | 83 | 1349 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/io/CMakeLists.txt)核对 PCL `24cd10c25` 的 151 个文件、1349 个定义，目标为 RV64 Linux 单核 RVV 1.0。

合并 pcl_io 与 pcl_io_ply。

OpenNI、OpenNI2、RealSense、Ensenso 和其他驱动按有对应 SDK 时评估。

保留带 PCL 接口和错误处理的 lzf.h 与 lzf.cpp，两项编解码定义均不做。

## 适用条件

以八叉树点与颜色编码等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [Bayer 插值和采样](analysis/bayer.md)
- [帧缓冲的时间统计](analysis/buffers.md)
- [八叉树点与颜色编码](analysis/coding.md)
- [传感器帧与坐标生成](analysis/devices.md)
- [点云字段提取为图像](analysis/extract.md)
- [LZF 图像的解包与打包](analysis/lzf.md)
- [有组织云与视差转换](analysis/organized.md)
- [PCD 二进制记录](analysis/pcd.md)
- [深度和颜色缓冲转换](analysis/pixels.md)
- [VTK 与点云互转](analysis/vtk.md)
