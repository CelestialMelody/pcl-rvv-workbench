# 从逐点选点推导 RVV 的保序写回

本文带读默认 V3。[三个选点版本](../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/README.md)中，V1 从平面偏移量 d 开始累加，即使整批命中也压缩下标和残差，V2 检查并复算异常点，V3 在单位方向约定下直接计算。三版的向量循环共用当前的锐角拟合函数。下文的整批命中优化属于默认实现。

## 问题与手算

`selectWithinDistance()` 接收平面系数、阈值和模型保存的索引序列。RANSAC 用计数选出平面后调用它，取得该平面的内点。每个内点写出一对值，即输入索引和混合残差。同一个索引可以出现多次，输出顺序跟随输入的出现顺序。模型以后会从保存的残差计算方差。[^ransac]<sup>,</sup>[^variance]。

设点的位置为 $\mathbf p_i$，单位点法线为 $\mathbf n_i$，单位平面方向为 $\mathbf n_p=(a,b,c)$，平面偏移为 $d$。几何项 $g_i$ 是点到平面的垂直距离。角度项 $\theta_i$ 用弧度表示，取绝对点积后，平行和反平行的法线都得到零锐角。曲率 $\kappa_i$ 调节基础法线权重 $w_0$。对有限单位方向，四步计算可以写成下式。[^model]<sup>,</sup>[^ordinary]。

$$
\begin{aligned}
g_i &= \left|\mathbf n_p\cdot\mathbf p_i+d\right|, \\
\theta_i &= \arccos\!\left(\min\{1,\left|\mathbf n_p\cdot\mathbf n_i\right|\}\right), \\
w_i &= w_0(1-\kappa_i), \\
D_i &= \left|w_i\theta_i+(1-w_i)g_i\right|.
\end{aligned}
$$

代入 `OrderedResidualsAcrossChunks` 的一段 `{48, 17, 2, 33}`。平面为 $z=0.25$，所以 $g_i=|z_i-0.25|$。基础法线权重 $w_0=0.25$，阈值 $T=0.2$。[^ordered]。

| 输入索引 | `g` | `θ` | `w` | 普通 `D` | `D < 0.2` |
| ---: | ---: | ---: | ---: | ---: | :---: |
| 48 | `0.5` | `0` | `0.25` | `0.375` | 否 |
| 17 | `0.125` | `0` | `0.25` | `0.09375` | 是 |
| 2 | `0.5` | `0` | `0.25` | `0.375` | 否 |
| 33 | `0` | `π/2` | `0.0625` | `π/32` | 是 |

![点 17 的垂直距离和反向法线，以及点 33 的正交法线](img/normal-plane-residual.svg)

点 17 的锐角为零，$D_{17}=(1-0.25)\times0.125=0.09375$。点 33 在平面上，曲率为 $0.75$，所以 $D_{33}=(0.25\times0.25)\times(\pi/2)=\pi/32$。普通循环依次追加 `{17, 33}` 及 `{0.09375, π/32}`。[^ordered]。

## 从逐点追加到分批压缩

每一项的残差只依赖它自己的坐标、法线、曲率和共享的平面参数，所以四项可以并行计算。写入位置则依赖前面已经选中多少项。设段内第 $j$ 个输入索引为 $i_j$，它的入选位是 $m_j$。当 $m_j=1$ 时，前面通过的项数 $r_j$ 就是它在压缩结果中的段内位置。

$$
m_j=\mathbf{1}\{D_{i_j}<T\},\qquad r_j=\sum_{k<j}m_k,\qquad N_{\mathrm{hit}}=\sum_j m_j.
$$

上表得到掩码 `{0, 1, 0, 1}`，点 17 和 33 的段内写入位置分别为 0 和 1。索引及残差各用同一个掩码压缩，存到 `written + r_j`。公式描述的是压缩后的位置，源码由 `vcompress` 完成落位，由 `vcpop` 得到本段命中数 `packed`。[^rvv]。

## 输入约定与归一化

选点是一次独立调用。上游法线平面模型的 SSE4.1 和 AVX2 分支只加速计数，选点仍逐点调用 `getAngle3D()`。当前 RVV 选点另有向量循环，直接使用单位方向，按序写出命中下标和残差。[^ordinary]<sup>,</sup>[^kernel]。[计数主循环与尾段](deferred/input-domain-recheck.md#计数主循环与尾段)

- **平面方向。** PCL 的模型文档要求 $(a,b,c)$ 表示单位方向。RANSAC 从采样点生成系数时会把叉积除以长度。手工传入同一平面的缩放系数时，要把四个系数都除以前三项的长度，保持原来的平面位置。[^model]<sup>,</sup>[^plane-fit]。
- **点法线。** 法线估计一般在上游从协方差求单位方向。`FeatureFromNormals` 也明确采用单位点法线惯例。法线平面模型继承的 `setInputNormals()` 只接收与点云对应的法线云，源码直接保存指针。普通选点在调用 `getAngle3D()` 时临时对两个方向做归一化，因此能按方向比较 `(1,0,1)` 这类有限、非零的非单位法线。[^normal-estimation]<sup>,</sup>[^feature-normals]<sup>,</sup>[^sac-normals]<sup>,</sup>[^angle-source]。
- **曲率和坐标。** 法线估计的曲率来自最小特征值与特征值之和的比。平面模型的文档规定基础法线权重的范围为 `[0,1]`。普通路径直接代入曲率并用 `double` 加权，几何点积本身仍由 `float` 运算得到。RVV 路径直接读取曲率，按单精度计算加权残差。[^normal-estimation]<sup>,</sup>[^sac-normals]<sup>,</sup>[^ordinary]。

上游归一化是先计算 $\mathbf n/\|\mathbf n\|$，再把得到的法线交给下游。选点和计数的 RVV 路径都直接使用输入分量求角。对于已经单位化的点法线，这是所需的点积。手工传入非单位法线时，直接求值得到的角度可能与普通路径不同。逐点复算和向量归一化的取舍留作独立对照。[^kernel]<sup>,</sup>[^count]。[逐点复算与向量归一化](deferred/input-domain-recheck.md)

## 进入向量循环

公开入口位于 `impl/sac_model_normal_plane.hpp`。检查法线云和模型后，入口把平面前三个系数放入 `coeff`，第四个系数单独作为偏移。下面的分流先尝试 RVV，输出索引与输入索引为同一个向量时保留普通入口的清空行为。RVV 入口再核对字段布局、索引偏移范围以及偏移、阈值和权重的取值。[^kernel]。

```cpp
if (&inliers != indices_.get() &&
    selectWithinDistanceRVV (coeff, model_coefficients[3], threshold, inliers))
  return;
```

- `selectWithinDistanceRVV()` 在编译期选取布局相符的内核。内核先检查本次调用的偏移和参数范围，失败就提前返回。通过后，给内点索引和残差两个向量各准备 `indices.size()` 个可写元素。这是选点全通过时的上限。`i` 记录已经读过的输入数，`written` 记录已经留下的内点数。[^kernel]。[入口分流的写法](../../../../../.agents/skills/pcl-workbench-implementation/SKILL.md#在原入口分流)

## 用一次索引加载取齐字段

每轮的 `vl` 是当前能处理的元素数。`index` 保留输入顺序，用同一向量分别算出点云记录和法线云记录的字节偏移。例中的第二个元素 `17` 同时取到它的 `z = 0.375`、反向法线和曲率。[^kernel]。

```cpp
const std::size_t vl = __riscv_vsetvl_e32m2(indices.size() - i);
const auto* source_indices = indices.data() + i;
const auto index = __riscv_vle32_v_u32m2(
    reinterpret_cast<const std::uint32_t*>(source_indices), vl);
const auto point_offsets = pcl::rvv::byte_offsets_u32m2<PointT>(index, vl);
```

`PointXYZI` 中相邻的 `x/y/z` 通过一次分段索引加载读出。法线云使用相同的点号，各记录的字节偏移按 `sizeof(PointNT)` 重新计算。选点和计数把三项偏移交给[公共加载助手](../../../common/rvv-point-kernel/tutorial.md#索引加载的字节偏移)，由它在编译期选择读法。相邻的三个分量由一条分段指令取得，有间隔时按字段读取，曲率单独加载。[^kernel]<sup>,</sup>[^count]。[完整调用的取数对照](../../../common/rvv-point-kernel/report.md#在法线平面调用中复核)

```cpp
using NormalLayout = pcl::rvv::NormalFields<PointNT>;
vfloat32m2_t nx, ny, nz;
pcl::rvv_load::indexed_load3_f32m2<
    PointNT, NormalLayout::offsets[0], NormalLayout::offsets[1], NormalLayout::offsets[2]>(
    normal_base, normal_offsets, vl, nx, ny, nz);
```

`distRVV_f32m2()` 用已加载的 XYZ、`coeff` 和 `offset` 计算 `g`。下面的锐角调用将同一组三个系数与读取的点法线配对。索引 `17` 的反向法线经绝对点积得到零锐角。[^kernel]。

```cpp
const auto angle = pcl::getAcuteAngle3DRVV_f32m2(
    nx, ny, nz,
    __riscv_vfmv_v_f_f32m2(coeff[0], vl), __riscv_vfmv_v_f_f32m2(coeff[1], vl),
    __riscv_vfmv_v_f_f32m2(coeff[2], vl), vl);
```

这里广播的是平面的三个固定系数，点法线在调用之前已经装入向量。直接传三个标量也能得到同一组点积，当前保留广播的依据见[选点实测](report.md#法线读取方式的选择)和[两个锐角重载](../../../common/rvv-math/acos/tutorial.md#两个方向怎样传给锐角函数)。

## 让比较决定掩码

`curvature`、`angle` 和 `euclidean` 分别是公式里的 $\kappa_i$、$\theta_i$ 和 $g_i$。向量循环先求 `weight`，再用一次融合乘加合并几何项和角度项。取绝对值的 `abs_distance` 对应 $D_i$，`selected` 对应 $m_j$。例中得到 `{0, 1, 0, 1}`。[^kernel]。

```cpp
const auto weight = __riscv_vfmul_vf_f32m2(
    __riscv_vfrsub_vf_f32m2(curvature, 1.0f, vl), weight_scale, vl);
const auto distance = __riscv_vfmacc_vv_f32m2(
    __riscv_vfmul_vv_f32m2(weight, angle, vl),
    __riscv_vfrsub_vf_f32m2(weight, 1.0f, vl), euclidean, vl);
const auto abs_distance = __riscv_vfsgnjx_vv_f32m2(distance, distance, vl);
// float 窄化、融合乘加和锐角近似可改变阈值附近的归属。
const auto selected = __riscv_vmflt_vf_f32m2_b16(abs_distance, float_threshold, vl);
```

公共锐角函数保留 NaN。某项残差为 NaN 时，`vmflt` 为它写入 0。有限残差接近阈值时也使用这条比较，阈值窄化或残差舍入可能改变归属。[^kernel]<sup>,</sup>[^rvv]。[数值判定和研究记录](deferred/threshold-recheck.md#差异从哪里产生)

非单位法线用例以 $z=0$ 为模型平面。点就在平面上，法线为 `(3,0,4)`，曲率为 0，基础法线权重为 0.5。普通公式归一化得到 `(0.6,0,0.8)`，残差为 $0.5\arccos(0.8)\approx0.322$。直接 RVV 的点积为 4，截到 1 后锐角和残差均为零。阈值设为 0.1，普通模式落选，RVV 选中索引 `0`。同批写回的用例还核对了 NaN 排除，以及非单位输入和重复索引混合时的顺序。[非单位法线用例](../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_non_unit_normal.cpp) · [混合输入用例](../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_mixed_order.cpp)

## 为什么要把阈值固定下来

用原生点云的下标 106 做个试验。基础法线权重取 0.1，把阈值固定在 `0.06682077746737787`。普通 PCL 的点距、角度和权重在两次构建中都一样。差别出现在最后的加权求和。

关闭隐式融合时，两个乘积各自舍入再相加，得到 `0.066820777467377857`，略小于阈值。目标 Release 先算几何项，再用 `fmadd.d` 把角度项乘进去并相加，得到的值恰好等于阈值。选点用严格小于，所以前一次选中，后一次排除。

这次 RVV 也排除下标 106，整份有序下标和目标普通版相同。把阈值调到下一个更大的 `double`，普通版会选入这个点，RVV 仍排除。RVV 用单精度残差和阈值，这两个相邻的双精度阈值转成单精度后相同。只查固定阈值会漏掉这个边界，只查随本次残差生成的阈值又看不出普通版换了编译设置。[原生点云用例](../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#原生点云的残差)

## 用同一个掩码写两份结果

`vcpop` 数出掩码共有几个 1。对例中的四项，`packed` 为 2。`vcompress` 依次留下 `17` 和 `33`，第二次压缩沿用同一个掩码留下对应残差。整段都命中时直接用原向量。残差在最后写入前扩宽成 `double`，保存的是已经算出的 `float` 真值。[^kernel]。

```cpp
const std::size_t packed = __riscv_vcpop_m_b16(selected, vl);
if (packed != 0) {
  const auto packed_index = packed == vl ? index : __riscv_vcompress_vm_u32m2(index, selected, vl);
  const auto packed_distance = packed == vl ? abs_distance
      : __riscv_vcompress_vm_f32m2(abs_distance, selected, vl);
  __riscv_vse32_v_u32m2(reinterpret_cast<std::uint32_t*>(inliers.data() + written), packed_index, packed);
  __riscv_vse64_v_f64m4(error_sqr_dists_.data() + written,
                        __riscv_vfwcvt_f_f_v_f64m4(packed_distance, packed), packed);
  written += packed;
}
```

回到完整用例。在 256 位板卡上，第一个 `e32m2` 向量段读入 16 个外点，所以 `i` 加 16，`written` 仍为 0。随后重复出现的 `{48, 17, 2, 33}` 逐段留下 `{17, 33}`，最后还有一个 `17`。处理结束时 `i` 为 53，`written` 为 19，两个向量同时缩到 19。这个用例逐项核对顺序、重复索引和残差，向量模式的残差绝对容差为 `1e-4`。[^ordered]。[单项复跑](../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#顺序与写回)

## 参考资料

[^kernel]: [公开入口和向量实现补丁](../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/README.md#选点入口与向量循环)
[^ordered]: [完整的保序写回与尾段测试](../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_ordered_residuals.cpp)
[^ransac]: [PCL 的 RANSAC 调用顺序](https://pointclouds.org/documentation/ransac_8hpp_source.html)
[^model]: [PCL 的法线平面系数约定](https://pointclouds.org/documentation/classpcl_1_1_sample_consensus_model_normal_plane.html#details)
[^plane-fit]: [PCL `computeModelCoefficients()` 生成单位平面方向的实现](https://pointclouds.org/documentation/sac__model__plane_8hpp_source.html)
[^variance]: [PCL 模型保存的残差及方差估计接口](https://pointclouds.org/documentation/classpcl_1_1_sample_consensus_model.html)
[^ordinary]: [PCL 普通法线平面选点的实现](https://pointclouds.org/documentation/sac__model__normal__plane_8hpp_source.html)
[^angle-source]: [PCL 普通求角中的临时归一化](https://pointclouds.org/documentation/common_2include_2pcl_2common_2impl_2common_8hpp_source.html#l00047)
[^sac-normals]: [PCL 样本一致性模型的法线和权重设置](https://pointclouds.org/documentation/classpcl_1_1_sample_consensus_model_from_normals.html)
[^feature-normals]: [PCL 特征模块的单位点法线惯例](https://pointclouds.org/documentation/classpcl_1_1_feature_from_normals.html)
[^normal-estimation]: [PCL 法线估计与曲率定义](https://pointclouds.org/documentation/tutorials/normal_estimation.html)
[^count]: [法线平面计数中的字段读取](../count-within-distance/tutorial.md#共用索引分别算字节偏移)
[^rvv]: [RISC-V 向量规范中的比较、掩码计数和压缩指令](https://docs.riscv.org/reference/isa/v20240411/unpriv/v-st-ext.html)
