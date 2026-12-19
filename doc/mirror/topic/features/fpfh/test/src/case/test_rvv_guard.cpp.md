# 专用 RVV 助手拒绝输入

该用例调用 `weightFPFHSignature33RVV()`，在输出设为 `[-7,-7]` 后分别送入长度、箱数、行数不合要求及越界行号。其中 `{0,3}` 检查有效项之后的越界是否会导致部分写入。各次返回应为 `false`，且向量尺寸与值均保持原状。

[源码](../../../../../../../../topic/features/fpfh/test/src/case/test_rvv_guard.cpp) · [运行与检查](../../../../../../../../topic/features/fpfh/doc/test-command.md)
