# 单精度寄存器入口

[原文件](../../../../../../../../topic/common/rvv-math/exp/patch/v1/rvv_math.hpp.patch) · [验证步骤](../../../../../../../../topic/common/rvv-math/exp/patch/README.md)

`verify-patch` 编译此头。对 [−1, −104, NaN]，第二和第三项先临时置零，保留原始 x 供末尾逐项处理。常规路径通过融合约化、六次近似和整数次幂构造返回结果。

```diff
+  const auto valid = __riscv_vmfle(__riscv_vfabs(x, vl), 88.f, vl);
+  auto pending = __riscv_vmnot(valid, vl);
+  const auto bounded = __riscv_vfmerge(x, 0.f, pending, vl);
```
