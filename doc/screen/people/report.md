# people 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 10 | 11 |
| [暂缓优化](deferred.md) | 1 | 1 |
| [不做优化](not-planned.md) | — | 92 |
| 合计 | 11 | 104 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/people/CMakeLists.txt)核对 PCL `24cd10c25` 的 12 个文件、104 个定义，目标为 RV64 Linux 单核 RVV 1.0。

含人体窗口、分类器及 HOG。

按非 SSE2 分支核对，显示或采集后端不计入算术。

## 适用条件

以人体梯度直方图等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [人体候选区域与分类](analysis/classifier.md)
- [人体梯度直方图](analysis/hog.md)
