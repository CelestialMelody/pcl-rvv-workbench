# RVV 单精度向量类型选型

- 早期 PCL 数学核、距离计算和模型拟合研究以 `vfloat32m2_t` 为主。选择类型时，先核对同一时刻的活动向量数、计算精度和输出类型，再查目标构建的反汇编及实板数据。
- AVX 的 `__m256` 固定装入 8 个单精度数。RVV 的寄存器位宽（VLEN）由实现确定，向量寄存器组倍率（LMUL）与元素位宽（SEW）共同决定同一指令可处理的元素数。分块推进方式见[向量长度无关循环](RVV%20VLA.zh.md)。

## 吞吐与寄存器压力

- RVV 有 32 个向量寄存器。`m8` 在不考虑掩码等约束时最多放 4 组活动向量，`m2` 最多 16 组，`m1` 最多 32 组。真正能分配的组数还受掩码、对齐、存活区间和寄存器分配影响[^vector-registers]。
- 早期 `acos` 案例需要共存输入 `x`、中间值 `mul_term` 及约 8 个系数（如 `a0` 到 `a2`、`b0`）。研究记录中的 `m8` 方案出现寄存器溢出（临时值换入换出栈），`m1` 的每指令处理量偏低，`m2` 在该构建中提高了每指令处理量，研究记录没有观察到栈上的寄存器换入换出。更换算法、编译器或硬件后，用反汇编确认是否出现栈读写，再由板卡复测。

## float 计算与 double 写回

- `PointXYZ` 的坐标是 `float`。若标量语义要求全程双精度，需在加载后使用 `vfloat64m2_t` 等双精度类型完成算术。若调用约定允许单精度算术、只要求向 `std::vector<double>` 等容器输出双精度值，可先用 `vfloat32m2_t` 计算，在写回时宽化。
- 早期 RANSAC（随机采样一致估计）的 `selectWithinDistance` 和 `getDistancesToModel` 案例采用后一种路径。记录中的 SSE/AVX 对照误差约为 $10^{-3}$ 至 $10^{-2}$，主要来自 `acos` 近似和单精度截断。这组数据按原调用边界解读。相同 LMUL 下，32 位元素数是 64 位的两倍。

## 宽化后立即存储

- 从 `vfloat32m2_t` 宽化成 64 位浮点时，目的操作数的有效寄存器组倍率（EMUL）随位宽翻倍，结果类型是 `vfloat64m4_t`。早期实现用 `vfwcvt` 转换后立即 `vse64`，将 `m4` 结果的存活区间限于循环末尾[^widening]。
- 原来的暂存方案把 `float` 向量写到栈数组，再逐元素做 `static_cast<double>` 并写回。往返临时数组引入额外访存，不同宽度的读写也可能影响存储到加载转发（SLF）。寄存器内宽化将这些开销从路径中移除。

## 选择掩码类型

- 内建函数的掩码类型由 `SEW / LMUL` 决定。对 `f32m2`，比值是 `32 / 2 = 16`，所以比较内建函数采用 `b16` 后缀（如 `vmflt_vf_f32m2_b16`），返回 `vbool16_t`。掩码中每个通道由一位表示[^intrinsic-types]。

## 参考资料

[^vector-registers]: [RVV 1.0 的向量寄存器组](https://github.com/riscvarchive/riscv-v-spec/blob/v1.0/v-spec.adoc#342-vector-register-grouping-vlmul20)
[^widening]: [RVV 1.0 的宽化向量指令](https://github.com/riscvarchive/riscv-v-spec/blob/v1.0/v-spec.adoc#102-widening-vector-arithmetic-instructions)
[^intrinsic-types]: [RVV 内建函数 1.0 规范](https://github.com/riscv-non-isa/riscv-rvv-intrinsic-doc/blob/v1.0-ratified/doc/rvv-intrinsic-spec.adoc)
