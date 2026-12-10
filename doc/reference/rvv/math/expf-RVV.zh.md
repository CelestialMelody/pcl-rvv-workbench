# expf 的 ln2 约化与重构

- 有限值输入先夹在 `[-88, 88]`，再拆成 `x = n * ln2 + r`。例如 `x ≈ ln2` 时，`n = 1`、`r ≈ 0`，小区间的 `exp(r)` 乘以构造出的 `2^n`，得到约 2。
- 七次多项式在约化区间以相对误差为目标。检查系数时，再对照完整 `float` 链路的舍入与指数构造[^coefficients]。
- 下文是历史实现的数学与测试设计参考。当前工作台的数学主题覆盖反余弦和三维锐角。[当前数学主题](README.zh.md#当前主题)

## 约化、实现与验证设计

### 1. 接口与语义

以下是历史 RVV 辅助函数签名。`vl` 由调用方通过 `vsetvl_e32m2` 设定，用于分块迭代和尾部处理。

```cpp
expf_RVV_f32m2(const vfloat32m2_t& x, const std::size_t vl);
```

### 2. 数学路径与实现映射（约化 → 多项式 → 重构）

指数函数在远离 0 的区域直接做多项式展开会出现明显的误差与数值问题。这里采用常见的三段式结构，把计算约化到小区间内完成，再恢复到原尺度：

\[
e^x = e^{n\ln 2 + r} = 2^n\cdot e^r
\]

#### 2.1 参数来源

- \(\ln 2\) 的高位取其 float32 值，低位取 \(\ln 2\) 与高位之差。用高精度运算得到拆分，再将低位量化为 float32。另计算 \(1/\ln 2\) 和重构用的 \(2^{-127}\)。
- 历史实现以 \([-\ln 2/2,\ln 2/2]\) 区间上的七次多项式近似 \(e^r\)，使用以相对误差为目标的 Remez 交换法。也可在同一网格上以相对误差目标对照 Powell 或线性规划[^coefficients]。

#### 2.2 范围约化

实现先将输入夹取到 \([-88,88]\)，再按以下步骤求余项。

- \(n \approx x/\ln 2\)（实现用 `kExpfLog2Inv = 1/ln2` 乘法得到 `flt_n`）
- 用 `vfcvt_x_f` 得到整数 `n`，再把 `n` 转回 `float` 供融合乘加（FMA）使用。所述约化区间依赖最近舍入，转换受浮点舍入模式影响。
- \(r = x - n\cdot \ln 2\)，其中 `ln2` 被拆成 `kExpfLog2Hi` 与 `kExpfLog2Lo` 两段，减少相减时的舍入损失

对应代码如下：

```cpp
  const float kExpfLog2Inv  = 1.4426950408889634f;     // 1 / ln(2)
  const float kExpfLog2Hi   = 0.6931471824645996f;     // ln(2) 高精度部分
  const float kExpfLog2Lo   = -1.904654290582768e-09f; // ln(2) 低精度部分（补偿）
  const float kExpfXMax     = 88.0f;
  const float kExpfXMin     = -88.0f;
  // ...
  vfloat32m2_t vx = __riscv_vfmin_vf_f32m2 (__riscv_vfmax_vf_f32m2 (x, kExpfXMin, vl), kExpfXMax, vl);
  vfloat32m2_t flt_n = __riscv_vfmul_vf_f32m2 (vx, kExpfLog2Inv, vl);
  vint32m2_t n = __riscv_vfcvt_x_f_v_i32m2 (flt_n, vl);
  flt_n = __riscv_vfcvt_f_x_v_f32m2 (n, vl);
  vfloat32m2_t r = __riscv_vfnmsub_vf_f32m2 (flt_n, kExpfLog2Hi, vx, vl);
  r = __riscv_vfnmsub_vf_f32m2 (flt_n, kExpfLog2Lo, r, vl);
```

#### 2.3 多项式逼近

在约化后的 \(r\) 上，使用 7 次 `remez1-rel` 多项式逼近 \(e^r\)。实现采用 Horner 形式，依次执行 `poly = c_k + r*poly`，最后得到 `exp_r = c0 + r*poly`。以下为历史实现的系数与求值摘录。

```cpp
  const float kExpfRemezC0  = 0.9999999999876557f;
  const float kExpfRemezC1  = 1.000000000027863f;
  const float kExpfRemezC2  = 0.5000000053614374f;
  const float kExpfRemezC3  = 0.16666666439294f;
  const float kExpfRemezC4  = 0.04166635362288752f;
  const float kExpfRemezC5  = 0.008333359419394903f;
  const float kExpfRemezC6  = 0.001394106053653905f;
  const float kExpfRemezC7  = 0.0001986611354469939f;
  // Horner
  vfloat32m2_t poly = __riscv_vfmv_v_f_f32m2 (kExpfRemezC7, vl);
  poly = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (kExpfRemezC6, vl), r, poly, vl);
  poly = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (kExpfRemezC5, vl), r, poly, vl);
  poly = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (kExpfRemezC4, vl), r, poly, vl);
  poly = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (kExpfRemezC3, vl), r, poly, vl);
  poly = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (kExpfRemezC2, vl), r, poly, vl);
  poly = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (kExpfRemezC1, vl), r, poly, vl);
  vfloat32m2_t exp_r = __riscv_vfmacc_vv_f32m2 (__riscv_vfmv_v_f_f32m2 (kExpfRemezC0, vl), r, poly, vl);
```

#### 2.4 重构：构造 \(2^n\) 并相乘

本实现按 IEEE754 `float` 的指数位构造 \(2^n\)：`exp_offset = n + 127`，夹取到 \([0,255]\)，再左移 23 位并 `vreinterpret` 为 `float`。对 `n == -127` 单独合并一个非规格化常量 `kExpfTwoToMinus127`，保持 `2^-127` 的数值形态。

最后返回 `exp_r * two_n`。

```cpp
  vint32m2_t exp_offset = __riscv_vadd_vx_i32m2 (n, 127, vl);
  exp_offset = __riscv_vmax_vx_i32m2 (exp_offset, 0, vl);
  exp_offset = __riscv_vmin_vx_i32m2 (exp_offset, 255, vl);
  vuint32m2_t res_bits =
      __riscv_vsll_vx_u32m2 (__riscv_vreinterpret_v_i32m2_u32m2 (exp_offset), 23, vl);
  vfloat32m2_t two_n_normal = __riscv_vreinterpret_v_u32m2_f32m2 (res_bits);
  const vbool16_t is_n_neg127 = __riscv_vmseq_vx_i32m2_b16 (n, -127, vl);
  vfloat32m2_t two_n_sub = __riscv_vfmv_v_f_f32m2 (kExpfTwoToMinus127, vl);
  vfloat32m2_t two_n = __riscv_vmerge_vvm_f32m2 (two_n_normal, two_n_sub, is_n_neg127, vl);
  return __riscv_vfmul_vv_f32m2 (exp_r, two_n, vl);
```

### 3. 测试设计

#### 3.1 与标准数学库对比

- 在 \([-88,88]\) 上取密集网格，对照 `std::exp(x)` 的单精度重载。另取 \((n+\tfrac12)\ln 2\) 两侧、输入夹取边界及 \(n=-127\) 的重构输入。
- 分别报告约化核误差、完整链路相对误差，以及相同系数和操作顺序下的标量/RVV 差异。将需要保留的 NaN、无穷与域外行为列成单独用例。

#### 3.2 多项式和重构方式对照

- 比较七次 Taylor 与 Remez 候选时，固定约化区间、求值顺序和指数重构。检查拟合误差是否在 \(2^n\) 重构后仍有改善。
- 比较 \(2^n\) 查表与位构造时，固定多项式系数与输入。将点集、比较基线和计时边界随目标硬件记录。

### 4. 适用范围与限制

这个近似将输入夹到 \([-88,88]\)。调用方需要标准数学库对域外值、NaN 或无穷的行为时，使用对应的标准库入口或在调用前单独分派。

## 参考资料

[^coefficients]: [exp 系数拟合的相对误差目标](remez-coeffs.zh.md#2-为何-exp-的系数优化目标要看-relative)
