# 逐文件覆盖

[模块总览](report.md)

各列与末列页数均按函数定义统计，含自有宏 26 个。

| 源码文件 | 函数定义数 | 推荐 | 暂缓 | 不做 | 依据或用途 |
| --- | --- | --- | --- | --- | --- |
| [`2d/include/pcl/2d/convolution.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/convolution.h) | 30 | 0 | 0 | 30 | [不做](not-planned.md#2dincludepcl2dconvolutionh) 30 |
| [`2d/include/pcl/2d/edge.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/edge.h) | 6 | 0 | 0 | 6 | [不做](not-planned.md#2dincludepcl2dedgeh) 6 |
| [`2d/include/pcl/2d/impl/convolution.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/convolution.hpp) | 1 | 1 | 0 | 0 | [图像卷积与核系数](analysis/stencil.md) 1 |
| [`2d/include/pcl/2d/impl/edge.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp) | 10 | 8 | 0 | 2 | [边缘响应与细化](analysis/edge.md) 8 · [不做](not-planned.md#2dincludepcl2dimpledgehpp) 2 |
| [`2d/include/pcl/2d/impl/kernel.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/kernel.hpp) | 18 | 2 | 0 | 16 | [图像卷积与核系数](analysis/stencil.md) 2 · [不做](not-planned.md#2dincludepcl2dimplkernelhpp) 16 |
| [`2d/include/pcl/2d/impl/keypoint.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/keypoint.hpp) | 4 | 0 | 4 | 0 | [旧版二维关键点](analysis/legacy.md) 4 |
| [`2d/include/pcl/2d/impl/morphology.hpp`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/morphology.hpp) | 14 | 8 | 0 | 6 | [形态学与二值运算](analysis/morphology.md) 8 · [不做](not-planned.md#2dincludepcl2dimplmorphologyhpp) 6 |
| [`2d/include/pcl/2d/kernel.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/kernel.h) | 1 | 0 | 0 | 1 | [不做](not-planned.md#2dincludepcl2dkernelh) 1 |
| [`2d/include/pcl/2d/keypoint.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/keypoint.h) | 1 | 0 | 0 | 1 | [不做](not-planned.md#2dincludepcl2dkeypointh) 1 |
| [`2d/include/pcl/2d/morphology.h`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/morphology.h) | 1 | 0 | 0 | 1 | [不做](not-planned.md#2dincludepcl2dmorphologyh) 1 |
| 合计 | 86 | 19 | 4 | 63 | 10 个文件 |
