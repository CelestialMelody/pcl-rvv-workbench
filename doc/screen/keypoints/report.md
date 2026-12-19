# keypoints 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 12 | 12 |
| [暂缓优化](deferred.md) | 12 | 12 |
| [不做优化](not-planned.md) | — | 258 |
| 合计 | 24 | 282 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/keypoints/CMakeLists.txt)核对 PCL `24cd10c25` 的 29 个文件、282 个定义，目标为 RV64 Linux 单核 RVV 1.0。

含模板与独立检测器实现。

BRISK 的 SSSE3 特殊情况在分析中单列。

排除 7 个无实际实例化或实现的构建占位单元。

## 适用条件

以关键点图像准备与角点检测等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [二维角点窗口与响应](analysis/harris.md)
- [关键点图像准备与角点检测](analysis/image.md)
- [NARF 兴趣图与关键点](analysis/narf.md)
- [邻域响应与尺度空间](analysis/response.md)
