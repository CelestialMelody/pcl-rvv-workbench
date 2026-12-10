# RVV 尾部策略与跨轮累加

- 如果向量累加器跨多个分块使用，先核对最后归约使用的长度。某轮 `vl` 缩短时，之前累积在高位通道的值可能仍是最终求和的输入。

## 尾部与掩码

- `vta` 处理索引大于等于 `vl` 的目标尾部。尾部保留（`tu`）保持这些通道的旧值，尾部无关（`ta`）时通常允许保留旧值或写全 1，软件依赖的是活跃通道[^tail-policy]。
- `vma` 处理 `vl` 范围内被掩码关闭的通道，可独立选择掩码保留（`mu`）或掩码无关（`ma`）。产生掩码的指令，其目的寄存器尾部按 `ta` 处理[^tail-policy]。

## 跨轮更新与归约

1. 初始化归约会读取的全部通道。例如先在 8 个通道中累加得到 `[1, 2, 3, 4, 5, 6, 7, 8]`。
2. 若下一轮 `vl = 3`，加上 `[1, 2, 3]` 后，用 `_tu` 保持余下五个通道，结果为 `[2, 4, 6, 4, 5, 6, 7, 8]`。带掩码的累加若还要保留未选通道，再选择对应的 `mu` 策略。
3. 最后按 8 个通道归约，得到 42。若更新时采用 `ta`，高位值不受保留约束，归约可能随硬件改变。只在当前 `vl` 内消费的临时值可用默认尾部无关策略。

## 研究期归约示例

- 以下片段分别来自研究期 `common/include/pcl/common/impl/common.hpp` 和 `2d/include/pcl/2d/impl/kernel.hpp`。进入循环前设置归约长度，分块内按实际 `vl` 更新。在 `setvl_e32m2(n)` 返回小于 `VLMAX` 的实现上，后续归约使用原调用实际返回的值。合法返回区间见[向量长度规则](RVV%20VLA.zh.md#选择本轮长度)。

| 函数 | 归约指令 | 研究期代码使用的归约长度 |
| --- | --- | --- |
| `calculatePolygonAreaRVV` | `vfredusum` | `vlmax = setvl_e32m2(~0)` |
| `getMeanStdKernelRVV` | `vfredosum` | `max_vl = setvl_e32m2(n)` |
| `sumReduceRVV` | `vfredosum` | `max_vl = setvl_e32m2(n)` |

### 多边形面积

- `calculatePolygonAreaRVV` 累加相邻边的叉积分量。各轴的 `vfadd` 使用 `_tu` 保护累加器，当前分块的 `cx`、`cy`、`cz` 只在本轮使用，最终按 `vlmax` 归约。

```cpp
    v_acc_x = __riscv_vfadd_vv_f32m2_tu (v_acc_x, v_acc_x, cx, vl);
    v_acc_y = __riscv_vfadd_vv_f32m2_tu (v_acc_y, v_acc_y, cy, vl);
    v_acc_z = __riscv_vfadd_vv_f32m2_tu (v_acc_z, v_acc_z, cz, vl);
    i += vl;
  }

  vfloat32m1_t v_zero = __riscv_vfmv_s_f_f32m1 (0.0f, 1);
  float rx = __riscv_vfmv_f_s_f32m1_f32 (__riscv_vfredusum_vs_f32m2_f32m1 (v_acc_x, v_zero, vlmax));
  float ry = __riscv_vfmv_f_s_f32m1_f32 (__riscv_vfredusum_vs_f32m2_f32m1 (v_acc_y, v_zero, vlmax));
  float rz = __riscv_vfmv_f_s_f32m1_f32 (__riscv_vfredusum_vs_f32m2_f32m1 (v_acc_z, v_zero, vlmax));
```

### 均值与标准差

- `getMeanStdKernelRVV` 的 `v_acc_sum`、`v_acc_sq` 跨轮保留中间值。`vfadd` 和 `vfmacc` 使用 `_tu`。这里 `vfmacc` 的两种形式都接收四个参数，尾部语义由内建函数后缀区分。

```cpp
    v_acc_sum = __riscv_vfadd_vv_f32m2_tu (v_acc_sum, v_acc_sum, v, vl);
    v_acc_sq  = __riscv_vfmacc_vv_f32m2_tu (v_acc_sq, v, v, vl);
    i += vl;
  }
  vfloat32m1_t v_zero = __riscv_vfmv_s_f_f32m1 (0.0f, 1);
  vfloat32m1_t v_sum  = __riscv_vfredosum_vs_f32m2_f32m1 (v_acc_sum, v_zero, max_vl);
  vfloat32m1_t v_sq   = __riscv_vfredosum_vs_f32m2_f32m1 (v_acc_sq,  v_zero, max_vl);
```

### 连续数组求和

- `sumReduceRVV` 从紧凑的 `float` 缓冲区加载当前分块，用 `_tu` 跨轮累计，最终按预先选定的 `max_vl` 求和。

```cpp
  while (j0 < n) {
    std::size_t vl = __riscv_vsetvl_e32m2(n - j0);
    vfloat32m2_t v_buf = __riscv_vle32_v_f32m2(buf.data() + j0, vl);
    v_acc = __riscv_vfadd_vv_f32m2_tu(v_acc, v_acc, v_buf, vl);
    j0 += vl;
  }
  vfloat32m1_t v_zero = __riscv_vfmv_s_f_f32m1(0.0f, 1);
  vfloat32m1_t v_sum =
      __riscv_vfredosum_vs_f32m2_f32m1(v_acc, v_zero, max_vl);
```

## 参考资料

[^tail-policy]: [RVV 1.0 规范 3.4.3，尾部与掩码策略](https://github.com/riscvarchive/riscv-v-spec/blob/v1.0/v-spec.adoc#343-vector-tail-agnostic-and-vector-mask-agnostic-vta-and-vma)
