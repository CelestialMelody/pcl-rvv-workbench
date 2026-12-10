# atan2 比值约化与象限重构

- 对批量 `(y, x)` 计算弧度角时，先比较两坐标的绝对值，再把比值约化到 `[-1, 1]`。例如 `(y=2, x=1)` 会交换分子与分母，以 `0.5` 求近似，再用 `π/2 - atan(0.5)` 还原角度。
- 核对[多项式](#22-多项式逼近)时，区分奇次 Hastings 核、同系数标量和完整 `atan2`。系数参考 Mazzo 的方法，Remez、线性规划与 Sollya 的对照见参数记录[^mazzo]<sup>,</sup>[^coefficients]。
- 下文是历史实现的数学与用例参考。当前工作台的数学主题覆盖反余弦和三维锐角。[当前数学主题](README.zh.md#当前主题)

## 约化、实现与验证设计

### 1. 接口与语义

以下是历史 RVV 辅助函数签名。`vl` 由调用方通过 `vsetvl_e32m2` 设定，用于分块迭代和尾部处理。

```cpp
  inline vfloat32m2_t
  atan2_RVV_f32m2(const vfloat32m2_t& y, const vfloat32m2_t& x, const std::size_t vl);
```

### 2. 数学原理与实现

#### 2.1 范围约化

目标是把 \(\arctan\) 的输入限制到 \([-1,1]\)，这样多项式逼近的误差更可控。实现里先计算 `abs_x/abs_y`，再生成 `swap_mask = (|x| < |y|)`，并用 `vmerge` 选择分子分母：

- 未交换：`num = y`、`den = x`，得到 \(t = y/x\)
- 交换：`num = x`、`den = y`，得到 \(t = x/y\)

选取绝对值较大的非零坐标作分母时，\(|t|\le 1\)。约化后的角度再按轴与象限还原。

实现用 `tiny=1e-20f` 给 `|den|` 设置下限，并用 `vfsgnj` 恢复符号。再将 `num / den_safe` 夹到 \([-1,1]\) 内，限定多项式的输入。分母小于该下限时，实际求值使用经过修改的比值。此时需单独验证近原点的误差。

对应实现片段如下：

```cpp
  const vfloat32m2_t abs_x = __riscv_vfsgnjx_vv_f32m2 (x, x, vl);
  const vfloat32m2_t abs_y = __riscv_vfsgnjx_vv_f32m2 (y, y, vl);
  // swap when |y| > |x|; vmerge(op1, op2, mask) => mask ? op2 : op1 (match atan2.cpp)
  const vbool16_t swap_mask = __riscv_vmflt_vv_f32m2_b16 (abs_x, abs_y, vl);
  const vfloat32m2_t num = __riscv_vmerge_vvm_f32m2 (y, x, swap_mask, vl);
  const vfloat32m2_t den = __riscv_vmerge_vvm_f32m2 (x, y, swap_mask, vl);
  // Preserve sign of den when clamping (scalar: den = (den>=0)? tiny : -tiny)
  const vfloat32m2_t abs_den = __riscv_vfsgnjx_vv_f32m2 (den, den, vl);
  const vfloat32m2_t den_safe = __riscv_vfsgnj_vv_f32m2 (
      __riscv_vfmax_vf_f32m2 (abs_den, tiny, vl), den, vl);
  vfloat32m2_t atan_input = __riscv_vfdiv_vv_f32m2 (num, den_safe, vl);
  // Clamp to [-1,1] so polynomial stays valid (avoids overflow from float noise)
  atan_input = __riscv_vfmin_vf_f32m2 (__riscv_vfmax_vf_f32m2 (atan_input, -1.0f, vl), 1.0f, vl);
```

#### 2.2 多项式逼近

在 \(t\in[-1,1]\) 上，用 Hastings 风格的 11 次奇次多项式近似 \(\arctan(t)\)。历史算例采用下列六个系数[^mazzo]。

- \(a_1=0.99997726\), \(a_3=-0.33262347\), \(a_5=0.19354346\)
- \(a_7=-0.11643287\), \(a_9=0.05265332\), \(a_{11}=-0.01172120\)

实现采用 Horner 形式减少乘法次数。令 \(x2=t^2\)，则：

\[
p = a_1 + x2\cdot(a_3 + x2\cdot(a_5 + x2\cdot(a_7 + x2\cdot(a_9 + x2\cdot a_{11}))))\\
\arctan(t) \approx t\cdot p
\]

对应到代码就是：`x2 = atan_input * atan_input`，`p` 从 `a11` 起按 `vfmacc` 逐级叠加，最后 `result = atan_input * p`。

对应实现片段如下：

```cpp
  const vfloat32m2_t x2 = __riscv_vfmul_vv_f32m2 (atan_input, atan_input, vl);
  vfloat32m2_t p = __riscv_vfmv_v_f_f32m2 (a11, vl);
  p = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (a9, vl), x2, p, vl);
  p = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (a7, vl), x2, p, vl);
  p = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (a5, vl), x2, p, vl);
  p = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (a3, vl), x2, p, vl);
  p = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (a1, vl), x2, p, vl);
  vfloat32m2_t result = __riscv_vfmul_vv_f32m2 (atan_input, p, vl);
```

#### 2.3 重构：交换补偿与象限补偿

约化阶段可能发生交换，因此需要把 “计算的是 \(x/y\) 还是 \(y/x\)” 补回来。

恒等式为：若 \(|y|>|x|\)，则 \(\arctan(y/x)=\mathrm{sgn}(t)\cdot\frac{\pi}{2}-\arctan(t)\)，其中 \(t=x/y\) 。

实现里用 `atan_input>=0` 选择 `adj=+pi/2` 或 `-pi/2`，计算 `adj - result`，再通过 `swap_mask` 合并到最终 `result`。

最后一步恢复象限：当 `x<0` 时，结果位于第二或第三象限，需要在当前结果上加 \(+\pi\)（`y>=0`）或 \(-\pi\)（`y<0`）。实现里通过 `x_lt_zero` 与 `y_ge_zero` 生成 `add_val`，并用 `vmerge` 有条件地执行 `result + add_val`。

对应实现片段如下：

```cpp
  // When swapped: adj = +pi/2 when atan_input>=0 (same sign x,y), else -pi/2
  const vbool16_t atan_ge_zero = __riscv_vmfge_vf_f32m2_b16 (atan_input, 0.0f, vl);
  const vfloat32m2_t pi_2_vec = __riscv_vfmv_v_f_f32m2 (pi_2, vl);
  const vfloat32m2_t neg_pi_2 = __riscv_vfmv_v_f_f32m2 (-pi_2, vl);
  const vfloat32m2_t adj = __riscv_vmerge_vvm_f32m2 (neg_pi_2, pi_2_vec, atan_ge_zero, vl);
  result = __riscv_vmerge_vvm_f32m2 (result, __riscv_vfsub_vv_f32m2 (adj, result, vl), swap_mask, vl);

  const vbool16_t x_lt_zero = __riscv_vmflt_vf_f32m2_b16 (x, 0.0f, vl);
  const vbool16_t y_ge_zero = __riscv_vmfge_vf_f32m2_b16 (y, 0.0f, vl);
  const vfloat32m2_t pi_vec = __riscv_vfmv_v_f_f32m2 (pi, vl);
  const vfloat32m2_t neg_pi = __riscv_vfmv_v_f_f32m2 (-pi, vl);
  const vfloat32m2_t add_val = __riscv_vmerge_vvm_f32m2 (neg_pi, pi_vec, y_ge_zero, vl);
  result = __riscv_vmerge_vvm_f32m2 (result, __riscv_vfadd_vv_f32m2 (result, add_val, vl), x_lt_zero, vl);
```

### 3. 测试设计

- 在 `[-1,1] × [-1,1]` 上取 `256 × 256` 网格。以 `std::atan2(y,x)` 为参考，分别记录标量近似与 RVV 的弧度绝对误差。另用相同系数和求值顺序的标量链路对照 RVV 结果。
- 单独取 `|x|=|y|`、坐标轴两侧、`|den|` 接近 `tiny`、带符号零及 `(0,0)` 的输入。若调用方可能遇到次正规数、无穷或 NaN，按其语义约定另测。
- 计时包括范围约化、求值和象限重构时，标准库与同系数标量可分别作为基线。[数学函数证据矩阵](std-math-vectorization.zh.md#5-测试与证据矩阵)

### 4. 适用范围与限制

该实现以单精度为目标，偏向“吞吐优先”的场景：例如梯度方向、法线夹角、方向量化等后续只需要中等精度的几何计算。它不等价于 `libm` 的全规格 `atan2`：没有覆盖 NaN/Inf 等所有边界输入的逐项语义，也不以最后若干 ulp 的误差为目标。若调用方需要严格遵循标准库的特殊值传播规则，应继续使用 `std::atan2` 或 `atan2f`。


## 参考资料

[^mazzo]: [Mazzo，Speeding up atan2f by 50x](https://mazzo.li/posts/vectorized-atan2.html)
[^coefficients]: [atan2 的 Remez、LP 与 Sollya 选择](remez-coeffs.zh.md)
