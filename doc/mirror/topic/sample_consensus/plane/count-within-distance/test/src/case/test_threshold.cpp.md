# 阈值精度测试

`DoubleThreshold` 的末点 z 为 0.125，平面 `(0,0,1,0)`。`nextafter(0.125,1.0)` 应计 1，恰好相等应计 0。`SpecialThresholds` 用 ±0、次正规数、有限最大 float、NaN 和无穷测试 double 的严格比较。

[源文件](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/test/src/case/test_threshold.cpp) · [单项测试](../../../../../../../../../topic/sample_consensus/plane/count-within-distance/doc/test-command.md) · [实现教程](../../../../../../../../topic/sample_consensus/plane/count-within-distance/tutorial.md)
