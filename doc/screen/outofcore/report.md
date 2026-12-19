# outofcore 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 7 | 7 |
| [暂缓优化](deferred.md) | 1 | 1 |
| [不做优化](not-planned.md) | — | 280 |
| 合计 | 8 | 288 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/outofcore/CMakeLists.txt)核对 PCL `24cd10c25` 的 32 个文件、288 个定义，目标为 RV64 Linux 单核 RVV 1.0。

含库安装的 visualization 头，排除 tools 单独链接的七个 src/visualization 源文件及内置 cJSON 两个文件。

octree_base_node.hpp 里 #if 0 的三个独立定义按文本计入不做，运行路径不可达。

排除 octree_base_node.hpp 中 #if 0 固定停用的三个旧定义。

## 适用条件

以外存树的分区和范围查询等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [八叉树分区与查询](analysis/partition.md)
