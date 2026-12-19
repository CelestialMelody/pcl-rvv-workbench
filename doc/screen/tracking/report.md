# tracking 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 16 | 16 |
| 暂缓优化 | 0 | 0 |
| [不做优化](not-planned.md) | — | 346 |
| 合计 | 16 | 362 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/tracking/CMakeLists.txt)核对 PCL `24cd10c25` 的 30 个文件、362 个定义，目标为 RV64 Linux 单核 RVV 1.0。

含普通和 OMP 粒子跟踪、相干性评价和金字塔光流。

粒子类型宏按调用位置计数。

## 适用条件

以粒子权重与可见性等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [重采样的别名表](analysis/alias.md)
- [金字塔光流的窗口计算](analysis/klt.md)
- [粒子权重与可见性](analysis/particles.md)
