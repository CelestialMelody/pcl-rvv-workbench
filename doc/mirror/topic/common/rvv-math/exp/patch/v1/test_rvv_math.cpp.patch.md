# 原生指数回归

[原文件](../../../../../../../../topic/common/rvv-math/exp/patch/v1/test_rvv_math.cpp.patch) · [验证步骤](../../../../../../../../topic/common/rvv-math/exp/doc/test-command.md)

`verify-pcl` 默认运行三个 RVVMath.Exp 用例。此处在相邻三点检查次序。其余两项检查换段与 −127 重构，以及混合特殊值和不满一批的写回。普通 CMake 构建复用 test_common 的现有登记。

```diff
+  const float x = -0x1.ffff74p-3f;
+  const auto output = computeExp({std::nextafter(x, -1.f), x, std::nextafter(x, 0.f)});
+  EXPECT_LE(output[0], output[1]);
+  EXPECT_LE(output[1], output[2]);
```
