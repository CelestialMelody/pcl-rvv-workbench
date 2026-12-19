# 点到平面主题 Make 入口

根 Makefile 按 `TOPIC` 纳入本文件。它声明 PCL 实现头、点型与配对测量任务和 GoogleTest（C++ 测试库）用例。普通编译用 `-U__RVV10__` 读取 PCL 源，实现候选用 `-D__RVV10__` 优先读取对应版本的构建副本[^source]。

```make
LLS_CURRENT_VERSION := v6
TOPIC_VERSION ?= $(LLS_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(LLS_CURRENT_VERSION)
TOPIC_VERSION_OPTIONS := v0 pcl
TOPIC_VERSION_FILES := registration/include/pcl/registration/impl/transformation_estimation_point_to_plane_lls.hpp
include $(ROOT)/mk/topic-version.mk
```

`LLS_CURRENT_VERSION` 同时决定默认构建和正文附件的导出来源。`TOPIC_ADOPTED_PATCH_VERSION` 选择识别已应用候选的补丁。`TOPIC_VERSION=pcl` 从给定 PCL 源码树直接编译。`make verify` 用 GoogleTest 提供的入口链接专项用例，扫描用例仍从 PCL 源码读取 `test/bun0.pcd`。[复跑入口](../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#验证正确性) · [隔离副本复验](../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#隔离副本复验)

按坐标布局读取的补丁与当前 PCL 直编还会检查 `common/include/pcl/rvv_point_load.h` 和 `common/include/pcl/impl/rvv_point_load.hpp`。候选复制最小二乘模板实现头，公共加载接口直接取自 `PCL_SOURCE`。`TOPIC_VERSION=v6` 默认启用索引直接重算，另可选择迭代器重算或仅整云向量化的对照。直接重算的向量测试额外定义 `LLS_DIRECT_RETRY`，加入斜法线保护测试。支持向量取对的正确性构建定义 `LLS_INDEXED_CANDIDATE`，纳入索引方程、通道及分流断言。

各轮向量构建按版本逐步加入近退化、微小乘积和投影顺序的验收。显式选择同一用例可观察修正前后的差异。相邻数默认按普通迭代器的矩阵检查，已知几何解的诊断另行运行。

## 复用 PCL 索引测试

`test/registration/CMakeLists.txt` 将 `test_point_to_plane_lls.cpp` 加入 `test_registration_api` 后，主题把同一源文件加入 `PROGRAM_SOURCES`。该文件只定义 GoogleTest 用例。PCL 使用原生注册测试的入口，工作台由 `gtest_main` 提供入口。`LLS_NATIVE_INDEXED_TESTS` 控制本地长度检查的编译，使新旧源码树都只运行一个同名用例。

```make
indexed_filter := PointToPlaneLLSIndexed.*:PCL.TransformationEstimationPointToPlaneLLSIndexed
```

两个模式均使用这项筛选。第一项包含原生与工作台共享的索引测试套件，第二项保留原重复匹配用例名。[逐项复跑](../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/test-command.md#原生索引回归)

三个索引重载的 `BENCH` 由配对入口与访问顺序组成。[索引配对测试和性能任务](../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#索引配对重载)

## 参考资料

[^source]: [原文件](../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/Makefile)
