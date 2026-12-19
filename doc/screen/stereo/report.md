# stereo 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 13 | 13 |
| [暂缓优化](deferred.md) | 1 | 1 |
| [不做优化](not-planned.md) | — | 71 |
| 合计 | 14 | 85 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/stereo/CMakeLists.txt)核对 PCL `24cd10c25` 的 11 个文件、85 个定义，目标为 RV64 Linux 单核 RVV 1.0。

含视差、匹配、地形图和深度转换，按单帧单线程处理。

## 适用条件

以立体匹配与代价聚合等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [视差图后处理与反投影](analysis/disparity.md)
- [立体匹配与代价聚合](analysis/matching.md)
