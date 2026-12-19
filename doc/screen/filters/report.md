# filters 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 46 | 70 |
| [暂缓优化](deferred.md) | 18 | 18 |
| [不做优化](not-planned.md) | — | 520 |
| 合计 | 64 | 608 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/filters/CMakeLists.txt)核对 PCL `24cd10c25` 的 109 个文件、608 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包括结构点和 PCLPointCloud2 实现。

pyramid.cpp 引用的金字塔头与模板一并检查。

OMP 分支只看单线程内工作。

## 适用条件

以空间裁剪与字段筛选等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [体素网格的坐标边界](analysis/bounds.md)
- [空间裁剪与字段筛选](analysis/clip.md)
- [下标补集与消息提取](analysis/complement.md)
- [点云行列卷积](analysis/convolution.md)
- [有组织点云的深度滤波](analysis/image.md)
- [邻域结果与离群点](analysis/neighbors.md)
- [采样与网格编码](analysis/sampling.md)
