# 生成打过补丁的 PCL 编译副本

`mk/topic.mk` 在主题声明了 `PCL_PATCH_FILES` 时使用本规则。主题列出与 PCL 根目录相对的改动文件和要应用的 `PCL_PATCHES`。本规则从 `PCL_SOURCE` 指定的源码目录读取已有的目标文件，在该程序的 `pcl-overlay/` 中生成打过补丁的编译副本。测试、性能和板卡各自使用自己的构建根。编译头文件时把副本的模块 include 目录排在 PCL 源树前面，编译 `.cpp` 时在源集合中列入生成的文件。[构建规则](../../../mk/pcl-overlay.mk) · [生成脚本](../util/mk/prepare_pcl_overlay.py.md)

输入已经包含正在试验的优化时，先在临时目录反向应用已接入版本的 `PCL_BASE_PATCHES`，再应用所选版本的候选补丁。两组补丁都相对于主题的固定 V0。输入是 V0 时直接应用所选版本。

`pcl-overlay.command` 记录本次生成命令和实际存在的输入文件列表。输入、补丁或命令变化时重新生成。成功后从编译对象的 `.o.command` 和 `.o.d` 核对副本顺序和实际读取路径，应用过程见该次运行的 `prepare-pcl-overlay.log`。在原构建命令后加 `DRY_RUN=1` 可预览生成命令。

选择候选构建、直接复验或对已接入实现试验增量时，按[补丁工作流程](../../../.agents/skills/pcl-workbench-layout/references/pcl-patch.md)确定源码基线。
