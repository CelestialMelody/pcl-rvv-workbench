# 从一对坐标到一批角度：RVV 如何计算 atan2

把一支箭头从原点指向 $(x,y)=(1,2)$。它与正 x 轴的夹角约为 63.435°。程序调用 `atan2(2,1)`，先传纵坐标，再传横坐标。把箭头加长一倍，角度应保持不变。把它翻到左半平面，角度就要变为约 116.565°。

**如何同时求出一批箭头的方向？** 先把每个方向换算成一个绝对值不超过 1 的比值。这样只需在很短的区间上逼近 $\arctan$。把多项式的系数预先算好，运行时用向量乘法和融合乘加同时求出多个小角，最后按每个点原来的位置恢复方向。这三步分别叫做比值约化、多项式求值和象限恢复。

下面沿用同一组输入。先看历史算法怎样把 $63.435^\circ$ 变成容易计算的 $26.565^\circ$，再看小分母与负零为什么会出错，最后看怎样把 17 次多项式分成两组计算。这个方法称为 [Split-17](#同一多项式的两种求值顺序)。对照[实现补丁](../../../../../topic/common/rvv-math/atan2/patch/v1/rvv_math.hpp.patch)逐行读向量实现。

## 先看输入和输出

图像中，亮度沿哪个方向变化最快？[Sobel 算子](../../../../screen/2d/analysis/edge.md#edgedetectedgesobel)在像素周围分别按两组权重计算亮度差，估计水平变化量 x 和竖直变化量 y。两者组成的向量叫梯度。向量的长度表示变化有多强，方向由 `atan2(y,x)` 给出。

PCL 的 [`detectEdgeSobel` 实现](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L47-L81)先做两次卷积得到这两个分量，再将每个像素的方向以弧度写入 `direction`。这里仍逐点调用标准函数。

```cpp
output[i].direction =
    std::atan2((*magnitude_y)[i].intensity, (*magnitude_x)[i].intensity);
```

`edge.h` 建议调用前平滑。卷积给出有符号的横向、纵向变化量，并未将分量除以梯度长度。梯度为零也会进入这里。函数先传 y，再传 x，输出是以正 x 轴为起点的弧度角。对 (2,1) 应得到约 1.107149 rad，交换实参则变成约 0.463648 rad。

本次构建中，PointXYZI 占 32 字节，intensity 在记录内偏移 16。点 1 的强度在字节 48。独立实验使用已经排成两列的 float，点 1 在每列的字节 4。不能把点云首个强度的地址直接当作连续输入。下面的调用示例使用独立的输入列与输出列，适用于启用项目宏的实验构建[^api]。

```cpp
using namespace direction;
const float y[] = {2, 2, -2, -2};
const float x[] = {1, -1, -1, 1};
float angle[4];
auto evaluate = operation(Method::split);
evaluate({y, x}, angle, 4);
```

普通模式选择 `Method::compiler_auto_vec`，进入 `atan2_auto`，每对调用一次单精度标准函数。向量模式选择 `Method::split`，经 `atan2_split` 进入 `batch<Method::split>`。可以把方法选择移到调用循环外。两边都读两列并写一列，结果顺序与输入相同[^kernel]。

## 历史实现的比值约化与象限恢复

### 先求方向与较近坐标轴的夹角

直接算 $y/x$ 会得到 2。若 x 再小一些，这个商可以任意大。历史实现比较两个分量的绝对值。若 $|y|>|x|$，就交换分子和分母。在横纵分量都为正的例子中，这等于改算箭头与竖直方向的夹角。

$$
t=\frac{x}{y}=\frac12,\qquad
\arctan(2)=\frac{\pi}{2}-\arctan(0.5).
$$

历史代码使用带符号的比值。`Clamp-11` 是工作台按这一算法重写的版本。下面是 `batch<Method::clamp>` 中决定分母和商的代码[^history]<sup>,</sup>[^kernel]。

```cpp
V d = __riscv_vmerge(x, y, swap, l);
V safe =
    __riscv_vfsgnj(__riscv_vfmax(__riscv_vfabs(d, l), 1e-20f, l), d, l);
t = __riscv_vfdiv(__riscv_vmerge(y, x, swap, l), safe, l);
t = __riscv_vfmin(__riscv_vfmax(t, -1.f, l), 1.f, l);
```

`vmerge(x,y,swap,l)` 在需要交换的位置取 y，其余位置取 x。本例取 2 作分母，下一次 `vmerge` 取 1 作分子。`vfmax` 把分母的绝对值限制在至少 $10^{-20}$，`vfsgnj` 再复制分母原有的符号。本例分母足够大，因此仍得到 $t=0.5$。最后一行把商限制在 $[-1,1]$。

### 用奇次多项式近似反正切

$\arctan(-t)=-\arctan(t)$，所以只用奇次幂就能让近似函数具有相同的对称性。历史实现使用 Hastings 的六个系数，最高幂为 11。令 $z=t^2$，多项式可以写成

$$
P_{11}(t)=t\bigl(a_1+z(a_3+z(a_5+z(a_7+z(a_9+za_{11}))))\bigr).
$$

从最内层往外算就是 Horner 法。代入 $z=0.25$，第一步算 $a_9+0.25a_{11}$，第二步把刚才的结果乘以 0.25，再加 $a_7$。每一步都可以用一条融合乘加指令（FMA）完成。五次乘加后再乘以 0.5，得到约 0.463646 rad。这里的系数已经存在[冻结表](../../../../../topic/common/rvv-math/atan2/experiment/atan2_coefficients.hpp)的 `hastings` 中，处理每个点时无需重新拟合。

### 还原交换前的角度并确定象限

```cpp
V adj =
    __riscv_vfmerge(fill(-half, l), half, __riscv_vmfge(t, 0.f, l), l);
r = __riscv_vmerge(r, __riscv_vfsub(adj, r, l), swap, l);
V add = __riscv_vfmerge(fill(-pi, l), pi, __riscv_vmfge(y, 0.f, l), l);
r = __riscv_vmerge(r, __riscv_vfadd(r, add, l), __riscv_vmflt(x, 0.f, l),
                   l);
```

本例中 t 为正，`adj` 取 $+\pi/2$。减去小角后，Clamp-11 返回 1.10714996 rad，约 63.43502°。再把 x 改成 −1，商变成 −0.5。此时 `adj` 取 $-\pi/2$，减去负的小角得到约 −1.10715 rad。由于 x 为负、y 为正，最后再加 $\pi$，得到约 2.03444 rad，方向落在第二象限。

### 哪些输入会让这套算法失效

| 输入 $(y,x)$ | 第一步偏差 | 实际后果 |
|---|---|---|
| $(10^{-30},10^{-30})$ | 分母被抬高到 $10^{-20}$ | 商从 1 变成约 $10^{-10}$，45° 变为接近 0° |
| $(-1,+0)$ | 交换后的商为负零，`t >= 0` 仍成立 | 选成 $+\pi/2$，应为 $-\pi/2$ |
| $(-0,-1)$ | `y >= 0` 无法区分正负零 | 返回 $+\pi$，应为 $-\pi$ |

第一行在多项式求值前就改变了比值，后两行在恢复方向时选错分支。即使换成完全准确的 $\arctan$，这三处错误也不会消失。

## 从历史实现到当前实现

先修正比值和象限，再调整精度与执行顺序。图表和源码沿用以下名称，数字表示多项式的最高次数。

| 方法 | 相比上一行改了什么 | 要回答的问题 |
|---|---|---|
| Clamp-11 | 重现历史算法，给分母设置下限 | 哪些输入会出错？ |
| Safe-11 | 保留六个系数，改算非负比值并读取符号位 | 错误来自比值、象限还是系数？ |
| Horner-17 | 用九个系数拟合 17 次多项式，逐项求值 | 能否达到角度误差目标？ |
| Split-17 | 保持九个系数，把求值分成两组再合并 | 能否减少等待上一步结果的时间？ |

以上四种实现都能在 `experiment/atan2.cpp` 中对照。其中只有 Split-17 已作为寄存器函数接入 PCL。下文先从实验代码推导公式，再查补丁怎样直接接收一批向量。时间比较见[短批与大数组](report.md#短批反转影响哪些调用)。

## 让一条除法覆盖所有象限

有限输入先取 $a=|y|$、$b=|x|$。当 $a\le b$ 且 $b>0$ 时，方向与水平轴的夹角为 $\arctan(a/b)$。当 $a>b$ 时，改求方向与竖直轴的夹角 $\arctan(b/a)$。这两种情况可以共用一次除法。

$$
d=\max(a,b),\qquad
t=\begin{cases}
\min(a,b)/d & d>0,\\
0 & d=0.
\end{cases}
$$

因为 $0\le\min(a,b)\le d$，所以 $0\le t\le 1$。双零的商规定为零，最终返回哪一个角由两列原始符号决定。对 $d>0$ 和正的缩放因子 $\lambda$，在实数运算下有

$$
t(\lambda y,\lambda x)
=\frac{\lambda\min(|y|,|x|)}{\lambda\max(|y|,|x|)}
=t(y,x).
$$

这解释了为什么不需要先把梯度归一化。浮点输入缩放时若溢出、下溢或舍入改变了分量比例，这个等式就不保证逐位成立。下面从源码看如何让不同象限的点共用这一组运算。

```cpp
l = __riscv_vsetvl_e32m2(n - i);
V y = __riscv_vle32_v_f32m2(in.y + i, l),
  x = __riscv_vle32_v_f32m2(in.x + i, l);
V a = __riscv_vfabs(y, l), b = __riscv_vfabs(x, l);
auto swap = __riscv_vmfgt(a, b, l);
```

VLEN 为 256 位时，e32m2 最多容纳 2 × 256 / 32 = 16 个 float。上例只有 4 个有效位置。`vle32` 从每列连续读取 4 个元素，`vmfgt` 逐位置比较，四个位置都要交换。若输入有 19 项，本次 QEMU 先处理 16 项，再从两列各偏移 64 字节读取 3 项。循环每次按实际返回的 l 推进。

除法前先做异常检查。`vfclass` 读取绝对值的类别，两列的位标志按位或后，大于 127 表示出现正无穷或 NaN。`vfirst` 找到任一异常时，该批转入标量循环。异常项调用标准函数，有限邻项仍用相同多项式及乘加次序。如果整批一律改用标准函数，同一个有限输入会因为旁边出现 NaN 而改变结果。`Direction.Tails` 会检查这种混合尾批。

```cpp
V d = __riscv_vfmax(a, b, l);
d = __riscv_vfmerge(d, 1.f, __riscv_vmfeq(d, 0.f, l), l);
t = __riscv_vfdiv(__riscv_vfmin(a, b, l), d, l);
```

回到开头的四个象限。四个位置的分母都是 2，分子都是 1，故 t 都为 0.5。`vfmerge` 只在两个分量都为零时用 1 替换分母，让商为 0。对于 (1e−30,1e−30)，新代码保留原分母，商恰好为 1。`Direction.Branch` 将它和 (1,1) 放在相邻位置，要求修正后的输出逐位相同。

## 把八次串行乘加拆成两条链

先看为什么新核是 17 次。令 $z=t^2$，把奇次多项式写成

$$
P_{17}(t)=t\sum_{j=0}^{8}c_j z^j
=t\left[1+zQ_7(z)\right],\qquad c_0=1.
$$

最高次是 $t(t^2)^8=t^{17}$。最外层的 $t$ 使 $P_{17}(0)=0$，固定 $c_0=1$ 则使 $P'_{17}(0)=1$。这两个条件分别控制原点的值和斜率。对 $t>0$，把目标函数除以 $t$，减去 1，再除以 $z$，可得七次多项式需要逼近的函数

$$
f(z)=\frac{\arctan(\sqrt z)/\sqrt z-1}{z},
\qquad 0<z\le 1.
$$

由 $\arctan t=t-t^3/3+O(t^5)$ 可知 $f(0)$ 的连续延拓为 $-1/3$。运行时只计算多项式，不会在零点执行上述除法。

### 八个节点如何决定九个系数

拟合脚本选取映射到 $(0,1)$ 的八个切比雪夫零点。每个点给出一条方程，解出剩余八个系数[^fit]。

$$
z_k=\frac{1+\cos((2k+1)\pi/16)}{2},\qquad k=0,\ldots,7.
$$

$$
Q_7(z)=\sum_{k=0}^{7} f(z_k)
\prod_{\substack{0\le j\le7\\j\ne k}}
\frac{z-z_j}{z_k-z_j}.
$$

代入 $z=z_k$ 时，只有第 $k$ 项的乘积等于 1，其余项都含有一个零因子。脚本中的 `roots` 用 $T_2(x)=2x^2-1$ 的两个逆分支反推三次，得到同一组零点。`residual` 用半角公式计算目标值。

$$
u=\frac{t}{1+\sqrt{1+t^2}},\qquad
\arctan t=2\arctan u,\qquad 0\le u\le\sqrt2-1.
$$

脚本在较短区间上取 110 项交错级数，使用 70 位十进制精度。展开 $Q_7$ 后，常数项成为 $c_1$，最高次系数成为 $c_8$。`make fit` 把计算结果转换为单精度位模式，与冻结表核对。这里使用插值，没有声称求得最小最大误差解。

### 同一多项式的两种求值顺序

先用一个三次多项式看清哪里需要等待。下面两段是示意代码，都计算 $a+bx+cx^2+dx^3$。第一种从最高次项开始，每次乘以 x 再加一个系数，这种写法称为 Horner 法。

```cpp
float p = c + x * d;
p = b + x * p;
p = a + x * p;
```

第二行要读第一行算出的 p，第三行又要读第二行的结果。这三步连成了一条数据依赖链。把偶次项和奇次项分成两组，就可以改变等待关系。

```cpp
float x2 = x * x;
float p1 = a + c * x2;
float p2 = b + d * x2;
float p = p1 + x * p2;
```

平方算好后，p1 和 p2 都只读已有的值，谁也不用等对方。把一条长依赖链分成几组独立计算，简称**拆链**。处理器有机会让两条指令的执行时间重叠，这叫**指令级并行**（instruction-level parallelism，ILP）。一条 RVV 指令同时处理多个像素，两条独立的 RVV 指令又可能重叠执行，两种并行可以同时利用。

这个三次例子还要先算平方，最后合并，最长路径仍有三步。它说明了哪里可以并行。次数更高时，缩短的等待才更有机会抵消额外操作。实际收益还取决于处理器、编译器调度和可用寄存器。

回到这里的 17 次多项式。上面示例的自变量 x 在下面换成 $z=t^2$，对应的平方是 $w=z^2$。

记 $\operatorname{fma}(a,b,c)$ 为对 $ab+c$ 只舍入一次的融合乘加。单链从 $c_8$ 开始，下一步总要等待上一步的结果。

$$
p_8=c_8,\qquad p_j=\operatorname{fma}(p_{j+1},z,c_j)
\quad(j=7,\ldots,0),\qquad P=t\,p_0.
$$

现在将 $z$ 的偶次幂和奇次幂分开，令 $w=z^2$。两组都能独立用 Horner 法求值。

$$
\begin{aligned}
E(w)&=c_0+w(c_2+w(c_4+w(c_6+wc_8))),\\
O(w)&=c_1+w(c_3+w(c_5+wc_7)),\\
P_{17}(t)&=t\left[E(w)+zO(w)\right].
\end{aligned}
$$

展开 $zO(w)$ 就得到 $c_1z+c_3z^3+c_5z^5+c_7z^7$，恰好补齐 $E(w)$ 缺少的四项。实数下两种写法恒等，单精度下中间舍入点不同。代码的 `even` 和 `odd` 分别保存这两个部分。

```cpp
V w = __riscv_vfmul(z, z, l);
V even = fill(interpolated[8], l), odd = fill(interpolated[7], l);
#pragma GCC unroll 4
for (int j = 6; j >= 0; j -= 2)
  even = step(even, w, interpolated[j], l);
#pragma GCC unroll 3
for (int j = 5; j >= 1; j -= 2)
  odd = step(odd, w, interpolated[j], l);
p = __riscv_vfmacc(even, z, odd, l);
```

对 t = 0.5，z = 0.25，w = 0.0625。even 从 c₈ 开始，第一次计算 c₆ + 0.0625 c₈。odd 从 c₇ 开始，第一次计算 c₅ + 0.0625 c₇。这两个操作没有数据依赖。合并后 p 约为 0.927295，乘回 t 约为 0.463648 rad。两条链仍有八次融合乘加，最长的乘加依赖从八级降到五级，代价是多一次平方并改变中间舍入。[实板报告](report.md)给出了同系数下的直接比较。

## 用原始符号恢复方向

令 $r=P_{17}(t)$。先还原到第一象限，再根据 $x$ 的符号选择右半平面或左半平面，最后从 $y$ 复制符号。用 $s_x$ 表示原始 $x$ 的符号位，负数和负零均为 1。

$$
\alpha=\begin{cases}
r & a\le b,\\
\pi/2-r & a>b,
\end{cases}
\qquad
\beta=\begin{cases}
\alpha & s_x=0,\\
\pi-\alpha & s_x=1.
\end{cases}
$$

$$
\widehat{\theta}=\operatorname{copysign}(\beta,y).
$$

当 $(y,x)=(2,-1)$ 时，$a>b$ 且 $s_x=1$，所以 $\widehat{\theta}=\pi-(\pi/2-r)=\pi/2+r$。下面三步分别对应 $\alpha$、$\beta$ 和最终符号。

```cpp
r = __riscv_vmerge(r, __riscv_vfrsub(r, half, l), swap, l);
auto neg = __riscv_vmslt(__riscv_vreinterpret_v_f32m2_i32m2(x), 0, l);
r = __riscv_vmerge(r, __riscv_vfrsub(r, pi, l), neg, l);
r = __riscv_vfsgnj(r, y, l);
```

`vfrsub` 用标量常数减去每个向量元素。第一行让交换过的通道得到 π/2 − P。第二行把原始 x 的位模式解释为有符号整数，连 −0 也能识别。第三行把负 x 所在的点镜像到左半平面。最后一行保留幅值，只复制原始 y 的符号。`vse32` 将 l 个结果按原顺序写出。

| (y,x) | 交换补偿后 | 按 x 镜像后 | 最终弧度 |
|---|---:|---:|---:|
| (2,1) | 1.107149 | 1.107149 | 1.107149 |
| (2,−1) | 1.107149 | 2.034444 | 2.034444 |
| (−2,−1) | 1.107149 | 2.034444 | −2.034444 |
| (−2,1) | 1.107149 | 1.107149 | −1.107149 |

对于 (−1,+0)，商是 0，交换补偿先给出 π/2，再由 y 恢复负号。四种带符号零也可以直接推导。x 为 +0 时，结果是与 y 同号的零。x 为 −0 时，结果是与 y 同号的 π。只用 `y >= 0` 判断会把 −0 当作非负，从而选错负实轴分支。

## 寄存器接口的输入与输出

实验程序的输入是两个数组。实际的向量循环可能已经把 x 和 y 装入寄存器。此时若先写出两列临时数组，再调用数组接口，就要额外存取这些分量。[V1 补丁](../../../../../topic/common/rvv-math/atan2/patch/README.md)把一次求角提取为 `pcl::atan2_RVV_f32m2(y, x, vl)`。它只处理当前批的有效位置，外层循环决定从哪里取数、写到哪里。

补丁在 `common/include/pcl/common/impl/rvv_math.hpp` 的 `pcl` 命名空间内添加这个函数。它与 `pcl::acos_RVV_f32m2` 一样，直接供向量循环调用。名称中的 `f32m2` 表示单精度元素和 LMUL=2 的寄存器组。该头文件已经由 common 模块安装，现有的 `__RVV10__` 条件也能控制新函数是否参与编译。`make verify-patch` 优先读取构建目录中打过补丁的副本。`make verify-pcl` 直接读取 PCL 源码。

### 谁负责加载和写回

下面是[补丁验证用例](../../../../../topic/common/rvv-math/atan2/test/src/case/test_direction.cpp)里 `check_patch_batch` 的循环。它让数组实验和寄存器接口可以使用同一组输入。

```cpp
for (size_t i = 0, vl; i < n; i += vl) {
  vl = __riscv_vsetvl_e32m2(n - i);
  auto y = __riscv_vle32_v_f32m2(in.y + i, vl);
  auto x = __riscv_vle32_v_f32m2(in.x + i, vl);
  auto angle = pcl::atan2_RVV_f32m2(y, x, vl);
  __riscv_vse32_v_f32m2(out + i, angle, vl);
}
```

对开头的四对输入，`vl` 为 4。函数接收两个向量，返回一个弧度向量。它既不分配数组，也不读取点云字段。

### 从输入分量得到比值

以下片段均摘自应用补丁后的 `rvv_math.hpp`。`lo` 和 `hi` 分别表示较小和较大的绝对值。`diagonal` 只标记两个分量同时为无穷的位置。

```cpp
const auto ay = __riscv_vfabs(y, vl);
const auto ax = __riscv_vfabs(x, vl);
const auto swap = __riscv_vmfgt(ay, ax, vl);
const auto lo = __riscv_vfmin(ay, ax, vl);
const auto hi = __riscv_vfmax(ay, ax, vl);

// Preserve small nonzero ratios. Avoid 0/0 at the origin and inf/inf
// on the diagonals. A single infinity gives a zero ratio.
const auto diagonal = __riscv_vmfeq(lo, inf, vl);
auto den = __riscv_vfmerge(hi, 1.f, __riscv_vmfeq(hi, 0.f, vl), vl);
den = __riscv_vfmerge(den, 1.f, diagonal, vl);
const auto t = __riscv_vfdiv(__riscv_vfmerge(lo, 0.f, diagonal, vl), den, vl);
```

对 (2,1)，`lo=1`、`hi=2`，两次选择都保留分母 2。对双零，第一条选择把分母改为 1。若两项都是无穷，则先用 0 除以 1 来避开无穷除以无穷，稍后直接把小角设为 $\pi/4$。仅一个分量无穷时，有限值除以无穷得到零。

### 把两个多项式合并，再恢复方向

```cpp
const auto z = __riscv_vfmul(t, t, vl);
const auto w = __riscv_vfmul(z, z, vl);
const auto fill = [vl](float value) { return __riscv_vfmv_v_f_f32m2(value, vl); };
auto even = fill(c[8]);
auto odd = fill(c[7]);
for (int j = 6; j >= 0; j -= 2)
  even = __riscv_vfmacc(fill(c[j]), w, even, vl);
for (int j = 5; j >= 1; j -= 2)
  odd = __riscv_vfmacc(fill(c[j]), w, odd, vl);
const auto p = __riscv_vfmacc(even, z, odd, vl);
auto r = __riscv_vfmul(t, p, vl);
```

`fill` 将相同系数广播到每个有效位置。`vfmacc` 把后两个操作数的乘积加到第一个操作数上，因此最后一次合并是 $E+zO$。`make fit` 会核对补丁中九个十六进制常量与实验冻结表的单精度位模式。

```cpp
r = __riscv_vfmerge(r, pi / 4, diagonal, vl);
r = __riscv_vmerge(r, __riscv_vfrsub(r, pi / 2, vl), swap, vl);
const auto left = __riscv_vmslt(__riscv_vreinterpret_v_f32m2_i32m2(x), 0, vl);
r = __riscv_vmerge(r, __riscv_vfrsub(r, pi, vl), left, vl);
r = __riscv_vfsgnj(r, y, vl);
```

第一行恢复双无穷的小角，其余四行与前文的象限公式对应。对于 (2,−1)，这里先取 $\pi/2-r$，再取 $\pi-(\pi/2-r)$，最后复制正的 y 符号，得到约 2.034444 rad。

```cpp
const auto classes = __riscv_vor(__riscv_vfclass(x, vl), __riscv_vfclass(y, vl), vl);
const auto nan = __riscv_vmsgtu(classes, 255u, vl);
return __riscv_vfmerge(r, std::numeric_limits<float>::quiet_NaN(), nan, vl);
```

向量最小值或最大值可能在只有一个操作数为 NaN 时选出另一个数，所以补丁还要检查原始 x、y。分类结果的第 8、9 位表示两类 NaN。按位或后大于 255 的位置写回静默 NaN，其他位置保留自己的结果。实验版遇到异常值时整批转为逐项计算，补丁改用向量掩码。二者需要比较输出，性能也需要分别测量。

用[验证补丁](../../../../../topic/common/rvv-math/atan2/doc/run-command.md#验证寄存器接口补丁)检查这些代码。也可以[直接运行 PCL 原生测试](../../../../../topic/common/rvv-math/atan2/doc/run-command.md#直接验证-pcl-源码)。本次接入只增加数学助手，现有算法的调用路径保持原样。

## 为什么相差一步也可能改变结果

[Sobel 算子](#先看输入和输出)在每个像素附近估计亮度的水平和竖直变化，算出亮度变化最快的方向。PCL 的 [Canny 边缘检测](../../../../screen/2d/analysis/edge.md#edgedetectedgecanny)要沿这个方向，比较当前像素与两侧邻居的变化强度。角度只差一个浮点间隔，会换一对邻居吗？

PCL 的 [`discretizeAngles`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L227-L250) 先把弧度换成度，再按区间归入 0、45、90、135 四类。这种把连续数值按区间归类的做法称为**分箱**。3° 和 21° 都归入 0，后续都比较左右两个像素。48° 归入 45，改为比较左上和右下两个像素。[按方向选择邻居的代码](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/2d/include/pcl/2d/impl/edge.hpp#L272-L303)

以仿真器 QEMU 上的[一对测试分量](../../../../../topic/common/rvv-math/atan2/test/src/case/test_direction.cpp) `(y,x) = (0.41421357f, 1.f)` 为例，标准函数返回 0.392699093 rad，分组求值的 [Split-17](#同一多项式的两种求值顺序) 返回 0.392699122 rad。两数在 float 上相邻，乘以 57.29578f 后分别为 22.5° 和 22.5000019°。前者恰好等于 22.5°，归入 0。后者刚超过 22.5°，归入 45。相差 45 的是类别标签，原始角度只相差约 0.000002°。

因此应分开核对返回分支、角度误差和下游类别。需要连续角度时按弧度预算验收。只消费离散方向时，可以优先研究向量主路径加临界位置复算。若还要逐位保留完整角度列，单独保护类别无法满足这一条件。

## 只复算可能跨界的元素

当后续只消费类别时，可以让整批先走 Split-17，再用掩码标记靠近分界线的少数项。例如 10°、22.5000019°、60°、90° 中，只有第二项接近 22.5° 这条边界。调用方可以只对这一项用原始分量复算。通用核并不知道这些边界，详见[临界筛查的公式、限制和重开条件](deferred/boundary-check.md)。

## 从测试回查每一步

用[单项命令](../../../../../topic/common/rvv-math/atan2/doc/test-command.md)先跑 Branch、Range 和 Tails，再查 Grid 的最大误差、与舍入参考值相隔的单精度浮点间隔数（ULP）和系数指纹。对涉及阈值的入口，还应以目标机器上的普通实现逐点对照。

## 怎样用数组测寄存器接口

同一组 16 对输入里，把第 0 对的 y 改成正无穷，其余 15 对保持有限。独立数组 Split-17 检测到非有限值后会对整批执行标量循环。第 0 对调用标准库，其他 15 对仍用同序标量近似。寄存器实现则在向量内部处理这个位置。两种做法能得到相同的角度，却可能有很不同的时间。

为了保留可解释的对照，原数组继续执行自己的分流。新任务的读写循环从[计时驱动](../../../../../topic/common/rvv-math/atan2/perf/src/bench_math.cpp)的 `atan2_register` 直接调用 `pcl::atan2_RVV_f32m2`，由[构建片段](../../../../../topic/common/rvv-math/atan2/perf/mk/bench.mk)选择头文件。直接包含所选 PCL 源码树中的 `common/include/pcl/common/impl/rvv_math.hpp`，要求已有 atan2 助手。 两个循环的同序标量参考和输入相同。按[对照命令](../../../../../topic/common/rvv-math/atan2/doc/run-command.md#对照数组和寄存器)分别测常规列和混合列。

返回位模式相同也不保证状态寄存器相同。[浮点标志暂缓项](deferred/floating-environment.md)用单个输入区分额外下溢和无效操作。

## 参考资料

[^api]: [输入列、方法表和调用签名](../../../../../topic/common/rvv-math/atan2/experiment/atan2.hpp)
[^kernel]: [数组入口、标量与向量实现](../../../../../topic/common/rvv-math/atan2/experiment/atan2.cpp)
[^history]: [历史比值约化与象限重构](../../../../reference/rvv/math/atan2-RVV.zh.md)
[^fit]: [系数生成与校验](../../../../../topic/common/rvv-math/atan2/fit/fit.py)
