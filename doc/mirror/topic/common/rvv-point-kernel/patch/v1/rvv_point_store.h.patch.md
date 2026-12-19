# 点字段写回入口

声明跨步、散布、分段及掩码写回入口，供主题用例和性能程序调用。[补丁源文件](../../../../../../../topic/common/rvv-point-kernel/patch/v1/rvv_point_store.h.patch) · [构建入口](../../Makefile.md)

点号换算由[公共字段头](rvv_point_traits.h.patch.md)提供。三、四字段跨步写回要求可写的 `std::uint8_t*`，只读目标无法调用。
