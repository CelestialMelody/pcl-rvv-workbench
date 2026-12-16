# 主题 Makefile

根 Makefile 按 TOPIC 加载此文件。它选择普通头文件或补丁副本，声明测试源、构建依赖和运行入口。[原文件](../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/Makefile)

## 构建模式

```make
CLIP_CURRENT_VERSION := v3
TOPIC_VERSION ?= $(CLIP_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(CLIP_CURRENT_VERSION)
TOPIC_VERSION_FILES := filters/include/pcl/filters/impl/plane_clipper3D.hpp
```

- `CLIP_CURRENT_VERSION` 同时决定默认构建版本和板卡附件的导出版本。
- `TOPIC_ADOPTED_PATCH_VERSION` 用于在构建副本中识别和还原已应用的候选。
- `TOPIC_VERSION_FILES` 只列出裁剪实现头。
- 补丁版本将副本的 `filters/include` 放在原源码之前。
- `TOPIC_VERSION=pcl` 直接读取所选 PCL 树的实现头。测试驱动使用 PCL 的 `test/filters/test_clipper.cpp` 提供的 main，链接 filters 和 common，默认筛选原生平面裁剪追加用例和工作台专项测试。
- 普通模式取消 `__RVV10__`。
- 三版的两个模式均沿用目标 Release 的默认浮点融合设置。
- 未检查对齐的整云实现不编译未对齐点型用例。仅该实现的 RVV 测试定义 `PLANE_CLIP_EXPECT_LEGACY`，检查原始整云分流对派生类和常量子集的影响。
- 没有测试符合 `TEST_FILTER` 时，GoogleTest 返回非零状态。[运行与核对](../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#选择实现和检查配置)
