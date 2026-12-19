# common 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 113 | 219 |
| [暂缓优化](deferred.md) | 19 | 27 |
| [不做优化](not-planned.md) | — | 2281 |
| 合计 | 132 | 2527 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/common/CMakeLists.txt)核对 PCL `24cd10c25` 的 122 个文件、2527 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包括点类型、公共数学、消息转换、控制台与距离图。

排除 KISS FFT 五个文件及测试宏头 pcl_tests.h。

Eigen 的包内实现不计。

## 适用条件

以点云质心与协方差等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [共享三维夹角](analysis/angles.md)
- [注册点类型的数组运算](analysis/arrays.md)
- [几何范围与极值](analysis/bounds.md)
- [彩色点与深度转换](analysis/color.md)
- [高斯核构造与分离卷积](analysis/convolution.md)
- [坐标变换与主轴投影](analysis/coordinates.md)
- [平面距离图反投影](analysis/depth.md)
- [点云字段与消息布局](analysis/layout.md)
- [描述子距离与标量统计](analysis/norms.md)
- [中位数与顶点编号](analysis/order.md)
- [多项式拟合的法方程](analysis/polynomial.md)
- [距离图的像素统计与重采样](analysis/range.md)
- [逐点表示的维度运算](analysis/representation.md)
- [有组织点云的矩形索引](analysis/roi.md)
- [点云质心与协方差](analysis/statistics.md)
