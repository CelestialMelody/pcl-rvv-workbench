# 有限球壳与非有限点

`NonFinitePoints` 将有限内点、一个 y 为 NaN 的点及一个 z 为无穷的点加入非稠密点云。

半径 1、阈值 0.25 的公开计数返回 1，核对两次比较和掩码求交能排除这些坐标。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/test/src/case/test_nonfinite_points.cpp) · [复跑命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md) · [源码教程](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
