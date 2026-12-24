# 三段各 11 箱的 FPFH 专用向量加权

- 要描述点周围的形状，点云处理库 PCL 先为邻近的点准备简化点特征直方图（SPFH）。每个区间叫一个**箱**，它的箱值表示这一数值区间内的几何统计。本文讲第二步。用邻居的箱值和距离，给当前要描述的点算出 33 个新箱值，得到快速点特征直方图（FPFH）。普通循环一次处理一个箱，RISC‑V 向量扩展（RVV）可以同时更新多个箱。下面跟着三条邻居记录，算出为什么输出下标 5 等于 32.5。[^fpfh-overview]。[运行手算用例](../../../../../topic/features/fpfh/doc/test-command.md#按行为筛选)

本文解释历史专用加权。当前实现的循环重排和任意箱数支持见[统一加权教程](../tutorial.md)。

## 生产入口接收矩阵行号

- `features/include/pcl/features/impl/fpfh.hpp` 中的 `computeFeature()` 先生成三组 SPFH 矩阵。一组矩阵代表一种几何统计，每行存一个点在这一组的 11 个箱值。邻居搜索返回的是点号，`computeSPFHSignatures()` 还准备了一张表，把点号映射到实际存放数据的矩阵行。下面是找到邻居后查行并调用加权函数的代码。[候选补丁](../../../../../topic/features/fpfh/patch/README.md)

```cpp
for (auto &nn_index : nn_indices)
  nn_index = spfh_hist_lookup[nn_index];

// Compute the FPFH signature (i.e. compute a weighted combination of local SPFH signatures) ...
weightPointSPFHSignature (hist_f1_, hist_f2_, hist_f3_, nn_indices, nn_dists, fpfh_histogram_);
```

- `nn_indices` 原来保存搜索返回的点号，赋值后保存 `spfh_hist_lookup` 查出的矩阵行号。距离 `nn_dists` 仍保持同一顺序。传到加权函数后，这两份数据分别叫 `indices` 和 `dists`。结果写到 `fpfh_histogram_`，随后由 `computeFeature()` 复制到输出点。
- 工作台的测试入口 `fpfh::Estimator` 使用 `PointNormal`（保存位置和法线的点）与 `FPFHSignature33`（保存 33 个箱值的输出）。用例直接提供已转换的行号，可以单独核对加权结果。[^topic-make]<sup>,</sup>[^weighting]。
- 本文的专用函数处理三段各 11 箱的默认配置，对其他合法箱数交给普通加权。完整特征输出点须容纳实际箱数。[当前统一加权教程](../tutorial.md)

## 先按距离加权，再按段归一化

- 设 $i$ 是邻居列表中的位置，$r_i=\texttt{indices[i]}$ 是该邻居的矩阵行号，$d_i=\texttt{dists[i]}$ 是相应的距离项。对第 $s$ 组中下标为 $b$ 的箱，从矩阵 $H_s$ 查出值，再乘权重 $1/d_i$。分母为 0 时，整条邻居记录跳过。下式的 $A_{s,b}$ 是箱的累加值，$S_s$ 是一整组箱的累加值之和。若 $S_s\ne0$，最后把组内每个箱乘以 $100/S_s$，即把组内总和缩放到 100。组内全零就输出零。[^weighting]。

$$
A_{s,b}=\sum_{i:\,d_i\ne0}\frac{H_s[r_i,b]}{d_i},\qquad S_s=\sum_b A_{s,b}.
$$

- 用例 `MapsWeightedRowsIntoThreeSegments` 构造三块 12 行、11 列的矩阵。它把要传给 `indices` 和 `dists` 的两个列表分别命名为 `rows` 和 `distances`，按同一位置配对。以下是两份输入。[^case]。

```cpp
const pcl::Indices rows = {9, 1, 4};
const std::vector<float> distances = {4.0f, 0.0f, 2.0f};
```

| 矩阵行号 | 距离项 | 第一组下标 0、5、10 的值 | 第二组非零箱 |
| --- | ---: | --- | --- |
| 9 | 4 | 8、12、20 | 箱 9 为 8 |
| 1 | 0 | 5、5、5 | 11 个箱都为 7 |
| 4 | 2 | 10、20、30 | 箱 1 为 12 |

- 行 9 和行 4 在第一组的其他箱都为零。第三组只在行 1 填入非零值，所以跳过行 1 后，第三组的每个箱都是零。[^case]。

- `fpfh.hpp` 的 `weightPointSPFHSignatureStandard()` 按三段实际列数清零输出。下面节选邻居循环，显示零距离判断和第一段的累加。

```cpp
if (dists[idx] == 0)
  continue;

// Standard weighting function used
weight = 1.0f / dists[idx];

// Weight the SPFH of the query point with the SPFH of its neighbors
for (Eigen::MatrixXf::Index f1_i = 0; f1_i < nr_bins_f1; ++f1_i)
{
  val_f1 = hist_f1 (indices[idx], f1_i) * weight;
  sum_f1 += val_f1;
  fpfh_histogram[f1_i] += val_f1;
}
```

- `idx` 对应 $i$，`f1_i` 是第一组的箱下标 $b$。取行 9 时，`weight` 为 $1/4$，箱 5 的贡献 `val_f1` 为 $12/4=3$。它同时累加到 `fpfh_histogram[5]` 和整组的和 `sum_f1`。行 1 虽然含有非零值，`continue` 会在算权重之前跳过它。行 4 的箱 5 再加 $20/2=10$，所以 $A_{1,5}=13$。
- 第一段的箱 0、5、10 累加后为 `[7, 13, 20]`。段和 40 使 `100 / sum_f1` 等于 2.5，随后缩放得到 `[17.5, 32.5, 50]`。第二段从输出下标 11 开始，箱 1 和箱 9 分别写到下标 12 和 20，归一化后为 75 和 25。第三段的有效邻居贡献均为零。

## RVV 按向量块加权累加

- 以下是固定箱数实现的公开分流。启用 RVV 编译开关 `__RVV10__` 时，`weightPointSPFHSignature()` 先试 `weightFPFHSignature33RVV()`，也就是专门处理三段各 11 箱的向量函数。下面的 `if` 检查向量函数是否已经算完。

```cpp
#if defined(__RVV10__)
  if (pcl::detail::weightFPFHSignature33RVV(
          hist_f1, hist_f2, hist_f3, indices, dists, fpfh_histogram))
    return;
#endif
  weightPointSPFHSignatureStandard (
      hist_f1, hist_f2, hist_f3, indices, dists, fpfh_histogram);
```

- 本例三块矩阵同为 12 行、11 列，列表中的三个行号都有效，也各有一个距离项，向量函数能完成计算并返回 `true`。三组采用 7、5、9 箱同样是合法输入。固定箱数助手返回 `false` 后由普通实现算出 21 个箱值。直接调用助手的测试还会传入越界行号，检查返回 `false` 之前是否保留了原输出。[^guard]。
- 同一邻居的各个箱共用一个权重，箱与箱的累加彼此独立，可以一个箱占一个向量位置（通道）。第一组的行 9 对应 `bases[0] = hist_f1.data() + 9`。矩阵按列存，同一列是各行同一个箱的值。同一行的相邻箱跨到下一列，相隔 12 个 `float`，即 48 字节。输出的箱连续存放，可连续读写。
- 在下面的向量函数里，`rows` 是矩阵总行数 12。前面手算用例里的同名 `rows` 是行号列表。`segment=0` 指第一组，`bin` 指当前这一块的起始箱下标，`vl` 是这一块实际处理的箱数。`bin_stride_bytes` 是相邻箱的 48 字节间隔。

```cpp
for (Eigen::Index bin = 0; bin < nr_bins;) {
  const std::size_t vl =
      __riscv_vsetvl_e32m2(static_cast<std::size_t>(nr_bins - bin));
  const vfloat32m2_t source =
      __riscv_vlse32_v_f32m2(bases[segment] + bin * rows, bin_stride_bytes, vl);
  const vfloat32m2_t accumulated =
      __riscv_vle32_v_f32m2(fpfh_histogram.data() + segment * nr_bins + bin, vl);
  __riscv_vse32_v_f32m2(fpfh_histogram.data() + segment * nr_bins + bin,
                        __riscv_vfmacc_vf_f32m2(accumulated, weight, source, vl),
                        vl);
  bin += static_cast<Eigen::Index>(vl);
}
```

- 当 `segment=0`、`bin=0` 且通道 5 处于活动状态时，`vlse32` 从输入下标 `9 + 5 × 12 = 69` 取出箱值 12。`vle32` 读取连续输出中的下标 5，`vfmacc` 把 `12 × 1/4` 加到当前值，`vse32` 将结果 3 写回该输出位置。
- `e32m2` 表示 32 位元素、两倍寄存器组。256 位向量寄存器可在一块中容纳本段的 11 个箱。128 位时一块最多 8 个箱。如果第一块取到 8 个，`bin += vl` 将下一块起点推进到箱 8，再处理箱 8、9、10。
- 三组累加结束后，向量函数把当前组已经写出的箱值加起来，得到公式中的 $S_s$。下列代码求出缩放系数 `scale`，随后用 `vfmul` 把它乘到该组的每个箱。

```cpp
double sum = 0.0;
for (Eigen::Index bin = 0; bin < nr_bins; ++bin)
  sum += fpfh_histogram[segment * nr_bins + bin];

const float scale = sum == 0.0 ? 0.0f : static_cast<float>(100.0 / sum);
```

- 此时第一段箱 5 仍是 13，段和仍为 40，乘 2.5 后得到 32.5。第三段和为 0，`scale` 取 0。普通实现一边累加箱值，一边用 double 汇总 float 乘积。专用 RVV 使用融合乘加，从累加后的 float 箱求 double 段和，再用 float 缩放系数。[当前数值对照](../report.md#正确性结果)说明这些舍入步骤的影响。

## 从箱值核对到实板统计

**手算值进入断言**

- `test_weighted_bins.cpp` 按手算结果填入五个非零箱，其他箱保持为零。下面是 `MapsWeightedRowsIntoThreeSegments` 的调用与断言[^case]。

```cpp
Eigen::VectorXf expected = Eigen::VectorXf::Zero(33);
expected[0] = 17.5f;
expected[5] = 32.5f;
expected[10] = 50.0f;
expected[12] = 75.0f;
expected[20] = 25.0f;

fpfh::Estimator estimator;
Eigen::VectorXf output = Eigen::VectorXf::Constant(1, -7.0f);
estimator.weightPointSPFHSignature(first, second, third, rows, distances, output);
ASSERT_EQ(output.size(), expected.size());
for (Eigen::Index bin = 0; bin < expected.size(); ++bin)
  EXPECT_NEAR(output[bin], expected[bin], 2e-4f) << "bin=" << bin;
```

- 输出开始只有一个 `-7`，这样可以看出函数是否真的写出了结果。`ASSERT_EQ` 先核对输出长度变成 33。`EXPECT_NEAR` 再要求每个箱与手算值的绝对差至多为 `2e-4`。若第二组起点错移一箱，下标 12 的预期值 75 就对不上。[^topic-make]。[其他输入与各自的预期结果](../../../../../topic/features/fpfh/doc/test-command.md#用例来源与计数)

**一次计时迭代对应一次调用**

- `bench_weighted_spfh.cpp` 的 `measure()` 先准备合成矩阵，同时计算双精度数学参考和独立的普通浮点公式参考。下面的 `checked_error()` 在计时前后逐箱核对这两份结果。[^data]<sup>,</sup>[^bench]。

```cpp
const auto invoke = [&] {
  estimator.weightPointSPFHSignature(input.histograms[0], input.histograms[1], input.histograms[2],
                                     input.rows, input.distances, output);
};

invoke();
const auto before = fpfh::checked_error(output, expected, fpfh::bin_tolerance);
const auto before_standard = fpfh::checked_error(output, expected_standard, standard_tolerance);
for (std::size_t i = 0; i < warmup; ++i)
  invoke();
// 包括生产入口内的校验、清零、加权和归一化。数据生成和检查在区间外。
const auto elapsed = timer.elapsed_ns(iterations, invoke);
const auto after = fpfh::checked_error(output, expected, fpfh::bin_tolerance);
const auto after_standard = fpfh::checked_error(output, expected_standard, standard_tolerance);
```

- `elapsed_ns(iterations, invoke)` 包围重复调用，计入入口分流、清零、加权和归一化。输入生成、预热和结果检查在计时区间外。完整 FPFH 的邻居搜索、SPFH 矩阵生成和点云写出由外层调用完成[^timer]。
- 选择 `TOPIC_VERSION=v1`，`make perf-check` 用 QEMU 模拟 RISC‑V 环境，核对两种构建的输出。机器指令检查还确认性能程序实际调用了加权入口。`make board-benchmark` 在实板测时间，主机把同一邻居条目数、同一轮的普通与 RVV 耗时配成一组相除。先核对输出，再比较运行时间。[^binary]。[实板与离线命令](../../../../../topic/features/fpfh/doc/run-command.md#板卡测量与报告) · [实测结果](report.md)

## 参考资料

[^fpfh-overview]: [PCL 中 FPFH 与 SPFH 的计算关系](https://pointclouds.org/documentation/tutorials/fpfh_estimation.html)
[^topic-make]: [PCL 头文件顺序、源码用例和构建模式](../../../../../topic/features/fpfh/Makefile)
[^weighting]: [工作台点型和普通浮点参考](../../../../../topic/features/fpfh/test/include/weighting.hpp)
[^case]: [三条邻居记录与逐箱断言](../../../../../topic/features/fpfh/test/src/case/test_weighted_bins.cpp)
[^guard]: [直接调用向量函数并核对输出是否保留](../../../../../topic/features/fpfh/test/src/case/test_rvv_guard.cpp)
[^data]: [合成输入与双精度参考值](../../../../../topic/features/fpfh/perf/include/weighting_data.hpp)
[^bench]: [公开调用、计时起止和样本字段](../../../../../topic/features/fpfh/perf/src/bench_weighted_spfh.cpp)
[^binary]: [加权入口符号和显式 RVV 指令检查](../../../../../topic/features/fpfh/perf/util/inspect_binary.py)
[^timer]: [目标硬件计时器](../../../../../util/lib/cpp/perf/timer.hpp)
