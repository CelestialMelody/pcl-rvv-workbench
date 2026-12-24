# circle.cpp

[原文件](../../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/test/src/case/circle.cpp) · [运行入口](../../../../../../../../../topic/sample_consensus/circle2d/get-distances-to-model/doc/test-command.md)

`Circle.TranslatedCenter` 对 (2,−1) 为圆心的单位圆按 [1,2,0,1] 访问。位置 1 的 q 为 4，另三项命中两个等号。预期四项距离 [0.25,1,0.25,0.25]，按输入位置写回。`TEST_FILTER=Circle.TranslatedCenter` 每模式一例。另四例覆盖边界、别名、回退和零阈值。

默认各五例。`ZeroThresholdRounding` 也检查不能由正阈值推出数量相等的反例。
