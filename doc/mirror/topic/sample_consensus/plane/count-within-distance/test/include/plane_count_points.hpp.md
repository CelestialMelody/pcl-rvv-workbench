# 点类型与测试布局

`PlanePointWithPrefix` 具有非零 x 字节偏移，`PlanePointWithGaps` 在坐标之间放 100。未注册与紧凑记录用于验证回退。`PlaneWidePoint` 为一 MiB，构造函数只初始化坐标，偏移回退用例可以在不触及填充区的情况下构造逻辑大云。

[源文件](../../../../../../../../topic/sample_consensus/plane/count-within-distance/test/include/plane_count_points.hpp) · [单项测试](../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/test-command.md) · [实现教程](../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
