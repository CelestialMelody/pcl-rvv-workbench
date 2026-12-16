# 主题构建入口

根 Makefile 按 `TOPIC` 载入本入口。普通侧读取当前 PCL 头文件，RVV 侧在 `-I` 搜索顺序中先读所选头文件副本。

```make
TRANSFORM_CURRENT_VERSION := v6
TOPIC_VERSION ?= $(TRANSFORM_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(TRANSFORM_CURRENT_VERSION)
TOPIC_VERSION_OPTIONS := v0 pcl
TOPIC_VERSION_FILES := common/include/pcl/common/impl/transforms.hpp
include $(ROOT)/mk/topic-version.mk
```

`verify` 将 PCL 的 `test/common/test_transforms.cpp` 和本主题用例链接成同一驱动。默认套件包括坐标区、紧凑点型的空云实例化、第四分量和两个旋转抵消用例。未检查坐标区布局的实现排除 `test/src/layout`，避免不兼容的模板实例化。指定 `TOPIC_VERSION=pcl` 时，从所选 PCL 源码直接编译矩阵重载。默认补丁和直编套件还选入 `TransformsCloud.CopyFieldsAndTransformInPlace` 与 `TransformsCloud.TranslationAfterCancellation`。前者跨平台，后者只在 RISC-V 上编译。历史版本沿用各自的筛选条件。`TOPIC_ADOPTED_PATCH_VERSION` 让候选构建能在副本中先撤下已应用的补丁。

[原文件](../../../../../../topic/common/transforms/transform-point-cloud/Makefile) · [运行命令](../../../../../../topic/common/transforms/transform-point-cloud/doc/run-command.md)
