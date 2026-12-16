# 短输入与回退测试

短输入用例取 0、1、15、16、17、33 点检查分流和末段。1 和 15 点的最后一个点预置第四分量为 −4，结束后应为 1。

非稠密用例在第 1 和第 33 号点放入 NaN 和负无穷，检查它们按复制标志来自源点或原输出。双精度用例在矩阵写入 `1 + 2⁻³⁰`，抵消 `2²⁴` 后仍应得到 `2⁻⁶`。布局用例用带标签的派生点，要求 17 点仍走普通路径并保留标签。

[原文件](../../../../../../../../../topic/common/transforms/transform-point-cloud/test/src/case/test_fallback.cpp) · [单项测试](../../../../../../../../../topic/common/transforms/transform-point-cloud/doc/test-command.md)
