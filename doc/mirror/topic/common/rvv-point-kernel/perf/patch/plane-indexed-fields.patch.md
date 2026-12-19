# 普通平面的非恒等读取对照

在独立 PCL 检出使用此补丁，替换索引 XYZ 取点助手。恒等跨步仍由原有公开分流选择。准备阶段检查两处 gather 读法、掩码计数和依赖来源。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/patch/plane-indexed-fields.patch) · [命令页](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#点字段访问矩阵)
