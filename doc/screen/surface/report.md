# surface 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 19 | 20 |
| [暂缓优化](deferred.md) | 12 | 12 |
| [不做优化](not-planned.md) | — | 759 |
| 合计 | 31 | 791 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/surface/CMakeLists.txt)核对 PCL `24cd10c25` 的 105 个文件、791 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包括可选 Qhull、VTK 包装和 on_nurbs 手写代码。

Eigen 稠密、稀疏与 UMFPACK 互斥实现合并统计，排除 3rdparty 下的 Poisson 与 OpenNURBS。

## 适用条件

以曲面采样与局部拟合等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [等值面活动单元](analysis/active-cells.md)
- [耳切多边形判定](analysis/ears.md)
- [NURBS 拟合的样本统计](analysis/nurbs.md)
- [曲面采样与局部拟合](analysis/surface.md)
