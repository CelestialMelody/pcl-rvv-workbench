# circle.cpp

[原文件](../../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/test/src/case/circle.cpp) · [运行入口](../../../../../../../../../topic/sample_consensus/circle2d/select-within-distance/doc/test-command.md)

`Circle.TranslatedCenter` 对 (2,−1) 为圆心的单位圆按 [1,2,0,1] 访问。位置 1 的 q 为 4，另三项命中两个等号。预期点号 [1,0,1] 和三项绝对误差 0.25。`TEST_FILTER=Circle.TranslatedCenter` 每模式一例。另四例覆盖边界、别名、回退和零阈值。

`SelectionState` 预置三个点，索引 [1,0] 对应 [0.25,0]。先禁用模型再恢复，最后只给外点。提前返回需保留旧误差，合法零命中需清空。默认各六例。`ZeroThresholdRounding` 也检查不能由正阈值推出数量相等的反例。
