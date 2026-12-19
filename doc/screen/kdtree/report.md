# kdtree 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 6 | 6 |
| [暂缓优化](deferred.md) | 2 | 2 |
| [不做优化](not-planned.md) | — | 36 |
| 合计 | 8 | 44 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/kdtree/CMakeLists.txt)核对 PCL `24cd10c25` 的 6 个文件、44 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包括可选 FLANN 适配和公共搜索接口。

默认有符号 32 位索引，非默认宽度需另核对转换分支。

## 适用条件

以建树输入与查询结果映射等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [建树输入与查询结果映射](analysis/index.md)
