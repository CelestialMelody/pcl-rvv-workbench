# 点字段特征与字段组检查

本补丁向尚无点字段接口的 PCL 添加完整的 `pcl/rvv_point_traits.h`。`pcl::rvv::kRVVAlignedFloatFields` 检查各字段是否已注册为单个 `float`，再核对实际点型的标准布局、记录对齐、步长与字段偏移。`RVVXYZNormalFloatLayout` 复用 `RVVXYZFloatLayout` 与 `RVVNormalFloatFields`，适用于同一记录含有坐标和法线的点型。[补丁源文件](../../../../../../../topic/common/rvv-point-kernel/patch/v1/rvv_point_traits.h.patch) · [命名与选用](../../../../../../topic/common/rvv-point-kernel/tutorial.md#点字段特征的命名与选用)

用 `kRVVAlignedFloatFields` 检查 `pcl::Normal` 的三个法线分量与曲率时得到真值，检查 `pcl::PointXY` 的 XYZ 时因缺少 Z 得到假值。具体算法在自己的入口决定字段组合、索引类型、偏移范围和回退条件。[点字段单测](../../../../../../../topic/common/rvv-point-kernel/doc/test-command.md#字段偏移与索引范围)
