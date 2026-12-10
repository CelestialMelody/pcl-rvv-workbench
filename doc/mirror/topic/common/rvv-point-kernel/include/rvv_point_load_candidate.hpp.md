# 按字段标签索引加载三个字段

`pcl_rvv_workbench::indexed_load3_f32m2()` 是工作台候选入口。它接收点型、三个已注册的字段标签、点记录基址和一组字节偏移，输出三个向量。字段紧邻时按各记录的第一个字段地址用分段索引加载。字段之间有间隔时按三个注册偏移分别读取。[候选源码](../../../../../../topic/common/rvv-point-kernel/include/rvv_point_load_candidate.hpp) · [字段组检查](../patch/v1/rvv_point_traits.h.patch.md)

例如 X 和 Y 之间有填充值时，`x,y,z` 的请求仍得到三个实际坐标。同一入口也能用 `normal_x,normal_y,normal_z` 读取连续排列的法线分量。调用方选字段，编译器按字段间距选指令。[验证用例](../../../../../../topic/common/rvv-point-kernel/doc/test-command.md#三字段加载与写回)
