# 按坐标间隔选择索引加载

- 三字段读取调用 `pcl::rvv_load::indexed_load3_f32m2`，字段是否相邻由公共助手在编译期判断。
- 保留入口的点型、索引宽度和字节偏移范围检查。
- XYZ 紧挨时从 `points_base + Layout::offsets[0]` 按索引分段读取三个坐标。
- 坐标之间有其他字段时，从三个字段基址分别按索引读取。
- 两种方式都使用同一批点号和实际点记录大小。
- 平方距离仍按 z、y、x 累加，球壳上下界包含等号。

[原文件](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v5/sac_model_sphere.hpp.patch) · [布局用例](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/test-command.md#索引和回退) · [源码教程](../../../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
