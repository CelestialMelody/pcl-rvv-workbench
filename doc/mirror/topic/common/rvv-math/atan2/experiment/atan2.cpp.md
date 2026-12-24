# 二维方向批处理

[原文件](../../../../../../../topic/common/rvv-math/atan2/experiment/atan2.cpp) · [运行入口](../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

verify 与 perf-build 直接编译。把 x 解释为有符号整数后，−0 的符号位也会触发 π 减角。最后从 y 复制符号。

```text
      auto neg = __riscv_vmslt(__riscv_vreinterpret_v_f32m2_i32m2(x), 0, l);
```
