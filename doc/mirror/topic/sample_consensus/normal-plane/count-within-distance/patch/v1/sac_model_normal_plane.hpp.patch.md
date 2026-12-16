# 按索引加载坐标与法线并统计平面内点

补丁在 `impl/sac_model_normal_plane.hpp` 中接入公开计数分流，并定义 `countWithinDistanceRVV()`。循环按同一个索引读取点和法线，使用已单位化的方向求锐角，调用平面基类算几何距离，再统计小于阈值的通道。[计数实现头补丁](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/patch/v1/sac_model_normal_plane.hpp.patch) · [基类点距补丁](sac_model_plane.h.patch.md)

计数成员用共用点字段特征检查 XYZ 及法线、曲率。它核对索引类型的位宽，并用两份云的大小判断 32 位字节偏移能否覆盖合法索引。点型、云大小或参数超出 RVV 路径的条件时，计数成员返回空值，公开入口执行普通计数。可用混合 NaN 单项测试检查进入的路径。[布局检查](../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/tutorial.md#在公开入口分流) · [单项测试](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/test-command.md#单位法线与非有限输入) · [构建入口](../../Makefile.md#生成实现头副本)
