# segmentation 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 20 | 20 |
| [暂缓优化](deferred.md) | 6 | 6 |
| [不做优化](not-planned.md) | — | 565 |
| 合计 | 26 | 591 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/segmentation/CMakeLists.txt)核对 PCL `24cd10c25` 的 75 个文件、591 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包括区域扩张、图、平面及分类器，GPU 分割依赖设备树，另行排除。

排除 1 个无实际实例化或实现的构建占位单元。

## 适用条件

以体素特征与类别回填等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [图分割的边权和标签](analysis/graph.md)
- [体素特征与类别回填](analysis/label.md)
- [颜色代价与标签生成](analysis/labels.md)
- [平面分割与轮廓投影](analysis/planes.md)
- [图割端点权重与分量选择](analysis/terminals.md)
