# 点字段读取实现

`strided_load3_f32m1` 在编译时检查记录步长和三个字段偏移的对齐。按请求顺序连续时执行一次 `vlsseg3e32`，否则分别执行三次 `vlse32`。[m1 布局测试](../../test/src/case/test_strided_load3_m1.cpp.md)

实现跨步和索引加载，以及 XYZ 等相邻字段的分段读取。三字段索引加载由 `indexed_load3_f32m2` 在编译期选择，三项偏移依次相差一个 `float` 时用分段，其余用逐字段。显式分段和逐字段入口仍供固定读法使用。[补丁源文件](../../../../../../../topic/common/rvv-point-kernel/patch/v1/rvv_point_load.hpp.patch) · [构建入口](../../Makefile.md)

点号换算由[公共字段头](rvv_point_traits.h.patch.md)提供。读取接收只读基址，按标签读取前用 `Fields<PointT, Field>::alignedF32` 检查布局。
