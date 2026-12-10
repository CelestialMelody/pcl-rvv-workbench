# acos 与三维向量锐角

- 计算已归一化向量的锐角时，先取点积绝对值，再将浮点舍入造成的略大于 1 的结果夹到 1。例如正反两个方向的单位向量点积分别可达 `1` 或 `-1`，取绝对值后均得到 0 弧度。
- 核对[反余弦实现](#21-pclacos_rvv_f32m2-实现)时，跟踪 `u = 1 - x`、`Q(u)` 和 `sqrt(u)`。锐角调用范围为 `[0, 1]`，拟合区间和误差目标随配方变化[^coefficients]。
- 下文用早期 AVX 和 RVV 的写法说明数学模型。当前工作台提供单列反余弦与三维锐角两种计时范围，并检查误差如何传到法线平面阈值。[主题命令](../../../../topic/common/rvv-math/acos/doc/run-command.md) · [成果报告](../../../topic/common/rvv-math/acos/report.md)

## 研究期算法与验证

### 1. 功能与数学原理

`getAcuteAngle3D`（计算两个向量的锐角）和 `acos`（反余弦函数的快速近似）用于快速计算两个 3D 向量之间的**锐角**夹角。

#### 1.1 `getAcuteAngle3D` 原理

计算两个向量 $\vec{v_1} = (x_1, y_1, z_1)$ 和 $\vec{v_2} = (x_2, y_2, z_2)$ 夹角的公式为：

$$
\theta = \arccos \left( \frac{\vec{v_1} \cdot \vec{v_2}}{|\vec{v_1}| |\vec{v_2}|} \right)
$$

**PCL 的特殊优化假设**：

1. **输入已归一化**：输入的向量要求是单位向量（模长为 1），因此分母 $|\vec{v_1}| |\vec{v_2}| = 1$，省略除法。
2. **只求锐角**：向量的点积可能是负数（表示钝角）。为了获得锐角（0 到 90度），我们需要对点积取绝对值：$| \vec{v_1} \cdot \vec{v_2} |$。
3. **数值稳定性 (Clamping)**：由于浮点误差，点积结果可能略微超过 1.0（例如 1.000001），这会导致 `acos` 返回 NaN。因此必须将输入限制在 `min(1.0, |dot|)`。

#### 1.2 `pcl::acos_RVV_f32m2` (快速近似) 原理

早期 RVV 优化比较了两种结构。测试保留 PCL SIMD 的八常数式作为对照。约化模型将 `x = 1` 附近的平方根因子显式提取出来。

$$
\arccos(x) \approx \sqrt{u}\,Q(u),\quad u=1-x
$$

其中 \(Q(u)\) 为 5 次多项式。早期六系数配方先拟合平方根约化后的核，再用 Powell 法减小 \(x\in[0,0.999]\) 网格上的最大绝对角度误差。[配方与初值](../../../topic/common/rvv-math/acos/tutorial.md#由两个不等式求初值)

### 2. 代码迁移分析：从 AVX 到 RVV

下面对比分析如何将 x86 AVX 代码转换为 RISC-V RVV 代码。

#### 2.1 `pcl::acos_RVV_f32m2` 实现

RVV 使用融合乘加（FMA）链在约化变量 `u = max(1 - x, 0)` 上做 Horner 求值。

1. 计算 `u = 1.0f - x`，并用 `vfmax` 避免输入略大于 1 时出现负数开方。
2. 用 Horner 计算五次多项式 `Q(u)`。
3. 返回 `sqrt(u) * Q(u)`。

下面用约化与求值片段说明指令排列。假设 `q0` 至 `q5` 已广播为向量。

```cpp
vfloat32m2_t u = __riscv_vfsub_vv_f32m2(one, x, vl);
u = __riscv_vfmax_vf_f32m2(u, 0.0f, vl);

vfloat32m2_t q = __riscv_vfmacc_vv_f32m2(q4, u, q5, vl);
q = __riscv_vfmacc_vv_f32m2(q3, u, q, vl);
q = __riscv_vfmacc_vv_f32m2(q2, u, q, vl);
q = __riscv_vfmacc_vv_f32m2(q1, u, q, vl);
q = __riscv_vfmacc_vv_f32m2(q0, u, q, vl);

return __riscv_vfmul_vv_f32m2(__riscv_vfsqrt_v_f32m2(u, vl), q, vl);
```

| **操作** | **AVX (__m256)** | **RVV (vfloat32m2_t)** | **说明** |
| ------ | ------ | ------ | ------ |
| **广播常数** | `_mm256_set1_ps(1.5f)` | `__riscv_vfmv_v_f_f32m2(1.5f, vl)` | 将标量复制到整个向量寄存器 |
| **多项式计算** | Horner 链 | `vfmacc(acc, u, q)` | RVV 使用 FMA 计算 `Q(u)` |
| **平方根** | `_mm256_sqrt_ps` | `__riscv_vfsqrt_v_f32m2` | 对 `u=1-x` 开方 |

#### 2.2 `getAcuteAngle3D` 实现对比

##### A. 点积 (Dot Product)

- **AVX**: 需要分别计算 `x1*x2`, `y1*y2`, `z1*z2` 然后两次 `add`。

  ```cpp
  const __m256 dot_product = _mm256_add_ps (_mm256_add_ps (_mm256_mul_ps (x1, x2), _mm256_mul_ps (y1, y2)), _mm256_mul_ps (z1, z2));
  ```

- **RVV**: 使用 `vfmacc` 级联。

  ```cpp
  // dot = x1*x2 + y1*y2 + z1*z2
  const vfloat32m2_t dot = __riscv_vfmacc_vv_f32m2(
    __riscv_vfmacc_vv_f32m2(
        __riscv_vfmul_vv_f32m2(x1, x2, vl),
        y1, y2, vl),
    z1, z2, vl);
  ```

##### B. 绝对值 (Absolute Value)

- **AVX (Bit Hack)**:

  ```cpp
  // 清除符号位：与 "-0.0f" (0x80000000) 进行 AND NOT 操作
  _mm256_andnot_ps(_mm256_set1_ps(-0.0f), dot_product)
  ```

- RVV (专用指令):

  RISC-V 提供了浮点符号注入指令 vfsgnj (Sign Injection)。

  - `vfsgnjx`: 结果符号 = `src1` 符号 XOR `src2` 符号。
  - **技巧**：如果 src1 和 src2 是同一个数，`Sign XOR Sign` 永远是 0 (正)。

  ```cpp
  // 绝对值：自己异或自己的符号位 -> 正数
  vfloat32m2_t dot_abs = __riscv_vfsgnjx_vv_f32m2(dot, dot, vl);
  ```

##### C. 数值截断 (Clamp to 1.0)

- **AVX**: `_mm256_min_ps(val, 1.0f)`
- **RVV**: `__riscv_vfmin_vf_f32m2(val, 1.0f, vl)` (直接使用向量-标量版本，更简洁)

### 3. 参数与验证记录

- 历史五次配方以 `acos(x) ~= sqrt(1-x) * Q(1-x)` 约化。以下为记录的十进制系数。当前工作台的构建读取工作台头文件中的 float32 常量。使用报告中的实验方法和配方来源解释各批计时。[数学主题报告](../../../topic/common/rvv-math/acos/report.md)
  - `q0 = 1.414212408248559`
  - `q1 = 0.117926522053977`
  - `q2 = 0.02571508511147162`
  - `q3 = 0.01095480727067022`
  - `q4 = -0.002360310714948563`
  - `q5 = 0.004346735271181379`

- 单列测试核对角度误差、边界和尾段。三维锐角测试还核对单位化输入、点积的舍入顺序和法线平面判定。[工作台单项测试](../../../../topic/common/rvv-math/acos/doc/test-command.md)
- 从工作台根目录按[主题命令](../../../../topic/common/rvv-math/acos/doc/run-command.md)准备拟合和交叉编译环境，再运行下列命令查看六系数拟合并在 QEMU 检查数学主题。实际板卡计时范围与汇总方法见[实板采集](../../../../topic/common/rvv-math/acos/doc/run-command.md#实板采集)。

```bash
make fit TOPIC=common/rvv-math/acos FIT_METHOD=rvv-powell-6
make verify TOPIC=common/rvv-math/acos
```

## 参考资料

[^coefficients]: [反余弦约化变量与 Remez、LP 系数候选](remez-coeffs.zh.md)
