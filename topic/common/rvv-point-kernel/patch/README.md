# 点字段读写的版本补丁

V1 从新增字段读写接口前的 PCL 出发。字段测试及显式 RVV 测量读构建副本，普通计时用工作台的 C++ 读写循环。V1 新增的每个文件有一份完整补丁。[版本命令](../doc/run-command.md#选择构建版本)

## 字段特征与读写入口

- `rvv_point_traits.h` 定义点字段特征及字段组对齐检查。[字段特征补丁](v1/rvv_point_traits.h.patch) · [命名与选用](../../../../doc/topic/common/rvv-point-kernel/tutorial.md#点字段特征的命名与选用)
- `rvv_point_load.h` 声明读取入口，`impl/rvv_point_load.hpp` 实现读取指令。[声明补丁](v1/rvv_point_load.h.patch) · [实现补丁](v1/rvv_point_load.hpp.patch)
- `rvv_point_store.h` 声明写回入口，`impl/rvv_point_store.hpp` 实现写回指令。[声明补丁](v1/rvv_point_store.h.patch) · [实现补丁](v1/rvv_point_store.hpp.patch)
- `common/CMakeLists.txt` 将五份头登记到 common 安装清单。[安装清单补丁](v1/common-CMakeLists.txt.patch)

从固定 V0 复跑候选时应用上述完整差异。已接入源码使用 `TOPIC_VERSION=pcl` 直接复验。[补丁工作流程](../../../../doc/workflow/pcl-patch.md)
