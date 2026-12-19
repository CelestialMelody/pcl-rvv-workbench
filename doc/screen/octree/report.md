# octree 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| 推荐优化 | 0 | 0 |
| [暂缓优化](deferred.md) | 4 | 4 |
| [不做优化](not-planned.md) | — | 429 |
| 合计 | 4 | 433 |

[逐文件覆盖](coverage.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/octree/CMakeLists.txt)核对 PCL `24cd10c25` 的 27 个文件、433 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包括普通树、双缓冲树、叶容器与查询。

保留源码树内的 octree_node_pool.h，未把 GPU 八叉树计入。

## 适用条件

以八叉树叶内查询等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [八叉树叶内查询](analysis/leaf.md)
