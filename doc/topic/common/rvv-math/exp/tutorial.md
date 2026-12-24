# 一个高斯核角点，三种计算指数的方法

3×3 高斯核的左上角为什么是 **0.07511361**？从这个数出发，可以一路追到 PCL 怎样生成核、目标板的标准库怎样算 $e^{-1}$，以及怎样把一批不同的指数交给 RISC-V 向量扩展（RVV）一起算。

先在工作台根目录运行[高斯核算例](../../../../../topic/common/rvv-math/exp/doc/test-command.md#跟算高斯核)。第一组输出的第 0 行就是本文的角点。后两组分别用来检查极小权重和归一化。

```bash
make verify-gaussian TOPIC=common/rvv-math/exp TEST_DETAIL=1
```

## 1. 普通实现怎样得到九个权重

### 生成一次，用很多次

在 `2d/include/pcl/2d/impl/edge.hpp` 的 `Edge::detectEdgeCanny` 中，下面几行先生成平滑核，再用它对整幅输入做卷积。

```cpp
  kernel_.setKernelSize(3);
  kernel_.setKernelSigma(1.0);
  kernel_.setKernelType(kernel<PointXYZI>::GAUSSIAN);
  kernel_.fetchKernel(*gaussian_kernel);
  convolution_.setKernel(*gaussian_kernel);
  convolution_.setInputCloud(input_);
  convolution_.filter(*smoothed_cloud);
```

`fetchKernel` 按类型分派到 `pcl::kernel<PointXYZI>::gaussianKernel`。边长为 $K$ 时，它计算 $K^2$ 个指数。这里一共九次。之后每个像素要用九个权重做乘加，卷积不会为每个像素重新算九次指数。

### 从坐标算到实参

设行号为 $i$，列号为 $j$，都从 0 开始。令 $m=\lfloor K/2\rfloor$。位置到中心的距离平方为 $d^2=(i-m)^2+(j-m)^2$。PCL 先求未归一化权重 $a_{ij}$，然后让所有权重除以同一个和 $S$。

$$
x_{ij}=-\frac{d^2}{2\sigma^2},\qquad
a_{ij}=\exp(x_{ij}),\qquad
S=\sum_{i,j}a_{ij},\qquad w_{ij}=\frac{a_{ij}}{S}.
$$

在 `2d/include/pcl/2d/impl/kernel.hpp` 中，`gaussianKernel` 先把点云调成 $K\times K$，接着执行下面两段循环。读代码时注意 `kernel(j, i)` 的列号在前。

```cpp
  double sigma_sqr = 2 * sigma_ * sigma_;

  for (int i = 0; i < kernel_size_; i++) {
    for (int j = 0; j < kernel_size_; j++) {
      int iks = (i - kernel_size_ / 2);
      int jks = (j - kernel_size_ / 2);
      kernel(j, i).intensity = std::exp(
          static_cast<float>(-static_cast<double>(iks * iks + jks * jks) / sigma_sqr));
      sum += (kernel(j, i).intensity);
    }
  }

  // Normalizing the kernel
  for (std::size_t i = 0; i < kernel.size(); ++i)
    kernel[i].intensity /= sum;
```

这里有三处精度选择。`sigma_` 是 float，`2 * sigma_ * sigma_` 先按单精度相乘，再存入 double。分子是整数距离平方，转换到 double 后取负并做除法。最后的 `static_cast<float>` 使 `std::exp` 选择单精度重载。若改成先算单精度倒数再乘，传给指数的位模式可能已经不同。下面的实验保留原顺序。

代入 $K=3,\sigma=1$，中心是 (1,1)。左上角 (0,0) 的两个偏移都是 −1，$d^2=2$，所以指数实参为 −1。向右移动一格，$d^2=1$，实参变成 −0.5。中心距离为零，取负得到 −0，$e^{-0}=1$。

![九个位置从实参到归一化权重的对应关系](img/gaussian-lanes.svg)

图 1　蓝色为四角，绿色为四条边的中点，橙色为中心。下方数字标出按行展开后的位置。**沿着第 0 项看**，普通单精度指数得到 0.3678794503。下一项为 0.6065306664。`sum` 从 0 开始逐项累加，前两项之和为 0.9744101167，九项加完为 4.897640228。再做一次单精度除法，左上角得到 0.07511360943。

### 哪一步可以一起做

九个 $a_{ij}$ 互相独立。计算左上角的指数时，无需等中心的指数算完。`sum += ...` 却依赖上一步的部分和。浮点加法换顺序可能改变低位，而第二个循环的每一次除法都要用这个和。因此本题只把指数合批，按原顺序加回结果。

这个 3×3 核恰好只有三种不同实参。针对固定核还可以研究利用对称性或缓存整个核。这里的问题更一般，给定一列不保证重复的 float，怎样同时求出所有指数？这也决定了下面三种代码各自的职责。

| 从哪里开始读 | 输入和输出 | 解决的问题 |
| --- | --- | --- |
| [普通和 RVV 数组循环](../../../../../topic/common/rvv-math/exp/experiment/exp.cpp) | 两个不重叠数组和长度 | 比较读入、求值、写回的总成本 |
| [寄存器函数](../../../../../topic/common/rvv-math/exp/patch/v1/rvv_math.hpp.patch) | 一个输入向量和有效长度，返回一个向量 | 调用方已有向量时怎样直接求值 |
| [高斯核算例](../../../../../topic/common/rvv-math/exp/test/src/test_gaussian.cpp) | 核边长和 σ | 实际 PCL 输出和助手算出的权重相差多少 |

## 2. 普通 C++ 的一行代码做了什么

工作台把取坐标和归一化移到数组测量之外。普通入口 `exp_auto` 保留了相同的 float 重载。

```cpp
  for (std::size_t i = 0; i < count; ++i)
    out[i] = std::exp(in[i]);
```

编译时允许自动向量化。检查本次 RISC-V 可执行文件，循环中每次用 `flw` 读一个 float，调用 `expf@plt`，再用 `fsw` 存一个 float。`@plt` 是动态链接调用的跳转入口。继续查实际加载的 glibc 2.43.9000，才能看见这一步内部的算法。以下只解释本次库的实现，其他标准库可以采用不同算法[^libm]。

### 把指数拆成一个表项和一个小修正

从 $e^x=2^{x/\ln 2}$ 开始。假设已知最靠近 $x/\ln 2$ 的某个数 $k/32$，只要再计算两者的差，就能把一次大范围求幂转成查表和局部修正。定义

$$
z=\frac{32x}{\ln 2},\qquad k=\operatorname{nint}(z),\qquad t=z-k.
$$

这里 `nint` 表示取最近整数。在理想算术下 $|t|\le 1/2$。于是

$$
e^x=2^{k/32}\,2^{t/32}.
$$

**第一项怎样只用 32 个表项？** 把整数分成 $k=32a+b$，其中 $0\le b<32$。就有 $2^{k/32}=2^a\,2^{b/32}$。整数部分可以改浮点指数位，只有 $b$ 需要选表项。实际库把一部分位移预先扣在表项里，运行时取低五位查表，再把移位后的整数加回去[^table]。

**第二项为什么容易算？** $2^{t/32}=\exp(t\ln 2/32)$，自然指数的实参绝对值最多约 0.01083。这个区间很窄。库用三次多项式逼近这一项，常规路径用 double 计算，最后舍入回 float。实载库的指令中可以依次找到 `fcvt.d.s`、与 31 按位与、按索引读表、双精度融合乘加 `fmadd.d` 和 `fcvt.s.d`。

现在用左上角 $x=-1$ 核对这两步。$z\approx-46.1662413$，所以 $k=-46=32\times(-2)+18$，选第 18 号表项。大尺度因子约为 0.3692065365。余数 $t\approx-0.1662413$，修正因子约为 0.9964055476。两项相乘约为 0.3678794412，返回的 float 是 0.3678794503。

## 3. 从查表法推导适合一批 float 的计算

如果沿用上面的分法，左上角查表项 18，右边的 −0.5 查表项 9，中心查表项 0。RVV 可以按各自的索引取数，但这需要为每项准备索引和双精度中间量。另一种选择是把 32 份合成一份。所有位置都只需构造整数次幂，代价是余数区间扩大，需要更多乘加。

令 $n$ 为最接近 $x/\ln 2$ 的整数，直接以自然指数为单位记余数 $r=x-n\ln 2$。代回原式得到下列分解和理想余数界。

$$
e^x=e^{n\ln 2+r}=2^n e^r,\qquad
-\tfrac12\ln2\le r\le\tfrac12\ln2.
$$

两种分法都利用了 $e^{a+b}=e^a e^b$。下表把同一个左上角拆开，注意两列的余数单位不同。

| 步骤 | 实载 glibc 常规路径 | RVV 寄存器实现 |
| --- | --- | --- |
| 选最近的刻度 | $k=-46$，刻度为 $\ln 2/32$ | $n=-1$，刻度为 $\ln 2$ |
| 提取尺度 | $2^{-46/32}\approx0.36920654$ | $2^{-1}=0.5$ |
| 局部问题 | $2^{t/32}\approx0.99640555$ | $e^r\approx0.73575890$ |
| 如何求值 | 32 项表、三次、双精度中间量 | 无表、六次、单精度中间量 |
| 单精度输出 | 0.3678794503 | 0.3678794503 |

无表约化来自已有的七次向量实现[^legacy]。本次先固定其多项式检查余数和尺度，再比较降次、求值顺序和域外处理。上表解释设计取舍，没有单独计量查表本身的成本。

## 4. 把九个实参装进向量

先看[算例](../../../../../topic/common/rvv-math/exp/test/src/test_gaussian.cpp)里调用助手的完整循环。`input` 保存按行展开的实参，`candidate` 保存未归一化的指数值。

```cpp
  for (std::size_t i = 0; i < count;) {
    const auto vl = __riscv_vsetvl_e32m2(count - i);
    const auto x = __riscv_vle32_v_f32m2(input.data() + i, vl);
    const auto y = pcl::exp_RVV_f32m2(x, vl);
    __riscv_vse32_v_f32m2(candidate.data() + i, y, vl);
    i += vl;
  }
```

`e32` 表示每项 32 位，`m2` 表示一组用两个向量寄存器。Jupiter 的向量长度为 256 位，一组装得下 $2\times256/32=16$ 个 float。`vsetvl` 告诉后续指令这次实际处理几项。九项全装得下，`vl=9`。`vle32` 从起始地址读九项，`vse32` 按同一顺序存九项。17 项至少分成两批，每次用真正返回的 `vl` 推进。空数组直接跳过循环。

**为什么专门准备一列实参？** 看图 1 的位置 1。它在 `input` 中的地址是首地址加 4 字节。但 PCL 的 `PointCloud::operator()(column, row)` 先按 `row * width + column` 找到完整点。`common/include/pcl/impl/point_types.hpp` 的 `_PointXYZI` 在四个 float 的坐标存储后另放四个 float 的联合体，`intensity` 在第二组开头。实测此构建每点 32 字节，位置 1 的强度在点数组起点后 $1\times32+16=48$ 字节。若从位置 0 的强度连续加载，第二项会落入同一个点的其他存储。实参由坐标直接生成，独立连续存放，写回时再对应到每个点。

## 5. 逐条读寄存器函数

接下来只跟踪位置 0、1、4，分别代表角点、边中点、中心。每条向量指令都对九个有效位置执行，以下三列只是从中摘出三项。函数原文见[寄存器补丁](../../../../../topic/common/rvv-math/exp/patch/v1/rvv_math.hpp.patch)。

### 先记住需要回退的位置

```cpp
  const auto valid = __riscv_vmfle(__riscv_vfabs(x, vl), 88.f, vl);
  auto pending = __riscv_vmnot(valid, vl);
  const auto bounded = __riscv_vfmerge(x, 0.f, pending, vl);
```

`vfabs` 逐项取绝对值，`vmfle` 把“是否不大于 88”写成每项一位的掩码。三个样例都有效，取反后 `pending` 全为假。`vfmerge` 只在真位写入临时的零，原向量 `x` 仍在。暂时换零是为了避免把无穷或 NaN 转为整数。第 6 节会带一批含异常值的输入走完整条回退路径。

### 约化时为何要减两次

函数需要算 $x-n\ln2$。一个 float 存不下精确的 $\ln2$，因此用最靠近它的单精度数 `ln2_hi` 和剩余差值的单精度近似 `ln2_lo` 表示。后者为负，约 $-1.9046543\times10^{-9}$。

```cpp
  constexpr float inv_ln2 = 0x1.715476p+0f;
  constexpr float ln2_hi = 0x1.62e430p-1f;
  constexpr float ln2_lo = -0x1.05c610p-29f;
  const auto n = __riscv_vfcvt_x_f_v_i32m2(__riscv_vfmul(bounded, inv_ln2, vl), vl);
  const auto nf = __riscv_vfcvt_f_x_v_f32m2(n, vl);
  auto r = __riscv_vfnmsub(nf, ln2_hi, bounded, vl);
  r = __riscv_vfnmsub(nf, ln2_lo, r, vl);
```

先乘 $1/\ln2$。`vfcvt_x_f` 按当前舍入模式转成整数，这里要求取最近数、恰好半步时取偶数。`vfcvt_f_x` 把整数再转成 float，供浮点乘减使用。保留的整数 `n` 稍后用于移位。

| 向量中的量 | 位置 0 | 位置 1 | 位置 4 |
| --- | ---: | ---: | ---: |
| `bounded` | −1 | −0.5 | −0 |
| 乘倒数 | −1.442695 | −0.721348 | −0 |
| `n` | −1 | −1 | 0 |
| `r` | −0.30685282 | 0.19314718 | 0 |

两个负实参得到同一个 $n=-1$，却分处 $-\ln2$ 的左右，所以一个余数为负，一个为正。它们可以共用后面的多项式。

`vfnmsub(a,b,c)` 的运算是 $c-ab$，乘和减只舍入一次。拿更容易暴露问题的 $x=72.22758483886719$ 来看，此时 $n=104$。先乘后减会在约 72 的量级舍入，再相减得到约 0.14 的小数。丢掉的低位正好是小数需要的部分。

| 保持 $x,n$ 和两段常数不变 | 算出的 $r$ |
| --- | ---: |
| 高精度计算 $x-n\ln 2$ | 0.140278060633 |
| 普通乘法单独舍入，再相减并补低位 | 0.140274241567 |
| 两次融合乘减 | 0.140278056264 |

前两行相差约 $3.8\times10^{-6}$。即使接下来精确计算 $e^r$，输入已经有偏差。先修正余数才有意义。历史向量实现已经用了两次融合乘减，本次保留这一点。

### 六次多项式怎样求出来

余数接近 0 时，$e^r$ 的展开从 $1+r+r^2/2$ 开始。这三项都能用简单的单精度常数表示。固定它们，既让零输入精确得到 1，又能把其余工作缩减为求四个未知量。

$$
P(r)=1+r+r^2 Q(r),\qquad
Q(r)=\tfrac12+c_3 r+c_4 r^2+c_5 r^3+c_6 r^4.
$$

为什么要控制相对误差？假设暂时忽略最后一次舍入，乘回 $2^n$ 后，绝对误差也会被乘以 $2^n$，相对误差却保持不变。

$$
\frac{|2^n P(r)-2^n e^r|}{2^n e^r}
=\frac{|P(r)-e^r|}{e^r}.
$$

因此可以先在小区间里求系数。理论端点为 $\ln2/2\approx0.34657359$。乘倒数再取整时，靠近半整数的输入可能被分到相邻一段。实际样本中 $|r|$ 达到 0.34657693，拟合时向外留到 0.34659。

[拟合程序](../../../../../topic/common/rvv-math/exp/fit/fit.py)在这个对称区间放 8,193 个点。对于每个 $r_i$，要求 $-E e^{r_i}\le P(r_i)-e^{r_i}\le E e^{r_i}$。对四个系数和 $E$ 而言，这是两条线性不等式。把所有点的约束放在一起，求可行的最小 $E$，就是这里的线性规划。

```python
    basis = np.column_stack([r**i for i in range(3, 7)])
    target = 1e8 * (np.expm1(r) - r - r*r*0.5)
    scale = np.exp(r)
    problem = np.vstack((np.c_[basis, -scale], np.c_[-basis, -scale]))
```

`expm1(r)` 直接计算 $e^r-1$，再减去已固定的两项。把残差放大一亿倍，避免求解容差淹没想分辨的差异，求出后把未知系数缩回原尺度。下表给出最终 float，避免混淆补丁中的 `q` 下标与多项式的次数。

| 补丁 | 在 $P$ 中乘哪一项 | 编译后近似值 | 位模式 |
| --- | --- | ---: | --- |
| `q[0]` | $r^2$ | 0.5 | `3f000000` |
| `q[1]` | $r^3$ | 0.1666653454 | `3e2aaa52` |
| `q[2]` | $r^4$ | 0.04166723788 | `3d2aab44` |
| `q[3]` | $r^5$ | 0.00836747885 | `3c0917c0` |
| `q[4]` | $r^6$ | 0.00138637831 | `3ab5b723` |

### 计算同一个多项式，顺序为什么重要

补丁中 `fill` 将一个系数复制到各有效位置。先从最高次系数开始，每次乘 $r$、加一个系数。这种从内向外的嵌套写法叫 Horner 求值。融合乘加（FMA）把乘法和加法合在一次舍入中。

```cpp
  const auto fill = [vl](float c) { return __riscv_vfmv_v_f_f32m2(c, vl); };
  auto p = fill(q[4]);
  for (int j = 3; j >= 0; --j)
    p = __riscv_vfmadd(p, r, fill(q[j]), vl);
  p = __riscv_vfmacc(r, __riscv_vfmul(r, r, vl), p, vl);
  p = __riscv_vfadd(p, 1.f, vl);
```

`vfmadd(p,r,c)` 算 $pr+c$。在位置 0，`p` 从 0.00138637831 开始，四步依次变为 0.00794206467、0.03923019394、0.15462745726、0.45255213976。此时只是 $Q(r)$。最后两行才把它变成指数近似。注意 `vfmacc(a,b,c)` 的加数在第一个位置，算的是 $a+bc$。

| 操作 | 位置 0 | 位置 1 | 位置 4 |
| --- | ---: | ---: | ---: |
| 四步后 $Q(r)$ | 0.45255214 | 0.53380758 | 0.5 |
| 先合并 $r+r^2Q$ | −0.26424113 | 0.21306132 | 0 |
| 最后加 1 | 0.73575890 | 1.21306133 | 1 |

既然 $1+r+r^2Q=1+r(1+rQ)$，为什么不再做两次普通 Horner 乘加？来看[相邻值回归](../../../../../topic/common/rvv-math/exp/doc/test-command.md#相邻值次序)的前两个输入。两者 $n=0$，都不用缩放，因此可以直接观察末两步。

| 相邻的 $r$ | 舍入后的 $1+rQ$ | 串行六次输出 | 最后加一输出 |
| --- | ---: | ---: | ---: |
| −0.249998971820 | 0.884797275066 | 0.778801620007 | 0.778801560402 |
| −0.249998956919 | 0.884797334671 | 0.778801560402 | 0.778801560402 |

从第一行到第二行，$r$ 增大了一步。两行的 $Q$ 相同，但 $1+rQ$ 向上跳了一格。它还要乘一个负数，结果向下跳了一格。最后加一的次序先得到两个相同的 −0.221198409796，再加 1。两项相等符合非递减要求。这里第二项仍比最近单精度真值小一格，保持顺序与得到最近值是两种不同的要求。

还有一种追求吞吐的写法。分组六次把 $Q$ 拆成 $A=q_0+q_1r$ 与 $B=q_2+r(q_3+q_4r)$，先独立算 $A,B$，再用 $A+r^2B$ 合并。它缩短了连续依赖，但最后仍按 $1+r(1+rQ)$ 计算。[实验报告](report.md)给出三条链的速度和逆序计数。

### 从 0.73575890 回到 0.36787945

单精度正规数由符号、一段八位的指数和 23 位小数构成。构造 $2^n$ 时，符号和小数位都为零，只需将 $n+127$ 放进指数域。左移 23 位就能把整数送到那里。`vreinterpret` 保留整串位，改变解释方式。

```cpp
  const auto bits = __riscv_vsll(__riscv_vadd(n, 127, vl), 23, vl);
  auto scale = __riscv_vreinterpret_v_i32m2_f32m2(bits);
  scale = __riscv_vfmerge(scale, 0x1p-127f, __riscv_vmseq(n, -127, vl), vl);
  auto result = __riscv_vfmul(p, scale, vl);
```

位置 0 和 1 的 $n=-1$，所以 $126\ll23$ 得到 `0x3f000000`，解释为 float 就是 0.5。位置 4 的指数域为 127，得到 1。将上一节最后一行逐项乘 [0.5, 0.5, 1]，回到图 1 中间的 [0.36787945, 0.60653067, 1]。

为什么还要一次 `vfmerge`？代入 $x=-88$，得到 $n=-127$。$n+127=0$，直接移位只会产生零。单精度次正规数的每一格是 $2^{-149}$，所以 $2^{-127}=2^{22}\times2^{-149}$，应设置小数域的第 22 位。`0x1p-127f` 表示这个数，位模式为 `0x00400000`。补回它后，$1.03013718\times2^{-127}$ 舍入为约 $6.0546015\times10^{-39}$。这说明 −88 本身必须返回正值。

## 6. 为什么不能把更小的输入都截到 −88

把 3×3 核的 σ 改成 0.065。边中点与角点的实参约为 −118.3432 和 −236.6864，标准单精度指数都舍入为零。历史截断会把八项都变成上一节的正数。若只检查核的总和，两种结果看起来都是 1，因此算例还检查每个零的位置。

数组实验可以先存储一批结果，随后由 `repair` 读回原输入并单独改写域外项。寄存器接口只有原向量 `x` 和有效长度 `vl`，要在返回前合并完毕。

```cpp
  auto i = __riscv_vfirst(pending, vl);
  while (__builtin_expect(i >= 0, false)) {
    const auto lane = __riscv_vmsof(pending, vl);
    const float value = __riscv_vfmv_f(__riscv_vslidedown(x, i, vl));
    result = __riscv_vfmerge(result, std::exp(value), lane, vl);
    pending = __riscv_vmandn(pending, lane, vl);
    i = __riscv_vfirst(pending, vl);
  }
```

试一批 [−1, −104, NaN]。掩码从左到右对应位置 0、1、2。记 $A$ 为已算好的 0.36787945。两项临时换成了零，所以它们的临时结果都是 1。

| 时刻 | 待处理掩码 | `vfirst` 找到的位置 | 当前结果 |
| --- | --- | ---: | --- |
| 进入循环前 | 0 1 1 | 1 | [A, 1, 1] |
| 恢复 −104 后 | 0 0 1 | 2 | [A, 0, 1] |
| 恢复 NaN 后 | 0 0 0 | −1 | [A, 0, NaN] |

第一次迭代，`vmsof` 只保留第一个真位，得到 [0,1,0]。`vslidedown` 将位置 1 移到最前，`vfmv_f` 取出标量 −104。标准库返回零，`vfmerge` 只改位置 1。`vmandn` 从待处理掩码中清掉这一位。下轮对 NaN 做同样的事。所有位为假时，`vfirst` 返回 −1，循环结束。`__builtin_expect` 提示编译器大多数批次无需进入此循环。它不会跳过真实的异常项。

## 7. 回到分母，检查整个核

运行开头的命令，第一组输出中 `PCL_weight` 与 `candidate_weight` 的第 0 项都是 0.07511360943。第二组应看到 `zeros_lost_by_clamp=8`。第三组改用 5×5、σ=1.3，先猜一下，中心实参仍是 −0，中心权重能否保持不变？

![5×5 高斯核的原始指数差异只在四角，归一化后全部权重改变](img/normalization.svg)

图 2　等号表示两个 float 相同。左图比较 `std_exp` 和 `candidate_exp`，右图比较除以各自总和之后的权重。这里按本次运行数据标记每个位置。

索引 12 是中心。指数值两边都是 1，四角的差异却改变了分母。普通侧用 $1/9.611476898$ 得 0.1040422842，候选用 $1/9.611474991$ 得 0.1040423065。**即使一个位置的指数完全正确，它的归一化结果仍可能改变。** 因此审阅公共数学助手时查逐项误差，决定是否替换调用方时还要查归一化、卷积输出以及任何依赖这些输出的判断。

下一步可用[寄存器验证命令](../../../../../topic/common/rvv-math/exp/doc/run-command.md#验证寄存器接口)复核同序计算和原生用例，或看[报告](report.md)比较速度、误差和使用条件。

## 怎样用数组测寄存器接口

同一批 16 项中只把第 0 项改为 88.5。数组方法在向量写回后扫描这 16 项，只为第 0 项调用标准库。寄存器方法通过 vfirst 提取第 0 项，修正后在寄存器中合并。两条路径都只有一次标量指数调用，检查了多少个位置、是否重新读取数组却不同。

为了保留可解释的对照，原数组继续执行自己的分流。新任务的读写循环从[计时驱动](../../../../../topic/common/rvv-math/exp/perf/src/bench_math.cpp)的 `exp_register` 直接调用 `pcl::exp_RVV_f32m2`，由[构建片段](../../../../../topic/common/rvv-math/exp/perf/mk/bench.mk)直接包含所选 PCL 源码树中的 `common/include/pcl/common/impl/rvv_math.hpp`，要求已有 exp 助手。两个循环的同序标量参考和输入相同。按[对照命令](../../../../../topic/common/rvv-math/exp/doc/run-command.md#对照数组和寄存器)分别测常规列和混合列。

返回位模式相同也不保证状态寄存器相同。[浮点标志暂缓项](deferred/floating-environment.md)用单个输入区分额外下溢和无效操作。

## 参考资料

[^libm]: [glibc 的单精度指数常规路径和特殊值分支](https://sourceware.org/git/?p=glibc.git;a=blob;f=sysdeps/ieee754/flt-32/e_expf.c;hb=0f61d77aef1bcd5977211e87e0496768f5650c0e)
[^table]: [glibc 的 32 项表和缩放后的三次多项式](https://sourceware.org/git/?p=glibc.git;a=blob;f=sysdeps/ieee754/flt-32/e_exp2f_data.c;hb=0f61d77aef1bcd5977211e87e0496768f5650c0e)
[^legacy]: [历史七次实现的约化和重构](../../../../reference/rvv/math/expf-RVV.zh.md)
