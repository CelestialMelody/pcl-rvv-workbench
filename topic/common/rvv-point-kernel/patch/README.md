# 点字段读写的版本补丁

点字段读写补丁（`TOPIC_VERSION=v1`）以尚无该接口的 PCL 为基线。字段测试及显式 RVV 测量读构建副本，普通计时用工作台的 C++ 读写循环。每个新增文件有一份完整补丁。[版本命令](../doc/run-command.md#选择构建版本)

## 字段特征与读写入口

- `rvv_point_traits.h` 定义点字段特征及字段组对齐检查。[字段特征补丁](v1/rvv_point_traits.h.patch) · [命名与选用](../../../../doc/topic/common/rvv-point-kernel/tutorial.md#点字段特征的命名与选用)
- `rvv_point_load.h` 声明读取入口，`impl/rvv_point_load.hpp` 实现读取指令。三字段跨步加载提供 `strided_load3_f32m1` 和 `strided_load3_f32m2`，索引加载使用 `indexed_load3_f32m2`。三个入口均按字段间距和顺序选择读法。[跨步加载](../../../../doc/topic/common/rvv-point-kernel/tutorial.md#跨步加载与动态向量长度) · [三种索引入口](../../../../doc/topic/common/rvv-point-kernel/tutorial.md#索引加载的字节偏移) · [声明补丁](v1/rvv_point_load.h.patch) · [实现补丁](v1/rvv_point_load.hpp.patch)
- `rvv_point_store.h` 声明写回入口，`impl/rvv_point_store.hpp` 实现写回指令。[声明补丁](v1/rvv_point_store.h.patch) · [实现补丁](v1/rvv_point_store.hpp.patch)
- `common/CMakeLists.txt` 将五份头登记到 common 安装清单。[安装清单补丁](v1/common-CMakeLists.txt.patch)

复跑调用方的历史补丁时，源码中的公共头和调用方要使用同一套名称。只检查类型时用 `XYZFields<T>::allF32`，按字节加载时检查 `alignedF32`。按顺序相邻还要看 `consecutiveF32`。读写共用 `pcl::rvv::byte_offsets_u32m2<T>`。

从接入前的固定源码复跑时应用上述完整差异。已接入源码使用 `TOPIC_VERSION=pcl` 直接复验。[补丁工作流程](../../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)
