# 点字段写回实现

按字节偏移或步长写回点字段，分段写回在一次操作中更新相邻字段。[补丁源文件](../../../../../../../topic/common/rvv-point-kernel/patch/v1/rvv_point_store.hpp.patch) · [构建入口](../../Makefile.md)

点号换算由[公共字段头](rvv_point_traits.h.patch.md)提供。三、四字段跨步写回要求可写的 `std::uint8_t*`，只读目标无法调用。
