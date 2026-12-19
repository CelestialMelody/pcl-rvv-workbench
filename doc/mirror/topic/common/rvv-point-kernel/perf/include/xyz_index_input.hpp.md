# 生成与复用点号序列

- `make_point_indices(count, order)` 生成递增点号、固定种子 12345 的完全乱序，以及每四项交换头两项的局部换位。历史互素置换也有对应的点号构造方式。
- `make_byte_offsets<PointT>(indices, cloud_size)` 核对点号范围和 uint32_t 字节偏移上界，再乘实际记录大小。允许重复点号。
- `index_digest(indices)` 按小端 uint32 点号字节计算 FNV-1a 64 位摘要，供实板样本复核。程序可导出实际点号文件来核对不同标准库生成的序列。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/include/xyz_index_input.hpp) · [点型与输出校验](xyz_data.hpp.md)
