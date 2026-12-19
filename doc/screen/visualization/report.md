# visualization 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 24 | 24 |
| [暂缓优化](deferred.md) | 9 | 9 |
| [不做优化](not-planned.md) | — | 751 |
| 合计 | 33 | 784 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/visualization/CMakeLists.txt)核对 PCL `24cd10c25` 的 58 个文件、784 个定义，目标为 RV64 Linux 单核 RVV 1.0。

只考虑主机端数据与对象接口。

排除 VTK 派生副本 vtkFixedXRenderWindowInteractor 的头和源，以及 Apple 专用的 Objective-C++ 文件。

依赖 VTK 的分支按版本分别保留。

## 适用条件

以图像显示的颜色缓冲等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [图像显示的颜色缓冲](analysis/image.md)
- [绘图的直方图统计](analysis/plot.md)
- [点云渲染的属性构造](analysis/points.md)
- [VTK 点和颜色数组](analysis/vtk.md)
