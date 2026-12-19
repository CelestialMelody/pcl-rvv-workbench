# 点字段读取入口

三字段跨步加载提供 `strided_load3_f32m1` 和 `strided_load3_f32m2`。批长与三个输出向量的寄存器分组应一致。[m1 布局测试](../../test/src/case/test_strided_load3_m1.cpp.md)

声明按字段、按字节偏移以及分段的 RVV 加载入口，供主题用例和性能程序调用。三字段索引加载由 `indexed_load3_f32m2` 在编译期选择，三项偏移依次相差一个 `float` 时用分段，其余用逐字段。显式分段和逐字段入口仍供固定读法使用。[补丁源文件](../../../../../../../topic/common/rvv-point-kernel/patch/v1/rvv_point_load.h.patch) · [构建入口](../../Makefile.md)

点号换算由[公共字段头](rvv_point_traits.h.patch.md)提供。读取接收只读基址，按标签读取前用 `Fields<PointT, Field>::alignedF32` 检查布局。
