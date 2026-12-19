# registration 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 34 | 57 |
| [暂缓优化](deferred.md) | 10 | 14 |
| [不做优化](not-planned.md) | — | 847 |
| 合计 | 44 | 918 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/registration/CMakeLists.txt)核对 PCL `24cd10c25` 的 126 个文件、918 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包括鲁棒、点面和对称估计及图配准源码头。

搜索和小矩阵求解按调用边界处理。

排除 24 个无实际实例化或实现的构建占位单元。

## 适用条件

以对应关系的统计和选择等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [对应关系的统计和选择](analysis/correspondence.md)
- [对应点的变换估计](analysis/estimation.md)
- [广义 ICP 的目标与导数](analysis/gicp.md)
- [迭代配准和变换估计](analysis/icp.md)
- [投影匹配与变换](analysis/matching.md)
- [正态分布变换的单元统计](analysis/ndt.md)
- [二维刚体配准](analysis/planar.md)
- [点集对齐的尺度估计](analysis/scale.md)
