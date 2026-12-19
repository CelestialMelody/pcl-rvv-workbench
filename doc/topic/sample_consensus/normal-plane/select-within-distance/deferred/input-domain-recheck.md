# 逐点复算与向量归一化

**当前决定。** 法线平面的计数和选点在平面法向与点法线都已单位化时直接求锐角，保持现有 RVV 实现。

这里的归一化指把非零方向向量除以自身长度，也称单位化。已满足约定的方向无需在每次试算平面时重新验长和缩放。

本页暂缓的是对非单位点法线的兼容处理。其他模型分别核对两个操作数的来源，见[一般方向的求角条件](../../../../common/rvv-math/acos/deferred/non-unit-directions.md)。

## 哪些方向需要单位化

- [法线平面模型](https://pointclouds.org/documentation/classpcl_1_1_sample_consensus_model_normal_plane.html#details)要求平面系数的前三项表示单位方向，手工归一化时须把偏移量 `d` 一起除以法向长度。
- [特征模块](https://pointclouds.org/documentation/classpcl_1_1_feature_from_normals.html)约定每条点法线长度为一，法线平面的 [`setInputNormals`](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/sample_consensus/include/pcl/sample_consensus/sac_model.h#L653) 只保存输入指针，不逐点验长或改写原数据。
- 普通计数和选点在求角时调用 `getAngle3D`，直接对两个方向各取归一化副本，不先判断是否为单位长度，也不会因长度偏离一而要求调用者重传。
- 求角时的归一化只影响角度项，几何距离仍使用传入的平面系数。[输入约定与归一化](../tutorial.md#输入约定与归一化)
- RVV 快路径直接使用准备好的单位方向，非单位输入引起的差异与[单位方向下的临界舍入差异](threshold-recheck.md)分开验证。

## 计数主循环与尾段

| 路径 | 一批处理的点 | 求角前如何处理方向 |
| --- | --- | --- |
| [普通计数](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L150)和[普通选点](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L87) | 逐点 | 对点法线和平面方向分别归一化 |
| [SSE4.1 计数](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L179) | 4 | 主循环直接点积，剩余 0 至 3 项转普通计数 |
| [AVX2 计数](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/sample_consensus/include/pcl/sample_consensus/impl/sac_model_normal_plane.hpp#L232) | 8 | 主循环直接点积，剩余 0 至 7 项转普通计数 |
| [RVV 计数](../../count-within-distance/tutorial.md#直接使用单位方向)和[选点](../tutorial.md#输入约定与归一化) | 随剩余长度调整 | 进入向量路径后，末批也直接使用输入方向 |

PCL 在 [SSE](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/common/include/pcl/common/common.h#L97) 和 [AVX](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/common/include/pcl/common/common.h#L128) 锐角助手的注释中要求输入已归一化。

两者在[求角实现](https://github.com/PointCloudLibrary/pcl/blob/24cd10c256f381353e0aa9cd4a7732f3379348ad/common/include/pcl/common/impl/common.hpp#L93)中对有限点积取绝对值并限制到一，反余弦近似中的开方用于求角，没有计算法线长度。

## 何时重新评估归一化

现阶段保留直接求角，要求调用者提供单位方向。已有[实板对照](#只做向量归一化的对照)记录了在单位输入上额外归一化的成本。

若调用链不能保证点法线为单位向量，或应用要求与普通求角的行为一致，就重新评估归一化，同时检查计数和选点。

- 同一法线云反复参与多个模型的计数时，比较上游一次归一化与每个模型重复归一化的总成本。
- 不能更改输入准备过程时，比较逐通道归一化、按需纠正和异常通道普通复算，分别记录单位输入与混合输入的整次调用耗时。
- 只有在明确满足单位方向前提时才将直接求角作为等价性对照，非单位样本以普通实现为参照。

## 对齐普通求角的复验目标

先验证点法线按正数缩放后仍按同一方向求角，再核对选点残差与临界判定。

1. 固定平面 `z = 0`、原点、零曲率、权重 0.5 和阈值 0.1，对照 `(0.6,0,0.8)` 与 `(3,0,4)`，两者的普通残差都约为 0.322，应当落选。
2. 在九点输入中把一条放大的法线分别放在首位和末位，其余点使用同方向的单位法线，再按实际 RVV 向量长度构造跨批用例。
3. 另用阈值 0.4 让两种长度都入选，核对计数、索引顺序和写回的残差，防止只验证落选而遗漏角度错误。
4. 平面方向在一次调用中固定，正常输入直接复用，另设对照时可在循环外为角度项单位化一次，几何项仍按普通实现使用原系数。
5. 以逐分量归一化后点积为对照，单独检查先点积再除长度的舍入差异，零向量、非有限值以及长度平方上溢或下溢的输入另验普通分支行为。

归一化解决方向长度带来的差异，反余弦近似、乘加顺序和阈值窄化仍需按[临界复判用例](threshold-recheck.md)单独检查。

## 逐点普通公式复算

- 法线平面的普通选点在求角时临时归一化。以前的 RVV 选点对每段计算法线长度平方、坐标最大绝对值并比较曲率，从中标记需用普通公式重算的项。常规批次也执行这些检查。[普通选点源码](https://pointclouds.org/documentation/sac__model__normal__plane_8hpp_source.html) · [普通求角源码](https://pointclouds.org/documentation/common_2include_2pcl_2common_2impl_2common_8hpp_source.html#l00047)
- 复算可以重现普通公式对非单位点法线的归属，普通公式本身也受舍入和溢出影响。例如抵消用例中，普通路径先将乘积舍入为 `float`，随后与偏移相消为零。按输入的浮点数值保留乘加低位，残差约为 `1.19e-8`，已经高于测试阈值 `2⁻²⁷`。因此，恢复普通公式的结果与提高数值精度是两种验收目标。[点距抵消用例](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/test/src/case/test_cancellation.cpp)
- 现行 RVV 选点让整个向量段使用同一公式。对 `(3,0,4)` 的非单位法线，普通模式按单位方向求角后落选，直接 RVV 选中并返回零残差。整次调用的布局和参数检查仍由公开入口处理。[非单位法线试验](../report.md#数值一致性)

## 只做向量归一化的对照

- **计算方式。** 设 $\mathbf n$ 是点法线，$\mathbf p$ 是单位平面方向。归一化后的点积为 $(\mathbf n\cdot\mathbf p)/\sqrt{\mathbf n\cdot\mathbf n}$，可直接用一次开方和一次除法求得，再用于锐角近似。试验分别对有正且有限的 `float` 长度平方的通道直接求长和除法，以及先查长度平方、只纠正偏离 1 超过四个 `float` 机器精度的通道。第二种方式在一段无匹配通道时跳过开方和除法。两种试验均在 QEMU 用 `(3,0,4)` 核对计数和选点与普通路径一致。
- **测量。** 使用单位化法线，在同一 Jupiter 核心交错比较直接求角、逐通道归一化和按需归一化。选点测半数内点与全内点，计数测递增与乱序，每种负载各六档、八个配对轮。同一负载内保持输入、取数、计时边界及编译选项一致。

| 4,096 项的负载 | 直接求角 µs/次 | 逐通道归一化 µs/次 | 按需归一化 µs/次 |
| --- | ---: | ---: | ---: |
| 选点，约半数内点 | 81.44 | 103.62 | 89.25 |
| 选点，全内点 | 80.39 | 98.73 | 85.25 |
| 计数，递增索引 | 94.31 | 121.44 | 92.52 |
| 计数，乱序索引 | 350.44 | 387.11 | 359.01 |

- **取舍。** 表中的数值为各方法的中位耗时。按每组的配对中位比看，逐通道方案在全部 24 组更慢，按需方案在 19/24 组更慢。按需方案在两种 4,096 项选点中仍有开销，计数两组的配对范围均跨过 1。在 65,536 项乱序计数上，两种归一化的配对中位比均接近 1。按需方案仍需对每段计算长度平方并检查掩码。在单位法线已经由上游准备的负载中，当前保留直接求角。
- **适用范围。** 上表使用单位法线，只能说明为这类输入额外检查和归一化的开销。
- **待补证据。** 记录真实非单位输入的比例、数值范围和允许误差，另测极大或极小分量下缩放求长的正确性与耗时。[恢复条件](#何时重新评估归一化)
