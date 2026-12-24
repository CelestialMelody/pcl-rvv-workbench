# 主题补丁版本的构建入口

主题声明需要准备的 `TOPIC_VERSION_FILES`。本规则从 `patch/vN/` 发现候选版本，使 `TOPIC_VERSION` 默认取 V1，并按所选版本分配构建及日志目录。V0 只编译普通模式，`pcl` 直接读选定源码。主题仍声明各模式的源文件、头搜索目录和验证步骤。[共享规则](../../../mk/topic-version.mk) · [补丁工作流程](../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)

候选版本的 `PCL_PATCHES` 来自对应目录，`PCL_BASE_PATCHES` 取已接入版本的补丁。带候选的构建由共享规则准备 `pcl-overlay/`。[副本生成](pcl-overlay.mk.md)
