# sample_consensus 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 67 | 94 |
| [暂缓优化](deferred.md) | 5 | 5 |
| [不做优化](not-planned.md) | — | 288 |
| 合计 | 72 | 387 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/sample_consensus/CMakeLists.txt)核对 PCL `24cd10c25` 的 70 个文件、387 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包括模型、估计器和优化器中的局部类。

x86 的 Standard、SSE 和 AVX 计数分支按共同入口归并。

## 适用条件

以一致性估计的距离评分等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [一致性估计的距离评分](analysis/consensus.md)
- [曲面最近点与残差](analysis/curved.md)
- [非线性模型精化](analysis/fitting.md)
- [法向加权残差](analysis/normal.md)
- [平面与直线残差](analysis/plane.md)
- [内点投影回写](analysis/projection.md)
- [圆与球的径向残差](analysis/radial.md)
- [配准模型的一致性检验](analysis/registration.md)
