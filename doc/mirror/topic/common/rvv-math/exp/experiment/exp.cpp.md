# 批量约化与极小值重构

[原文件](../../../../../../../topic/common/rvv-math/exp/experiment/exp.cpp) · [运行步骤](../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

verify 与 perf-build 编译同一实现。−88 约化为 −127，偏置指数为零，直接移位会清零。掩码补入 2⁻¹²⁷ 后再乘多项式。保护版本先用零替换非法通道，写回后逐项调用标准库。

```cpp
    auto scale =
        __riscv_vreinterpret_v_i32m2_f32m2(__riscv_vsll(biased, 23, vl));
    scale = __riscv_vfmerge(scale, 0x1p-127f, __riscv_vmseq(n, -127, vl), vl);
    __riscv_vse32(out + i, __riscv_vfmul(p, scale, vl), vl);
    if (exceptional)
      repair(in + i, out + i, vl);
```
