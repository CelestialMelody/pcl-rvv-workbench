# RVV 条件判断与掩码

- 先用比较指令为每个向量通道生成一位掩码。按标量语义用 `vmand`、`vmor` 合并条件，再按输出选择合并、压缩或带掩码的算术。盒裁剪的非数与区间边界见[多谓词合并](RVV%20Mask%20Predicate%20Convergence.zh.md)。

| 目的 | 操作 | 示例 |
| --- | --- | --- |
| 在已求出的数值中选择 | 比较后用 `vmerge` | `atan2_RVV_f32m2`、`discretizeAnglesRVV` |
| 将命中项按顺序写出 | `vcompress` 加 `vcpop` | `getPointsInBoxRVV` 的索引 |
| 让无效通道跳过算术 | 带掩码的除法，按需保留未选值 | `x > 0` 时计算 `1 / x` |
| 跳过整块无命中输入 | `vcpop == 0` 后处理下一块 | 跳过后续访存或算术 |

- 前四个函数案例来自研究期 PCL 的 `common.hpp`、`edge.hpp` 等实现。当前工作台可[运行带掩码写回用例](../../../topic/common/rvv-point-kernel/doc/test-command.md#四字段连续和掩码存储)，观察未选通道的内存值如何保留。

## 掩码操作

### 比较

浮点可用 `vmflt`、`vmfle`、`vmfgt`、`vmfge`、`vmfeq` 等；整数可用 `vmseq`、`vmsne`、`vmslt` 等。结果写入掩码类型（如 `vbool16_t`，与 LMUL/SEW 组合相关），表示每个 lane 条件是否成立。

### 掩码逻辑

例如闭区间 A \le x \le B：分别生成 `x >= A` 与 `x <= B` 的掩码，再 `vmand_mm` 按位与。标量式的“先判断外再判断内”在向量里应展开为并行比较 + 掩码与/或。

### 数据选择

`vmerge` 在寄存器级按掩码从两路源中拼出结果。（书写时务必对照 intrinsic 参数顺序）

### 连续写出命中的元素

- `vcompress`：按掩码把“为真”的 lane 紧挨排到向量低位，便于连续写回内存（如索引列表）。
- `vcpop_m`：统计掩码在 `vl` 范围内为 1 的个数；可用于仅在有个数大于 0 时才存储，避免无意义的访存。

### 限制参与运算的通道

- 除法等指令需要跳过无效通道时，用带掩码的内建函数限制其执行。先无条件计算再用 `vmerge` 选结果，仍可能因无效通道置位浮点异常标志。未选通道的结果由尾部与掩码策略决定[^masking]<sup>,</sup>[^policies]。

### 跳过空分块

若整段 `vl` 内没有任何 lane 满足条件，后续重计算或存储可跳过。比如：

```cpp
if (__riscv_vcpop_m_b16(valid_mask, vl) == 0)
  continue;
```

- `continue` 跳过整个分块。若循环在分块末尾才更新输入位置，跳过前先推进实际长度 `vl`。

## 研究期案例与算式

### atan2 象限

`pcl::atan2_RVV_f32m2` 用 `|y| > |x|` 的掩码交换分子分母，再对交换后的结果做象限修正；全程用比较生成掩码，用 `vmerge` 选择不同分支对应的数值，避免按 lane 分支。

```cpp
  // swap when |y| > |x|; vmerge(op1, op2, mask) => mask ? op2 : op1 (match atan2.cpp)
  const vbool16_t swap_mask = __riscv_vmflt_vv_f32m2_b16 (abs_x, abs_y, vl);
  const vfloat32m2_t num = __riscv_vmerge_vvm_f32m2 (y, x, swap_mask, vl);
  const vfloat32m2_t den = __riscv_vmerge_vvm_f32m2 (x, y, swap_mask, vl);
  // ...
  const vfloat32m2_t adj = __riscv_vmerge_vvm_f32m2 (neg_pi_2, pi_2_vec, atan_ge_zero, vl);
  result = __riscv_vmerge_vvm_f32m2 (result, __riscv_vfsub_vv_f32m2 (adj, result, vl), swap_mask, vl);
  // ...
  const vfloat32m2_t add_val = __riscv_vmerge_vvm_f32m2 (neg_pi, pi_vec, y_ge_zero, vl);
  result = __riscv_vmerge_vvm_f32m2 (result, __riscv_vfadd_vv_f32m2 (result, add_val, vl), x_lt_zero, vl);
```

同一套多项式逼近适用于已交换/未交换的 `atan_input`，象限与 \pi 修正完全由掩码与 `vmerge` 完成。

### expf 指数特例

构造 2^n 时，正常情况用指数域移位；n = -127 时需落到非规格化常数。这里用 `vmseq` 得到“是否 n=-127”的掩码，再用 `vmerge` 在两路 `2^n` 结果中选一路。

```cpp
  const vbool16_t is_n_neg127 = __riscv_vmseq_vx_i32m2_b16 (n, -127, vl);
  vfloat32m2_t two_n_sub = __riscv_vfmv_v_f_f32m2 (kExpfTwoToMinus127, vl);
  vfloat32m2_t two_n = __riscv_vmerge_vvm_f32m2 (two_n_normal, two_n_sub, is_n_neg127, vl);
  return __riscv_vfmul_vv_f32m2 (exp_r, two_n, vl);  // exp(x) = 2^n * exp(r)
```

标量里会写 `if (n == -127) ...`；向量里改为并行比较 + 合并，两路都算出再选，代价通常仍优于分支。

### 盒内点索引

轴向盒筛选：每个维度上“≥ min 且 ≤ max”用两次比较与一次 `vmand`，三轴掩码再 `vmand` 得到“点在盒内”掩码。索引用 `vid` 与 `vcompress` 压紧，仅当 `vcpop` > 0 时写入 `indices`，避免空掩码时的多余存储。

```cpp
    vbool16_t in_x = __riscv_vmfge_vf_f32m2_b16 (vx, min_x, vl);
    in_x = __riscv_vmand_mm_b16 (in_x, __riscv_vmfle_vf_f32m2_b16 (vx, max_x, vl), vl);
    vbool16_t in_y = __riscv_vmfge_vf_f32m2_b16 (vy, min_y, vl);
    in_y = __riscv_vmand_mm_b16 (in_y, __riscv_vmfle_vf_f32m2_b16 (vy, max_y, vl), vl);
    vbool16_t in_z = __riscv_vmfge_vf_f32m2_b16 (vz, min_z, vl);
    in_z = __riscv_vmand_mm_b16 (in_z, __riscv_vmfle_vf_f32m2_b16 (vz, max_z, vl), vl);
    vbool16_t mask = __riscv_vmand_mm_b16 (__riscv_vmand_mm_b16 (in_x, in_y, vl), in_z, vl);

    const vuint32m2_t vid = __riscv_vadd_vx_u32m2 (__riscv_vid_v_u32m2 (vl), static_cast<uint32_t> (i), vl);
    const vuint32m2_t compressed = __riscv_vcompress_vm_u32m2 (vid, mask, vl);
    const std::size_t cnt = __riscv_vcpop_m_b16 (mask, vl);
    if (cnt > 0)
    {
      // cnt <= vl <= VLMAX for this strip; vcompress packs the first cnt lanes.
      const std::size_t vl_store = __riscv_vsetvl_e32m2 (cnt);
      std::uint32_t* const out_u32 =
          reinterpret_cast<std::uint32_t*> (indices.data () + l);
      __riscv_vse32_v_u32m2 (out_u32, compressed, vl_store);
      l += static_cast<int>(cnt);
    }
```

这是“掩码筛选 + 压缩索引”的例子，与仅用 `vmerge` 改写数据值的应用场景互补。

### 角度分桶

将弧度转为角度后，负角度先折叠到 [0, 180)（比较 + `vmerge`）；再在 (22.5, 67.5) 等区间上用 `vmand` 组合上下界，最后用多次 `vmerge` 把 0°、45°、90°、135° 离散方向写入（未命中任何区间时保持 0° 基准）。

```cpp
    vbool16_t m_neg = __riscv_vmflt_vf_f32m2_b16(v_deg, 0.0f, vl);
    vfloat32m2_t v_deg_fold =
        __riscv_vfadd_vf_f32m2(v_deg, 180.0f, vl);
    v_deg = __riscv_vmerge_vvm_f32m2(v_deg, v_deg_fold, m_neg, vl);
    // ...
    vbool16_t m45 = __riscv_vmfgt_vf_f32m2_b16(v_deg, 22.5f, vl);
    m45 = __riscv_vmand_mm_b16(m45, __riscv_vmflt_vf_f32m2_b16(v_deg, 67.5f, vl), vl);
    // ... m90, m135 同理 ...
    // vmerge(op1, op2, mask) => mask ? op2 : op1; remainder is 0°
    vfloat32m2_t result = __riscv_vmerge_vvm_f32m2(v_0, v_45, m45, vl);
    result = __riscv_vmerge_vvm_f32m2(result, v_90, m90, vl);
    result = __riscv_vmerge_vvm_f32m2(result, v_135, m135, vl);
```

多个互斥区间在标量里常是 `if / else if`；向量里用各区间掩码 + 链式 `vmerge`，后写的桶覆盖先写的。

### 区间外置零

```cpp
vbool16_t ge_a = __riscv_vmfge_vf_f32m2_b16(v_data, A, vl);
vbool16_t le_b = __riscv_vmfle_vf_f32m2_b16(v_data, B, vl);
vbool16_t inside = __riscv_vmand_mm_b16(ge_a, le_b, vl);
vfloat32m2_t zero = __riscv_vfmv_v_f_f32m2(0.0f, vl);
vfloat32m2_t out = __riscv_vmerge_vvm_f32m2(zero, v_data, inside, vl);
```

### 有条件倒数

- 下例的 `vfrdiv` 计算标量除以向量元素。用 `_mu` 保留未选通道的初值 `zero`。输入 `[2, 0, -4, 4]` 时，输出 `[0.5, 0, 0, 0.25]`[^intrinsics]。

```cpp
vbool16_t ok = __riscv_vmfgt_vf_f32m2_b16(v_x, 0.0f, vl);
vfloat32m2_t zero = __riscv_vfmv_v_f_f32m2(0.0f, vl);
vfloat32m2_t inv = __riscv_vfrdiv_vf_f32m2_mu(ok, zero, v_x, 1.0f, vl);
```

## 参考资料

[^masking]: [RVV 1.0 的掩码执行与异常](https://github.com/riscvarchive/riscv-v-spec/blob/v1.0/v-spec.adoc#53-vector-masking)
[^policies]: [尾部状态和掩码保留的区别](Tail-Agnostic-Tail-Undisturbed.zh.md#尾部与掩码)
[^intrinsics]: [RVV 内建函数 1.0 的类型和策略后缀](https://github.com/riscv-non-isa/riscv-rvv-intrinsic-doc/blob/v1.0-ratified/doc/rvv-intrinsic-spec.adoc)
