# ml 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 18 | 18 |
| [暂缓优化](deferred.md) | 4 | 4 |
| [不做优化](not-planned.md) | — | 223 |
| 合计 | 22 | 245 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/ml/CMakeLists.txt)核对 PCL `24cd10c25` 的 40 个文件、245 个定义，目标为 RV64 Linux 单核 RVV 1.0。

排除 LIBSVM 3.11 的 svm.h 和 svm.cpp，保留 PCL 包装、树模型、聚类与稠密条件随机场。

## 适用条件

以决策模型与聚类统计等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [聚类与特征距离](analysis/cluster.md)
- [稠密条件随机场](analysis/crf.md)
- [决策模型与聚类统计](analysis/learning.md)
- [交叉验证的结果统计](analysis/validation.md)
