# 点到平面主题 Make 入口

根 Makefile 按 `TOPIC` 纳入本文件。它声明 PCL 实现头、点型测量任务和 GoogleTest（C++ 测试库）用例。普通编译用 `-U__RVV10__` 读取 PCL 源，实现候选用 `-D__RVV10__` 优先读取对应版本的构建副本[^source]。

```make
LLS_CURRENT_VERSION := v4
TOPIC_VERSION ?= $(LLS_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(LLS_CURRENT_VERSION)
TOPIC_VERSION_OPTIONS := v0 pcl
TOPIC_VERSION_FILES := registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp
include $(ROOT)/mk/topic-version.mk
```

`LLS_CURRENT_VERSION` 同时决定默认构建和正文附件的导出来源。`TOPIC_ADOPTED_PATCH_VERSION` 选择识别已应用候选的补丁。`TOPIC_VERSION=pcl` 从给定 PCL 源码树直接编译。`make verify` 用 GoogleTest 提供的入口链接专项用例，扫描用例仍从 PCL 源码读取 `test/bun0.pcd`。[复跑入口](../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#验证正确性) · [隔离副本复验](../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#隔离副本复验)

按坐标布局读取的补丁与当前 PCL 直编还会检查 `common/include/pcl/rvv_point_load.h` 和 `common/include/pcl/impl/rvv_point_load.hpp`。候选只复制整云实现头，公共加载接口直接取自 `PCL_SOURCE`。

各轮向量构建按版本逐步加入近退化、微小乘积和投影顺序的验收。显式选择同一用例可观察修正前后的差异。相邻数默认按普通迭代器的矩阵检查，已知几何解的诊断另行运行。

## 参考资料

[^source]: [原文件](../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/Makefile)
