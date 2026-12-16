# 索引取数与掩码计数

`countWithinDistance()` 先过模型有效性检查，再按架构选择实现。RISC-V 向量分流检查注册的单精度 `x/y/z` 与 32 位索引。条件不满足时调用 `countWithinDistanceStandard()`。取数助手另有标准布局与对齐的编译期要求。

`countWithinDistanceRVV()` 先计算单精度球壳界限，再批量读取索引，用 `indexed_load3_fields_f32m2` 从三个字段基址收集坐标。`__riscv_vcpop_m_b16(inliers_mask, vl)` 累加该批的内点。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v1/sac_model_sphere.hpp.patch) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
