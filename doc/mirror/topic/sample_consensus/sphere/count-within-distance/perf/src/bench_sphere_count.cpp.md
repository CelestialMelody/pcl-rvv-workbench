# 生成并测量索引球壳负载

`make_cloud` 用 8192 个相位循环生成 `PointXYZ`，`make_indices` 每四项交换前一对。计时中 `sphere_count_call` 调用给定模型的公开计数函数。

参考计数由双精度径向距离得到。预热和结果检查在计时区间之外，板卡记录含 `inliers`、`expected_inliers` 和整段 `total_ns`。

**显式点型与索引研究**

使用 `XYZ_SPHERE_POINT_TYPE`、`XYZ_SPHERE_POINT_BYTES` 和 `XYZ_SPHERE_INDEX_ORDER` 指定研究输入。额外字段沿用点字段夹具，XYZ 沿用本文件的球模型夹具。`--check-size` 核对指定规模的公开计数，`--indices` 导出该模型实际索引。研究样本追加点型和索引摘要。逐字段候选用隔离的 PCL 源码副本构建，`XYZ_SPHERE_FIELDS` 标明其方法名。

三程序重放单独定义 SPHERE_STUDY。带顺序参数的 Input 沿用同一坐标夹具，再用 setIndices 设置指定排列。[研究计时](../include/lmul.hpp.md)逐次核对返回值。常规双程序路径沿用原计时器和输出。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/src/bench_sphere_count.cpp) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
