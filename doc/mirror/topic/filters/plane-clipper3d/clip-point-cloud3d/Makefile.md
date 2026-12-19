# 主题 Makefile

根 Makefile 按 TOPIC 加载此文件。它选择普通头文件或补丁副本，声明测试源、构建依赖和运行入口。[原文件](../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/Makefile)

## 构建模式

```make
CLIP_CURRENT_VERSION := v4
TOPIC_VERSION ?= $(CLIP_CURRENT_VERSION)
TOPIC_ADOPTED_PATCH_VERSION ?= $(CLIP_CURRENT_VERSION)
TOPIC_VERSION_FILES := filters/include/pcl/filters/plane_clipper3D.h \
  filters/include/pcl/filters/impl/plane_clipper3D.hpp
```

- `CLIP_CURRENT_VERSION` 同时决定默认构建版本和板卡附件的导出版本。
- `TOPIC_ADOPTED_PATCH_VERSION` 用于在构建副本中识别并撤下已接入补丁。比较 V3 和 V4 时该参数均为默认值 `v4`，只有 `TOPIC_VERSION` 随目标变化。[两个版本的命令](../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#比较整云和显式子集)。恢复普通基线（`TOPIC_VERSION=v0`）时使用同一恢复流程，仅构建普通模式。
- 公共声明与实现头都纳入重放，便于从已接入索引子集分流的源码恢复原研究的整云分流、增加回退检查后的逐字段读取，以及按布局读取等历史实现。历史声明通过源树的 `filters/include/pcl/filters` 找到同目录 `clipper3D.h`。
- 补丁版本的普通与 RVV 构建均读取所选版本副本。模式中的副本路径延迟求值，使用实际测试或性能构建根。
- `TOPIC_VERSION=pcl` 直接读取所选 PCL 树。当前整云与显式子集分流的补丁重放及已接入 PCL 的测试驱动均使用 `test/filters/test_clipper.cpp` 的 main，默认筛选 3 个原生平面裁剪用例及工作台专项测试。
- 支持独立 Standard 别名回退的两种测试模式定义 `PLANE_CLIP_TEST_ALIAS`，覆盖普通与 RVV 回退的别名安全。
- `CLIP_SUBSET_BENCHMARKS` 枚举四种访问顺序与三种保留率的组合，`BENCH` 选定其中一项。
- 各版本的两个模式均沿用目标 Release 的默认浮点融合设置。普通模式取消 `__RVV10__`。
- 原始研究整云分流无法实例化未对齐点型用例，仅其 RVV 测试定义 `PLANE_CLIP_EXPECT_LEGACY`，复现原始分流对派生类和常量子集的影响。
- 没有测试符合 `TEST_FILTER` 时，GoogleTest 返回非零状态。[运行与核对](../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#选择实现和检查配置)
