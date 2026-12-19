# geometry 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 3 | 3 |
| [暂缓优化](deferred.md) | 1 | 1 |
| [不做优化](not-planned.md) | — | 202 |
| 合计 | 4 | 206 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/geometry/CMakeLists.txt)核对 PCL `24cd10c25` 的 15 个文件、206 个定义，目标为 RV64 Linux 单核 RVV 1.0。

头文件库。

排除由 mesh_circulators.py 生成的 mesh_circulators.h，保留手写网格与索引实现。

## 适用条件

以多边形降维和简化等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [网格索引与拓扑](analysis/mesh.md)
- [多边形降维和简化](analysis/polygon.md)
