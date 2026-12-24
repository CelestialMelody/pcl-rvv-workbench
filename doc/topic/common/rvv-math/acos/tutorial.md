# 从拟合系数到 RVV 反余弦

- 从一个实际输入 `x=0.5f` 走过acos 约化、系数求解、float32 量化、向量求值和结果检查。三维锐角用一对点积恰好为 0.5 的法线，把同一个输入送进 acos。
- [运行命令](../../../../../topic/common/rvv-math/acos/doc/run-command.md)提供本地拟合和板卡入口。[单项测试](../../../../../topic/common/rvv-math/acos/doc/test-command.md)可复跑精度与调用边界。[镜像说明文件](../../../../mirror/topic/common/rvv-math/acos/README.md)用于查脚本、源码与配置。

## 现有的两种数学结构

- 普通数组路径对每个 float32 输入调用 `std::acos(double(x))`，最后舍入成 float32。工作台用它做计时基线。PCL 普通 `getAngle3D` 还会归一化输入向量，在两者的 float 点积上调用 double acos。
- x86 的 `acos_SSE` 和 `acos_AVX` 共用八个常数，计算 $A(x)\sqrt{b_0+b_1x}+C(x)$。$A$ 和 $C$ 各有三个二次多项式系数，平方根内有两个参数。工作台的 `rvv-nelder-mead-8` 用同一模型与八常数构造 FMA 对照[^legacy]。
- 工作台的约化路径使用 $\sqrt{1-x}\,Q(1-x)$。对有限的单位向量，$x$ 取两向量的绝对点积，舍入略超出 1 时截到 1[^reference]<sup>,</sup>[^acute-test]。

### 八常数怎样从拟合得到

- 旧 `common.hpp` 注释给出的模型是 $A(x)=a_0+x(a_1+xa_2)$、$C(x)=c_0+x(c_1+xc_2)$。训练点为 `0, 0.0025, …, 0.9975`，对 400 点的角度误差取平方后求平均。平方根内为负的一点记作代价 10。
- 原始初值按 `a0,a1,a2,b0,b1,c0,c1,c2` 排为 `[1.57,0,0,1,-1,0,0,0]`。初值对应 $1.57\sqrt{1-x}$。Nelder–Mead 用八维参数空间中的单纯形搜索较低的平均损失。$b_0,b_1$ 在平方根里，改变它们会改变其他系数所乘的函数，八个未知数无法拆成固定基函数上的线性组合。
- 本地 `fit_nelder_mead` 的损失函数以三段模型构成角度。对每个点先计算弧度差，再用 `where` 选择平方误差或负根号惩罚。求解器每次得到一个平均损失，据此移动单纯形[^fit]。

```python
    def mean_squared_error(coefs):
        scale, radicand, shift = legacy_terms(x, coefs)
        error = scale * np.sqrt(np.maximum(0, radicand)) + shift - angles
        terms = np.where(radicand < 0, 10, error**2)
        # 按 x 递增累加，对齐旧 PCL 注释的累加方向。
        return np.cumsum(terms)[-1] / len(x)

    result = ensure_success(minimize(mean_squared_error, initial, method='Nelder-Mead', options=options))
```

- 本地 [fit_acos.py 的说明](../../../../mirror/topic/common/rvv-math/acos/fit/fit_acos.py.md)提供 `rvv-nelder-mead-8` 复算。结果按源码的八位小数打印后，八个 float32 位型与旧源码常数一致。以 `a2` 为例，求解值约为 `0.0535489742615`，源码字面量取 `0.05354897f`，位型为 `3d5b562a`。
- 在 `x=1` 代入这些常数，平方根内的 $b_0+b_1$ 约为 `4.296e-5`，$C(1)$ 约为 `-1.2631e-4`。两部分相加得到约 `0.009642 rad`。这个端点超出了训练网格，模型的结构也没有将它固定为零。

## 为何提取平方根

- 设 $\theta=\arccos x$、$u=1-x$，其中 $x\in[0,1]$。半角公式给出 $1-\cos\theta=2\sin^2(\theta/2)$。因此 $\theta=2\arcsin\sqrt{u/2}$。
- 令 $t=\sqrt{u/2}$。当 $u>0$ 时，精确角度可以写成

  $$
  \arccos(1-u)=\sqrt{u}\,g(u),\qquad
  g(u)=\sqrt{2}\,\frac{\arcsin t}{t}.
  $$

- $x$ 接近 1 时 acos 的斜率发散。提取 $\sqrt{u}$ 后，$g$ 在 $u=0$ 的极限为 $\sqrt 2$，在附近有 $g(u)=\sqrt{2}(1+u/12+3u^2/160+\cdots)$。工作台用 $Q(u)=\sum_{j=0}^{m-1}q_ju^j$ 拟合这部分光滑变化。最终再乘 $\sqrt u$，把 `x=1` 的返回值固定为正零。
- 代入 `x=0.5`，得到 `u=0.5`、`t=0.5`、精确角度 $\pi/3$。相除得到 $g(0.5)=(\pi/3)/\sqrt{0.5}\approx1.480960979$。

## 由两个不等式求初值

- 令 $m$ 为系数个数。对每个网格点 $u_i$ 取一行 $v_i=[1,u_i,\ldots,u_i^{m-1}]$。未知量为 $m$ 个系数和误差上限 $E\ge0$。要让所有点的 $|Q(u_i)-g(u_i)|\le E$，每点加入两条线性约束

  $$
  v_i\cdot q-E\le g(u_i),\qquad
  -v_i\cdot q-E\le-g(u_i).
  $$

- 以六个系数和 `u=0.5` 为例，第一条约束的矩阵行是 `[1, 0.5, 0.25, 0.125, 0.0625, 0.03125, -1]`。右侧是约 `1.480960979`。第二条把前六列和右侧变号，最后一列仍为 `-1`。
- 脚本 `solve_minimax` 将两组行纵向拼接。传给求解器的目标向量仅在最后一列为 1，让求解器选择满足所有行的最小 $E$[^fit]。

```python
    error_column = -np.ones(target.size)
    upper = np.vstack([np.c_[basis, error_column], np.c_[-basis, error_column]])
    count = basis.shape[1]
    result = linprog([0] * count + [1], A_ub=upper, b_ub=np.r_[target, -target],
                     bounds=[(None, None)] * count + [(0, None)], method=solver, options=options)
```

### Powell 如何使用初值

- 这里用 **Powell 方向集法**（Powell’s direction-set method）拟合系数。工作台调用 SciPy 的改进 Powell 法。它在当前系数向量 $q$ 处选一个方向 $d$，只用目标函数值搜索 $q+\alpha d$ 中较好的 $\alpha$。一轮依次沿方向集搜索，并根据这一轮的进展更新方向[^powell]。
- `fit_powell` 先在 $u\in[0.001,1]$ 的 10,000 点用上述约束拟合 $g$。这个区间对应 `x∈[0,0.999]`，初值阶段每点都可以除以 $\sqrt{u}$。用 `seed.x[:-1]` 拿到系数向量，最后一个未知量 $E$ 留在 LP 结果。
- Powell 的目标换成重构后的角度。在 200,001 个 `x∈[0,0.999]` 的点，对每组试探系数重新计算 $\max_i|\sqrt{1-x_i}Q(1-x_i)-\arccos x_i|$。例如只改常数项 $q_0$ 时，`x=0.5` 的预测角度变化量是 $\sqrt{0.5}\,\alpha$。求解器仍以全网格的最坏点来评分。工作台按第二步实际运行的求解器命名[^fit]。

```python
    def max_angle_error(coefs):
        return np.max(np.abs(weight * np.polyval(coefs[::-1], u) - angles))

    options = {'maxiter': 800, 'ftol': 1e-15}
    result = ensure_success(minimize(max_angle_error, initial, method='Powell', options=options))
```

- 工作台的六系数拟合中，LP 初值的 `q0` 约为 `1.414212391464`，Powell 调整到 `1.414212408274`。`fit.json` 里的 `initial_lp` 和 `float64` 分别记录调整前后的整组值。量化后的 `q0` 位型为 `3fb504ea`，用 `0x1.6a09d4p+0f` 固定到系数头。六个位型见[报告附录](report.md#附录-a-拟合和编译位型)。

### 角度误差的线性规划

- 角度 LP 的原理是**加权极小极大多项式逼近**（weighted minimax polynomial approximation）。工作台把这个离散 Chebyshev 逼近写成线性规划，用 `highs-ds`（HiGHS 对偶修正单纯形法）求解。方法标识 `rvv-angle-lp-6` 中的 `angle-lp` 指按角度误差建模的线性规划，结尾 `6` 为系数个数[^chebyshev]<sup>,</sup>[^highs-ds]。
- 保留同一个 $Q(u)$，把矩阵行从 $v_i$ 换成 $\sqrt{u_i}\,v_i$，把右侧从 $g(u_i)$ 换成 $\arccos(1-u_i)$。平方根是由输入确定的权重，未知量仍线性进入约束。在 $u_i>0$ 的采样点，最终弧度差就是 $\sqrt{u_i}|Q(u_i)-g(u_i)|$。对每点加上上界和下界约束，最小化共同上界 $E$。
- 在 `u=0.5`，第一行的前六列都乘以 `sqrt(0.5)`，右侧改成 $\pi/3$。在 `u=0`，行的前六列和右侧都为零，约束只要求 $E\ge0$。因此这条配方可以在 `[0,1]` 包含端点求解。
- `fit_angle_lp` 用 50,001 个 $u$ 网格点和 `highs-ds`。求出的六个系数属于工作台的 `rvv-angle-lp-6`。原 `fit_angle_lp5.py` 求的就是五次多项式，现已并入本地拟合入口。

```python
    u = np.linspace(0, 1, points)
    angles = np.arccos(1 - u)
    basis = np.sqrt(u[:, None]) * u[:, None] ** np.arange(count)
```

- Powell 第二步和角度 LP 都以最终的最大绝对弧度误差为目标。本地配方采用的区间、网格和求解步骤各有差别。拟合在主机上完成，系数确定后，两条六系数运行路径都做开方、五次 Horner FMA 和乘法。靠近零时 float32 的 ULP 较小，实际位差由 C++ 测试检查。

## 把求解结果变成 RVV 指令

- 脚本计算两遍模型误差。第一遍按 float64 系数求值，第二遍将系数先舍入为 float32，再用 float64 求值，观察常量量化的影响。C++ 用十六进制 float 字面量固定实际位型。以工作台 Powell 六系数的 `q0` 为例，十进制值 `1.4142124082744565` 舍入为 `3fb504ea`，可写为 `0x1.6a09d4p+0f`[^coefficients]。
- 对约化模型，Horner 从 $q_{m-1}$ 开始，按 $q\leftarrow u\,q+q_j$ 一直递推到 $q_0$。这样避免为每个幂单独做乘法。下段是工作台 `horner` 中的 RVV 递推。内置函数把上一轮结果乘 $u$ 后加广播的 $q_j$，每通道只舍入一次[^kernel]。

```cpp
  q = __riscv_vfmacc_vv_f32m2(__riscv_vfmv_v_f_f32m2(c[i], vl), u, q, vl);
  if constexpr (i == 0)
    return q;
  else
    return horner<i-1>(c, u, q, vl);
```

- `acos_rvv` 的约化候选先广播 1，再按各通道做减法。 `vfmax` 防止浮点输入略大于 1 时对负数开方。Horner 初值广播最高次系数，模板的起始下标 `c.size()-2` 指向第一个参与加法的次高次系数。所有约化方法都经过这条运算链[^kernel]。

```cpp
    const auto one = __riscv_vfmv_v_f_f32m2(1.0f, vl);
    const auto u = __riscv_vfmax_vf_f32m2(__riscv_vfsub_vv_f32m2(one, x, vl), 0.0f, vl);
    const auto q = horner<c.size()-2>(c, u, __riscv_vfmv_v_f_f32m2(c.back(), vl), vl);
    return __riscv_vfmul_vv_f32m2(__riscv_vfsqrt_v_f32m2(u, vl), q, vl);
```

- 一段数据由 `vsetvl_e32m2(剩余元素)` 决定活跃通道。RVV 加载 `x`，以向量减法和最大值计算 `u=max(1-x,0)`，在每条通道跑相同的 Horner 链，再将 `vfsqrt(u)*q` 写回。系数是编译时常量。五、六、八个系数分别对应四、五、七次 Horner FMA。Jupiter 上 e32m2 一段最多 16 个通道，尾段以实际 `vl` 读写。
- 用工作台的六个 Powell 系数计算 `x=0.5f`。从 `q5≈0.004346736707` 开始，第一条 FMA 得 `-0.0001869462430`，第五条得 `1.480962157`。float32 平方根为 `0.7071067691`，最后乘法给出 `1.0471984148 rad`。同序标量 `std::fma(float,float,float)` 也得到该位型。独立的高精度角度是 `1.0471975512 rad`，差约 `8.636e-7 rad`[^kernel]<sup>,</sup>[^accuracy]。
- 标量逐位相等用于查向量求值顺序、数据布局与尾段。与长精度 acos 的弧度差用于查模型和整个 float32 求值的合计误差。

## 同一个数怎样进入三维锐角

- 取近似单位向量 `a=(0.5, sqrt(0.75), 0)` 与 `b=(1, 0, 0)`。`experiment/acos.cpp` 的锐角计时核 `run_rvv()` 先算 `ax*bx`，再用两次 FMA 依次并入 y、z 分量。在有限输入上，`vfmin` 对绝对点积和 1 取最小值。本例传给 `acos_rvv()` 的值为 `0.5f`。PCL 的普通 `getAngle3D()` 在点积前归一化两向量[^kernel]<sup>,</sup>[^acute-test]。
- 贴近共线时，点积从 1 舍入成相邻 float32，acos 输出会出现约 `3.45e-4 rad` 的变化。独立几何对照用 $\operatorname{atan2}(\|a\times b\|,|a\cdot b|)$ 直接从两向量求角。这样把点积量化与多项式误差分开检查。
- 下游夹具固定权重 `0.5`、欧氏点距 `0.125`，加权距离化为 $0.5\theta+0.0625$。只有 `distance < threshold` 才计为内点，等于阈值时也在外。固定这两项后，距离变化可追溯到角度。同一个点靠近阈值时，角度差就可能改变计数[^plane]。[实测数值与八系数反例](report.md#34-点积误差如何影响下游)
- 计时任务 `BENCH=acute` 覆盖六列坐标加载、点积、截断和角度写回。

在这项锐角计时中，普通函数 `acute_auto()` 调用 `clamped_dot()`，源码已经写了两次 `std::fma`。目标程序里的两条 `fmadd.s` 与这个顺序一致。编译器对普通表达式的隐式融合开关不会拆开显式调用。法线平面里的普通加权求和则由编译器决定是否融合。[固定阈值的影响](../../../sample_consensus/normal-plane/select-within-distance/tutorial.md#为什么要把阈值固定下来)

### 两个方向怎样传给锐角函数

先确认两个方向都已单位化，再根据第二个方向在本批内是否相同选择重载。若长度没有保证，见[一般方向的求角条件](deferred/non-unit-directions.md)。

法线平面计数和选点都先把一批点法线读成 `nx、ny、nz` 三个向量。两处的平面方向 `(a,b,c)` 都固定，区别在于传给 `getAcuteAngle3DRVV_f32m2` 的后三个方向分量怎样表示。

| 传参方式 | 以 x 分量为例 | 点积使用的指令 |
| --- | --- | --- |
| [计数直接传标量](../../../sample_consensus/normal-plane/count-within-distance/tutorial.md#直接使用单位方向) | `a` 是所有活跃通道共用的 `float` | `vfmul.vf` 和两次 `vfmacc.vf` |
| [选点先广播](../../../sample_consensus/normal-plane/select-within-distance/tutorial.md#用一次索引加载取齐字段) | `x2 = __riscv_vfmv_v_f_f32m2(a, vl)`，每个活跃通道都有 `x2[i] = a` | `vfmul.vv` 和两次 `vfmacc.vv` |

同样广播 `b、c` 后，向量重载每个通道计算的点积与标量重载相同。若每个点要与各自不同的第二个方向配对，就需要为各通道分别提供方向分量。

广播只复制系数，不改变方向长度。两个重载共用反余弦多项式，但下面的截断写法不同，比较传参开销时要固定截断方式。

计数只汇总掩码中置位的个数，选点还要保留原下标和残差以便压缩和写回。同时需要保留哪些值、寄存器够不够用，取决于编译器怎样安排整个循环。已有 [计数对照](../../../sample_consensus/normal-plane/count-within-distance/report.md#字段读取方式的选择)和[选点对照](../../../sample_consensus/normal-plane/select-within-distance/report.md#法线读取方式的选择)在同一板上得到不同选择。

### 保留非有限点积

- 直接执行 `vfmin(abs_dot, 1)` 时，若 `abs_dot` 为 NaN，指令会返回另一个操作数 `1`，于是 `acos(1)` 得到零弧度。对 `u=1−abs_dot` 直接执行 `vfmax(u, 0)` 也会把 NaN 变成 `0`。这两种写法都会让 NaN 法线产生一个有限的零锐角[^rvv-minmax]。
- PCL 的 `common/include/pcl/common/impl/rvv_math.hpp` 在 `getAcuteAngle3DRVV_f32m2()` 中先计算 `u`。`vmflt` 检查 `abs_dot < +∞`，NaN 与无穷对应的 `finite` 位为 0。两组向量之间的锐角使用 `vmand` 选中点积有限且 `u <= 0` 的通道，再由 `vfmerge` 写入零。法线平面计数传入同一个标量平面方向，重载用带掩码的 `vfmax` 在有限通道取 `max(u, 0)`。两种写法都保留非有限通道的 `u`，复用同一个多项式。[^pcl-acute]。[计数调用处的点积](../../../sample_consensus/normal-plane/count-within-distance/tutorial.md#直接使用单位方向)

```cpp
const auto u = __riscv_vfrsub_vf_f32m2(abs_dot, 1.0f, vl);
const auto finite = __riscv_vmflt_vf_f32m2_b16(abs_dot, std::numeric_limits<float>::infinity(), vl);
const auto saturate = __riscv_vmand_mm_b16(
    finite, __riscv_vmfle_vf_f32m2_b16(u, 0.0f, vl), vl);
const auto bounded_u = __riscv_vfmerge_vfm_f32m2(u, 0.0f, saturate, vl);
return detail::acosRVVFromOneMinusDot(bounded_u, vl);
```

- `AcuteAngleRejectsNonFiniteDot` 用 `(0,0,z)` 与 `(0,0,1)` 构造点积。当 `z` 为 NaN 时，`u` 保持 NaN，约化核求出的锐角也是 NaN。当 `z` 为正无穷或负无穷时，`u` 为负无穷，开方得到 NaN。当 `z` 为 `1.0f` 或其后一个 `float` 时，合并后的 `u` 为零，锐角仍为零[^nonfinite-angle]。
- 法线平面计数将 NaN 锐角带入混合残差。`vmflt` 对该项写出 0，与普通计数的 `distance < threshold` 给出同样的判定。[NaN 法线的计数算例](../../../sample_consensus/normal-plane/count-within-distance/tutorial.md#无效法线和临界比较)

## 方法名与参数个数

- `make fit TOPIC=common/rvv-math/acos FIT_METHOD=rvv-powell-6` 用工作台的配方重新求解。`fit.json` 的 `float32_bits` 可与 `acos_coefficients.hpp` 中的字面量逐位核对。
- 本主题的标量与 RVV 核都读取该系数头，实测的编译依赖记录实际包含路径，运行上下文保存该文件的指纹。

| 方法名 | 实际计时路径中的常量来源 |
| --- | --- |
| `compiler-auto-vec` | 普通 C++ 循环调用系统数学库的 double `std::acos` |
| `rvv-powell-5` | 工作台求解并固化的 5 个 Powell 系数，四次 $Q$ |
| `rvv-powell-6` | 工作台求解并固化的 6 个 Powell 系数，五次 $Q$ |
| `rvv-powell-8` | 工作台求解并固化的 8 个 Powell 系数，七次 $Q$ |
| `rvv-angle-lp-6` | 工作台按角度误差求得的 6 个 LP 系数，五次 $Q$ |
| `rvv-nelder-mead-8` | 旧 PCL SIMD 的 8 个模型参数，在工作台用 RVV FMA 求值 |

- 方法名后缀包括常数项。工作台脚本可逐位重现固化的 Powell 五、六、八系数和六系数角度 LP。旧八常数要先按源码保留八位小数，再量化为 float32。[拟合命令](../../../../../topic/common/rvv-math/acos/doc/run-command.md#在工作台求系数) · [实验条件和结果](report.md)

## 参考资料

[^legacy]: [PCL 八常数模型和锐角计算](../../../../reference/rvv/math/getAcuteAngle3DRVV.zh.md)
[^reference]: [多项式拟合与误差度量](../../../../reference/rvv/math/remez-coeffs.zh.md)
[^fit]: [工作台拟合求解器](../../../../../topic/common/rvv-math/acos/fit/fit_acos.py)
[^coefficients]: [编入工作台的 float32 字面量](../../../../../topic/common/rvv-math/acos/experiment/acos_coefficients.hpp)
[^kernel]: [标量与 RVV 数组核](../../../../../topic/common/rvv-math/acos/experiment/acos.cpp)
[^accuracy]: [误差门槛和端点测试](../../../../../topic/common/rvv-math/acos/test/src/case/test_acos_accuracy.cpp)
[^acute-test]: [单位向量、独立几何和目标 PCL 对照](../../../../../topic/common/rvv-math/acos/test/src/case/test_acute_angle.cpp)
[^rvv-minmax]: [RISC-V 向量浮点最小值与最大值](https://docs.riscv.org/reference/isa/v20240411/unpriv/v-st-ext.html) · [单个 NaN 操作数的取值规则](https://docs.riscv.org/reference/isa/v20240411/unpriv/f-st-ext.html)
[^pcl-acute]: [PCL 公共锐角实现与配套测试](../../../../../topic/common/rvv-math/acos/patch/README.md#数学头与原生用例)
[^nonfinite-angle]: [AcuteAngleRejectsNonFiniteDot 的输入与断言](../../../../../topic/sample_consensus/normal-plane/count-within-distance/test/src/case/test_nonfinite.cpp)
[^plane]: [法线距离形态的阈值用例](../../../../../topic/common/rvv-math/acos/test/src/case/test_plane_distance.cpp)

[^powell]: [SciPy 1.17 的改进 Powell 法](https://docs.scipy.org/doc/scipy-1.17.0/reference/optimize.minimize-powell.html) · [Powell 方向法原论文](https://doi.org/10.1093/comjnl/7.2.155)
[^chebyshev]: [Boyd 与 Vandenberghe，Convex Optimization，第 1.2.2 节用线性规划解 Chebyshev 逼近](https://stanford.edu/~boyd/cvxbook/bv_cvxbook.pdf)
[^highs-ds]: [SciPy 1.17 的 HiGHS 对偶单纯形接口](https://docs.scipy.org/doc/scipy-1.17.0/reference/optimize.linprog-highs-ds.html)
