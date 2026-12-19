# features 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 59 | 64 |
| [暂缓优化](deferred.md) | 18 | 18 |
| [不做优化](not-planned.md) | — | 577 |
| 合计 | 77 | 659 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/features/CMakeLists.txt)核对 PCL `24cd10c25` 的 136 个文件、659 个定义，目标为 RV64 Linux 单核 RVV 1.0。

含普通与 OMP 特征实现。

排除只有注释的 src/brisk_2d.cpp，模板实现仍计入。

KISS FFT 的调用保留，库体不计。

排除 1 个无实际实例化或实现的构建占位单元。

## 适用条件

以点对几何与颜色特征等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [边界点的相邻角差](analysis/boundary.md)
- [BRISK 强度窗口和描述位](analysis/brisk.md)
- [ESF 体素与距离分箱](analysis/esf.md)
- [特征筛选与多尺度统计](analysis/feature-statistics.md)
- [局部直方图与描述子归一化](analysis/histogram.md)
- [按旋转轴融合投影与协方差](analysis/inertia-fusion.md)
- [邻域矩与主轴统计](analysis/moments.md)
- [RIFT 和 RSD 的邻域统计](analysis/neighborhood.md)
- [有组织点云的法向与边缘](analysis/organized.md)
- [点对几何与颜色特征](analysis/pairs.md)
- [投影分布矩阵](analysis/projection-bins.md)
- [区域点对统计](analysis/regional.md)
- [视点与方向直方图](analysis/viewpoint.md)
- [形状上下文的体积表](analysis/volume.md)
