# 2d 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 19 | 19 |
| [暂缓优化](deferred.md) | 4 | 4 |
| [不做优化](not-planned.md) | — | 63 |
| 合计 | 23 | 86 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/CMakeLists.txt)核对 PCL `24cd10c25` 的 10 个文件、86 个定义，目标为 RV64 Linux 单核 RVV 1.0。

头文件库。

保留源码树中的 keypoint.h 与 impl/keypoint.hpp 供可达性复查，二者未列入安装清单。

移除只含注释的 convolution_2d.cpp 和独立示例 examples.cpp。

## 适用条件

以图像卷积与核系数等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [边缘响应与细化](analysis/edge.md)
- [旧版二维关键点](analysis/legacy.md)
- [形态学与二值运算](analysis/morphology.md)
- [图像卷积与核系数](analysis/stencil.md)
