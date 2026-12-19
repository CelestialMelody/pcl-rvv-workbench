# 在公开计数入口核对取数条件

先由 `XYZFields<PointT>::alignedF32` 检查标准布局、记录与字段对齐和注册字段，再用 `offsetsFitU32<PointT>(input_->size())` 判断整个点云的字节偏移范围。只有可用 32 位索引加载的点型才能进入向量模板。其他合法输入由普通计数处理。球壳界限以双精度计算，向量循环继续逐字段加载并统计掩码。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v3/sac_model_sphere.hpp.patch) · [复跑命令](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
