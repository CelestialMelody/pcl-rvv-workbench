# fixture.hpp

[原文件](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/test/include/fixture.hpp) · [运行入口](../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/test-command.md)

`check(67)` 用 `(i*11)%29` 生成乱序重复点号。`AliasXY` 的 dummy 注册为 x，gap 位于真实 x 与 y 之间。按每个索引检查距离，非有限值按 NaN 或无穷的实际语义处理。

`checkZeroThreshold` 独立核对两种坐标排列。单位圆、阈值 0 和 2⁻²⁸ 下，两端平方存为 float 均为 1。分别访问 (0.1056056f, 0.9944081f) 和交换坐标后的点。显式 RVV 的平方距离依次为 1 和 1−2⁻²⁴，残差为 0 和 2⁻²⁴，前者选中并计 1，后者排除并计 0。普通路径允许两种已观察到的收缩结果，显式实现必须与固定公式一致。
