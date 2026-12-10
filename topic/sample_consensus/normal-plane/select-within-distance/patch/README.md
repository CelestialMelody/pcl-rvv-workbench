# 法线平面选点补丁

主题入口从同一 PCL 源码树建立普通与 RVV 两侧的测试程序。补丁构建的 RVV 模式应用两个逐文件补丁，公开头声明私有选点成员，实现头接入分流和内核，编译器优先读取 `pcl-overlay/` 中的生成副本。已接入的源码可用 `SELECT_VERSION=pcl` 直接复验。[构建入口](../Makefile) · [运行命令](../doc/run-command.md#选择源码) · [补丁工作流程](../../../../../doc/workflow/pcl-patch.md)

## 选点入口与向量循环

RVV 成员在编译期选择支持的点型，内核在入口拒绝超出整次调用条件的输入。主循环读取坐标、法线与曲率，用同一阈值掩码决定索引和残差的保序写回。普通循环留在公开入口用于回退。[源码教程](../../../../../doc/topic/sample_consensus/normal-plane/select-within-distance/tutorial.md) · [公开头补丁说明](../../../../../doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/patch/v8/sac_model_normal_plane.h.patch.md) · [实现头补丁说明](../../../../../doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/patch/v8/sac_model_normal_plane.hpp.patch.md)

历史补丁按对应的 PCL 源码状态复跑。涉及同文件的计数与选点改动时，从本轮工作材料核对两者的基线。
