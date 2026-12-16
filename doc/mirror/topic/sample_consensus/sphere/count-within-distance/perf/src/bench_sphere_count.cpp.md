# 生成并测量索引球壳负载

`make_cloud` 用 8192 个相位循环生成 `PointXYZ`，`make_indices` 每四项交换前一对。计时中 `sphere_count_call` 调用给定模型的公开计数函数。

参考计数由双精度径向距离得到。预热和结果检查在计时区间之外，板卡记录含 `inliers`、`expected_inliers` 和整段 `total_ns`。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/perf/src/bench_sphere_count.cpp) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
