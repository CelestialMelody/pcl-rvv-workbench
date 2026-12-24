# FPFH 加权合成：在向量寄存器内累加箱值

PCL 为每个查询点生成三段快速点特征直方图（Fast Point Feature Histogram，FPFH）。其中的 `weightPointSPFHSignature()` 将邻居已有的简化点特征直方图（SPFH）按距离加权，再分段归一化。本例从普通实现和 11/11/11 专用向量实现出发，说明逐邻居向量归约的开销，以及当前已接入 PCL 的按箱块遍历邻居、在寄存器中保留累加结果的做法。[实板结果](report.md) · [实现名称与版本选择](report.md#实现名称与构建选择) · [固定箱数的早期教程](fixed-11-bins/tutorial.md)

## 点对、箱数与加权数据

FPFH 的输入是点云中的坐标和法线。整个特征计算先为需要的参考点构造 SPFH，再用查询点的邻居 SPFH 构造该查询点的 FPFH。加权优化位于第二步。

### 点对如何生成一行 SPFH

`computePointSPFHSignature()` 对一个参考点 $q$ 及它的邻居 $r$ 调用 `computePairFeatures()`，从点对的位置和法线得到四元组。SPFH 对其中三个角度特征分别建立直方图。**箱是某个特征数值范围内划分的一个区间**。例如第二个特征的取值范围为 $[-1,1]$，若设 `nr_bins_f2 = 5`，便划分成 5 个宽度为 0.4 的区间。

```text
特征值:    -1       -0.6       -0.2        0.2        0.6        1
箱下标:    |    0    |    1     |    2      |    3     |    4    |
```

若某个点对产生的第二个特征值为 0.3，它落入第 3 箱。PCL 源码中 `computePointSPFHSignature()` 的对应更新如下（省略另外两组特征的更新）。

```cpp
h_index = static_cast<int> (std::floor (nr_bins_f2 * ((pfh_tuple[1] + 1.0) * 0.5)));
if (h_index < 0)           h_index = 0;
if (h_index >= nr_bins_f2) h_index = nr_bins_f2 - 1;
hist_f2 (row, h_index) += hist_incr;
```

若某点有 4 个有效且等权的邻居，各点对给对应区间的贡献为 25，一种可能的五箱统计为 `[0, 25, 0, 50, 25]`。这就是该点的第二段 SPFH 的一行数据。第一、第三个角度特征分别统计到另外两块矩阵。箱数设置 7/5/9 表示每个点的三段统计分别有 7、5、9 个值，总长度为 21。箱数越小，角度取值的量化区间越宽。一个箱会将该角度特征的所有取值计入同一区间，因此 1/1/1 的有效直方图归一化后通常接近 `[100,100,100]`，对角度分布的区分能力很有限。

### 加权函数处理的已经是特征数据

```text
位置与法线      点对角度特征           每个参考点的 SPFH
(q, r)       → computePairFeatures → 三段直方图矩阵的一行

查询点 p 的邻域                         查询点 p 的 FPFH
(行号, 距离项) → weightPointSPFHSignature → 三段加权归一化结果
```

这里 `weightPointSPFHSignature()` 接收的是已算好的三块 float 直方图矩阵、与查询点邻居对应的矩阵行号和距离项。每次调用为一个查询点合并多个邻居的 SPFH 行，直接用 `1.0f / dists[i]` 作为权重。K 近邻搜索的距离列表通常是平方距离项，这里按传入值取倒数。点对的角度特征计算属于此前的 SPFH 构造。

### 总工作量有多大

`computeFeature()` 按输入的查询点索引遍历，查询成功的每个查询点调用一次加权函数。设输出包含 $N$ 个有效查询点，每次邻域有 $K$ 个条目，三段箱数总和为 $B$，加权阶段处理的 float 箱贡献数量约为 $N\times K\times B$（距离为零的项跳过）。例如 100,000 个查询点、K 搜索 32 个邻居且每次包含一个零距离项、默认总箱数 33，则约需处理 $100000\times31\times33=102300000$ 次箱贡献。这只是说明数量级的例子，实际点数、邻居数量及查询子集由应用设置。因此该函数每次只输出一个描述子，完整点云中的调用次数却可能很大。

## 加权入口接收什么

串行 `computeFeature()` 先生成三块 SPFH 矩阵及点号到矩阵行号的映射。每块矩阵对应一个角度特征的统计，每行存一个可能成为查询邻居的参考点的箱值。查询邻域搜索得到的点号须映射为实际矩阵行号，距离项仍与原邻居顺序对应。源码中的调用如下。

```cpp
for (auto &nn_index : nn_indices)
  nn_index = spfh_hist_lookup[nn_index];

weightPointSPFHSignature (hist_f1_, hist_f2_, hist_f3_,
                          nn_indices, nn_dists, fpfh_histogram_);
```

设三个矩阵各有 $B_1$、$B_2$、$B_3$ 列。加权结果是动态向量 `Eigen::VectorXf`，其长度为 $B_1+B_2+B_3$，三段起点分别为 0、$B_1$、$B_1+B_2$。

| 箱数组合 | 第一段起点 | 第二段起点 | 第三段起点 | 输出长度 |
| --- | ---: | ---: | ---: | ---: |
| 11/11/11 | 0 | 11 | 22 | 33 |
| 7/5/9 | 0 | 7 | 12 | 21 |
| 10/11/12 | 0 | 10 | 21 | 33 |
| 17/33/19 | 0 | 17 | 50 | 69 |

同样有 33 个输出的 10/11/12 配置具有不同的段边界。因此选择加权实现和计算偏移时必须读取各段实际列数。

三块 `Eigen::MatrixXf` 在本次构建中采用列主序存储。如果矩阵有 $R$ 行，行号为 $r$、箱下标为 $b$，这个箱在数据区的下标为 `r + b * R`。同一行的相邻箱相隔 `R * sizeof(float)` 字节，输出向量的箱则连续存放。这一布局决定了输入使用跨步加载，输出使用连续加载或写入。

[工作台估计器](../../../../topic/features/fpfh/test/include/weighting.hpp)的输出点型是 PCL 自带的 `FPFHSignature33`。直接调用 `weightPointSPFHSignature()` 时，结果写入调用者传入的 `Eigen::VectorXf`。例如 17/33/19 会得到 69 个值，三段从下标 0、17、50 开始。这一步没有写入输出点。

完整特征计算随后将动态向量复制到输出点的 `histogram` 数组。`FPFHSignature33` 提供 33 个 float，长段配置需要使用匹配容量的点型，例如 `Histogram<69>`。串行估计器用 `setNrSubdivisions()` 设置箱数。OMP 类另有自身的三项同名成员，构造其 SPFH 矩阵和复制输出时使用这些成员。加权函数读取实际矩阵列数，继承的设置接口及输出容量由调用者核对。[实际调用检查](report.md#完整特征调用)

## 普通加权怎样计算和归一化

设邻居列表位置为 $i$、映射后的行号为 $r_i$，收到的距离项为 $d_i$。距离为零时，该邻居不产生贡献。普通实现先计算 float 权重 $1/d_i$，把每个箱的 float 乘积同时加入 float 输出箱和 double 段和。[实际 PCL 普通成员见加权实现补丁](../../../../topic/features/fpfh/patch/README.md)

```cpp
if (dists[idx] == 0)
  continue;
weight = 1.0f / dists[idx];

for (Eigen::MatrixXf::Index f1_i = 0; f1_i < nr_bins_f1; ++f1_i) {
  val_f1 = hist_f1 (indices[idx], f1_i) * weight;
  sum_f1 += val_f1;
  fpfh_histogram[f1_i] += val_f1;
}
```

第二、第三段采用相同的累加方式，输出位置加上各自的起点。设 `fl32` 表示舍入到 float，$p_{i,s,b}=\operatorname{fl}_{32}(H_s[r_i,b]w_i)$。箱值 $A_{s,b}$ 逐邻居进行 float 累加，段和 $S_s$ 则累加所有舍入后的乘积，使用 double 类型。每段以 double 系数 $100/S_s$ 缩放，段和为零时系数为零。

$$
\begin{aligned}
w_i &= \operatorname{fl}_{32}(1/d_i),\\
A_{s,b}^{(i)} &= \operatorname{fl}_{32}(A_{s,b}^{(i-1)}+p_{i,s,b}),\\
S_s &= \sum_{i:d_i\ne0}\sum_b p_{i,s,b},\\
F_{s,b}&=\operatorname{fl}_{32}(A_{s,b}c_s),\qquad
c_s=\begin{cases}100/S_s,&S_s\ne 0,\\0,&S_s=0.\end{cases}
\end{aligned}
$$

### 手算一个箱和它所属的段

工作台的 `MapsWeightedRowsIntoThreeSegments` 用例取行号 `9、1、4`，距离项为 `4、0、2`。第一段仅有箱 0、5、10 贡献非零，第三段的非零输入只出现在被跳过的行 1。[手算用例](../../../../topic/features/fpfh/test/src/case/test_weighted_bins.cpp)

| 行号 | 距离项 | 第一段箱 0 | 第一段箱 5 | 第一段箱 10 |
| ---: | ---: | ---: | ---: | ---: |
| 9 | 4 | 8 | 12 | 20 |
| 1 | 0 | 5 | 5 | 5 |
| 4 | 2 | 10 | 20 | 30 |

跳过行 1 后，第一段的三个箱累加结果为 7、13、20。段和为 40，系数为 2.5，箱 5 得到 $13\times 2.5=32.5$。第二段和第三段各用自己的段和。第三段有效贡献全为零，因此输出全为零。

## 早期专用实现及其变长改法

### 固定每段 11 箱的融合乘加

最初的 `weightFPFHSignature33RVV()` 规定三个矩阵都为 11 列，通过检查后进入专用循环。邻居在外层，段和箱块在内层。对一个邻居的多个箱，循环跨步读取源箱、连续读取输出向量、进行融合乘加（FMA）并写回。[固定箱数的实现与原实板性能](fixed-11-bins/tutorial.md)

```cpp
const vfloat32m2_t source =
    __riscv_vlse32_v_f32m2(bases[segment] + bin * rows, bin_stride_bytes, vl);
const vfloat32m2_t accumulated =
    __riscv_vle32_v_f32m2(fpfh_histogram.data() + segment * nr_bins + bin, vl);
__riscv_vse32_v_f32m2(fpfh_histogram.data() + segment * nr_bins + bin,
                      __riscv_vfmacc_vf_f32m2(accumulated, weight, source, vl), vl);
```

全部邻居处理后，专用实现从输出 float 箱值重新计算 double 段和，把缩放系数转换成 float 并逐箱乘上系数。

```cpp
double sum = 0.0;
for (Eigen::Index bin = 0; bin < nr_bins; ++bin)
  sum += fpfh_histogram[segment * nr_bins + bin];
const float scale = sum == 0.0 ? 0.0f : static_cast<float>(100.0 / sum);
```

该做法用一次融合乘加和最终段和计算降低了累加成本，但限定了三段列数。7/5/9 等合法不等长输入此前走普通路径。此外，融合乘加的舍入、由已经累加的 float 箱值重求段和、float 缩放系数与普通公式存在三处数值差异。[舍入影响及误差](report.md#正确性结果)

### 按实际列数逐邻居归约

为了同时支持不等长分段及普通公式的浮点行为，变长改法从矩阵列数获得段长和偏移。对每段的当前箱块，将 float 乘积累加到输出箱，并通过 `vfwredosum.vs` 有序拓宽归约至 double 段和。这是本主题的[逐邻居归约补丁](../../../../topic/features/fpfh/patch/v2/fpfh.hpp.patch)。

外层访问每个邻居，以同一个权重更新三个段。

```cpp
for (std::size_t neighbor = 0; neighbor < indices.size(); ++neighbor) {
  if (dists[neighbor] == 0.0f)
    continue;
  const Eigen::Index row = static_cast<Eigen::Index>(indices[neighbor]);
  const float weight = 1.0f / dists[neighbor];
  sum_f1 = accumulateFPFHSegmentRVV(hist_f1, row, weight, output_f1, sum_f1);
  sum_f2 = accumulateFPFHSegmentRVV(hist_f2, row, weight, output_f2, sum_f2);
  sum_f3 = accumulateFPFHSegmentRVV(hist_f3, row, weight, output_f3, sum_f3);
}
```

`accumulateFPFHSegmentRVV()` 在一个箱块内执行以下操作。

```cpp
const vfloat32m2_t source =
    __riscv_vlse32_v_f32m2(histogram.data() + row + bin * rows, stride, vl);
const vfloat32m2_t contribution = __riscv_vfmul_vf_f32m2(source, weight, vl);
const vfloat32m2_t accumulated = __riscv_vle32_v_f32m2(output + bin, vl);
sum = __riscv_vfwredosum_vs_f32m2_f64m1(contribution, sum, vl);
__riscv_vse32_v_f32m2(output + bin,
                      __riscv_vfadd_vv_f32m2(accumulated, contribution, vl), vl);
```

`contribution` 是已经舍入为 float 的乘积。`vfwredosum` 把这些贡献拓宽为 double 并按向量通道顺序加入上一个 double 段和，既保留逐贡献精度，也延续邻居与箱的归约顺序。每次更新都需要重新加载、写出输出向量，每取一个邻居就执行横向归约。

第一次扩展箱数时，入口仍先调用固定箱数专用助手，再对其他配置尝试逐邻居归约的变长助手。三段各一箱还曾单独选择普通回退。随后将原变长循环统一用于所有正箱数组合，用同一计算内核检查既有默认配置的性能。

### 为什么非默认箱数组合仍有收益

本板向量寄存器宽度（VLEN）为 256 位，`e32m2` 的最大通道数为 16。对于 7/5/9、10/11/12 和 11/11/11，三段各自都能装入一个向量块。32 个邻居条目中首项为零距离，31 个有效邻居要进行 $31\times3=93$ 次拓宽有序归约。三段的输出向量也各反复读写 31 次。

32 邻居顺序读取时，统一的逐邻居归约实现与11/11/11 专用分流及通用 C++ 同轮测得的每调用耗时如下。[实板数据和完整范围](report.md#性能结果)

| 箱数组合 | 通用 C++（µs） | 11/11/11 专用分流（µs） | 逐邻居归约（µs） | 11/11/11 专用分流加速比（倍） | 逐邻居归约加速比（倍） |
| --- | ---: | ---: | ---: | ---: | ---: |
| 1/1/1 | 2.513 | 2.511 | 6.277 | 1.001 | 0.400 |
| 1/1/2 | 3.162 | 3.178 | 6.444 | 0.996 | 0.490 |
| 7/5/9 | 13.969 | 13.974 | 6.449 | 1.000 | 2.166 |
| 11/11/11 | 22.714 | 3.567 | 6.398 | 6.368 | 3.553 |

以上加速比均使用同一批次中允许编译器自动向量化的通用 C++ 实现为基线。通用向量循环处理这些组合的成本接近。通用 C++ 的工作量随箱数增加，7/5/9 即使承担频繁归约的开销，仍得到 2.166 倍加速。默认 11/11/11 的原专用实现以同一通用 C++ 为基线达到 6.368 倍，逐邻居归约为 3.553 倍，体现了原专用循环的优化价值及通用循环的改进空间。反汇编确认逐邻居归约路径执行的 `vfmul.vf`、`vfadd.vv`、`vfwredosum.vs` 和输出写回。[复核报告](report.md#性能结果)

## 当前实现：按箱块在寄存器内累加

### 调换循环顺序

加权的 float 输出箱只依赖它自身按邻居顺序的累加。段和需要各箱所有 float 乘积的 double 总和。因此对同一段中的当前箱块，可以让每个通道对应一个箱，遍历全部邻居时将这个箱的累加值和 double 贡献和留在向量寄存器中。整个块完成后写出箱值，再把 double 贡献和横向归约到整段和。

```text
逐邻居归约                     寄存器内逐箱累加
邻居                           段
  段                             箱块
    箱块                           邻居
      读取、累加、归约、写回           跨步读取、向量累加
                                 写出箱块、归约贡献和
```

代码由公开入口统一调用 `weightFPFHSignatureVariableRVV()`。该助手在写出之前核对列主序布局、正列数、相同行数、行号范围及距离数量。通过后按实际箱数调整结果长度，并依次处理三段。[寄存器内累加补丁](../../../../topic/features/fpfh/patch/v3/fpfh.hpp.patch)

```cpp
const Eigen::Index bins_f12 = bins_f1 + bins_f2;
fpfh_histogram.resize(bins_f12 + bins_f3);
weightFPFHSegmentRVV(hist_f1, indices, dists, fpfh_histogram.data());
weightFPFHSegmentRVV(hist_f2, indices, dists, fpfh_histogram.data() + bins_f1);
weightFPFHSegmentRVV(hist_f3, indices, dists, fpfh_histogram.data() + bins_f12);
```

每一段统一使用 `weightFPFHSegmentRVV()`。三段均为单箱、三段各 11 箱、超过一个向量批的长段，均由实际列数直接决定循环边界。

### 两个向量累计量怎样更新

`weightFPFHSegmentRVV()` 先在段内确定当前箱块实际可处理的箱数 `vl`，再初始化等长的 float 和 double 向量。以下是该函数中完成整个段加权的实际循环。

```cpp
vfloat64m1_t sum = __riscv_vfmv_s_f_f64m1(0.0, 1);
for (Eigen::Index bin = 0; bin < bins;) {
  const std::size_t vl =
      __riscv_vsetvl_e32m2(static_cast<std::size_t>(bins - bin));
  vfloat32m2_t accumulated = __riscv_vfmv_v_f_f32m2(0.0f, vl);
  vfloat64m4_t contributions = __riscv_vfmv_v_f_f64m4(0.0, vl);
  for (std::size_t neighbor = 0; neighbor < indices.size(); ++neighbor) {
    if (dists[neighbor] == 0.0f)
      continue;
    const Eigen::Index row = static_cast<Eigen::Index>(indices[neighbor]);
    const float weight = 1.0f / dists[neighbor];
    const vfloat32m2_t source =
        __riscv_vlse32_v_f32m2(histogram.data() + row + bin * rows, stride, vl);
    const vfloat32m2_t contribution = __riscv_vfmul_vf_f32m2(source, weight, vl);
    accumulated = __riscv_vfadd_vv_f32m2(accumulated, contribution, vl);
    contributions = __riscv_vfwadd_wv_f64m4(contributions, contribution, vl);
  }
  __riscv_vse32_v_f32m2(output + bin, accumulated, vl);
  sum = __riscv_vfredosum_vs_f64m4_f64m1(contributions, sum, vl);
  bin += static_cast<Eigen::Index>(vl);
}
```

这里三个向量量具有不同职责。

- `contribution` 是本邻居、当前箱块的 float 乘积。
- `accumulated` 是各箱目前的 float 输出值。`vfadd` 按相同邻居顺序更新各箱，避免把乘法和加法融合导致不同的乘积舍入。
- `contributions` 是各箱的 double 贡献累加值。`vfwadd.wv` 将本次 float 乘积拓宽后加入相应的 double 通道。`e32m2` 和拓宽后的 `e64m4` 通道数相同。

在上面的手算输入中，第一段箱 5 所在通道在遇到行 9 后，两个累计量均变为 3。行 1 被跳过，行 4 加入 10 后均为 13。其他有效通道累计 7 和 20，当前箱块最后一次横向归约把 double 通道加到 `sum`，得到段和 40。实际 float 箱累计与 double 通道累计独立进行，因此 double 段和继续来自每个舍入后的乘积。

若段长为 17 箱，在本次硬件上单批最多 16 箱。一块完成后，`bin += vl` 按实际批长度前进，下一块重新初始化两个累计向量并接续段和。每个箱块都完整遍历邻居，每个箱只写出一次累加结果。空邻域和全部零距离时，零初始化的累计向量同样覆盖所有输出箱。

### 横向归约和输出访存减少了多少

以默认三段各 11 箱、31 个有效邻居为例，各段各占一个向量块。以下只统计加权累加阶段，归一化单列于后。

| 操作 | 固定箱数专用 | 逐邻居归约 | 寄存器内累加 |
| --- | ---: | ---: | ---: |
| 输出向量读取 | 93 次 | 93 次 | 0 次 |
| 输出向量写回 | 93 次 | 93 次 | 3 次 |
| 横向向量归约 | 0 次 | 93 次 | 3 次 |
| 融合乘加 | 93 次 | — | — |
| 各箱 double 通道累加 | — | — | 93 次 |

固定箱数专用实现另在全部邻居处理完毕后读取 33 个 float 输出箱并逐段求和。

原逐邻居方法计算一次权重后更新三段。当前方法为每个段及箱块重新遍历行号和距离项，因此会重新计算权重，但省去了大量输出访存和每邻居的横向归约。实际反汇编中邻居循环包含 `vlse32.v`、`vfmul.vf`、`vfadd.vv`、`vfwadd.wv`，`vse32.v` 与 `vfredosum.vs` 出现在邻居循环之后。用 `make perf-asm TOPIC=features/fpfh` 可复核这一执行结构。

### 完成段内归一化

段和归约完毕后提取第 0 通道的 double 值，只求一次该段的缩放系数，并在该段内逐批处理输出。

```cpp
const double total = __riscv_vfmv_f_s_f64m1_f64(sum);
const double scale = total == 0.0 ? total : 100.0 / total;
for (Eigen::Index bin = 0; bin < bins;) {
  const std::size_t vl =
      __riscv_vsetvl_e32m2(static_cast<std::size_t>(bins - bin));
  const vfloat32m2_t values = __riscv_vle32_v_f32m2(output + bin, vl);
  const vfloat64m4_t wide = __riscv_vfwcvt_f_f_v_f64m4(values, vl);
  const vfloat64m4_t scaled = __riscv_vfmul_vf_f64m4(wide, scale, vl);
  __riscv_vse32_v_f32m2(output + bin,
                        __riscv_vfncvt_f_f_w_f32m2(scaled, vl), vl);
  bin += static_cast<Eigen::Index>(vl);
}
```

本方法的 float 箱累加仍按邻居顺序计算，段和由逐箱 double 贡献汇总后再跨通道归约，因此 double 加法分组与普通公式不同。对有限非负 SPFH 的数值复验检查了集中贡献、宽动态范围及不同箱宽，观测误差见[报告](report.md#正确性结果)。

### 公开入口如何选择实现

统一的公开入口只需尝试通用助手。只要满足正箱数、布局、索引和距离数量等条件，即执行相同的箱块循环。助手在修改输出前拒绝不符合其执行条件的输入，随后由普通实现处理合法的回退输入。

```cpp
#if defined(__RVV10__)
  if (pcl::detail::weightFPFHSignatureVariableRVV(
          hist_f1, hist_f2, hist_f3, indices, dists, fpfh_histogram))
    return;
#endif
  weightPointSPFHSignatureStandard (
      hist_f1, hist_f2, hist_f3, indices, dists, fpfh_histogram);
```

## 如何核对实现

测试和性能程序都直接编译所选的 `pcl/features/impl/fpfh.hpp`。测试通过编译参数 `-include` 读入实现，原生用例与工作台用例共用这一设置。测试允许内联，因而只看到普通成员的本地符号也可能是正常的。`make verify` 核对各测试对象的头依赖，并检查测试程序是否从共享库导入加权函数。

[性能程序](../../../mirror/topic/features/fpfh/perf/src/bench_weighted_spfh.cpp.md)在源码中包含实现头，并保留公开入口的独立调用，便于复核历史测量。可先查 `bench_weighted_spfh.o.d` 中的头文件路径，再用 `make perf-asm` 核对公开分流和实际加权循环。[编译与加载来源检查](../../../env/pcl/compilation.md#编译与加载来源检查)

PCL 原生加权测试通过公开成员检查 7/5/9、10/11/12 的分段边界、单箱与混合窄段、多批尾部、重复和乱序行、零距离、空邻域、预填非零输出及集中贡献的归一化。原生 7/5/9 和四项新用例的逐箱绝对容差为 `1e-5`。工作台直接复用原生测试，另有手算、清零、合法普通回退与助手接受和拒绝契约的检查。独立构建 features 共享库后，原生目标还可验证实际预实例化的公开入口，并通过原有串行与 OMP 特征测试检查完整输出。[测试及复跑入口](../../../../topic/features/fpfh/doc/test-command.md)

```bash
make verify TOPIC=features/fpfh
make verify TOPIC=features/fpfh TOPIC_VERSION=pcl
make perf-check TOPIC=features/fpfh FPFH_CHECK_PROFILE='17 33 19 scattered'
make perf-asm TOPIC=features/fpfh
```

以某个箱值 10、距离输入 3 为例，[数学参考](../../../mirror/topic/features/fpfh/perf/include/weighting_data.hpp.md)直接用双精度计算 `10 / 3` 并累加。[普通浮点参考](../../../mirror/topic/features/fpfh/test/include/weighting.hpp.md)先用单精度算 `1 / 3`，再乘 10 并保存单精度乘积。它按原顺序累加单精度箱值和双精度段和。多个邻居的舍入差异会影响归一化后的箱值，所以性能程序分别报告对两份参考的最大偏差及其位置。

实板程序 `bench_weighted_spfh.cpp` 在计时前构造输入和两份参考，每次计时迭代调用公开加权入口，计时前后都逐箱检查。比较 11/11/11 专用分流、统一向量实现和普通程序时，按轮配对具有相同邻居数、箱数组合及行顺序的样本。它测量的是一次加权调用，完整特征计算的邻域搜索、SPFH 构造与输出点云复制各有自己的成本。[实验与结果](report.md#实验设计)
