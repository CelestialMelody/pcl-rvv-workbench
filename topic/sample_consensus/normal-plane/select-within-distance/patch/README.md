# 法线平面选点补丁

复跑时，所选 PCL 源码应提供[按字段间距选择指令的索引加载助手](../../../../../doc/topic/common/rvv-point-kernel/tutorial.md#索引加载的字节偏移)。如果同名入口固定逐字段加载，程序可能通过数值测试却缺少预期的分段指令。

主题入口从同一 PCL 源码树建立普通与 RVV 两侧的测试程序。补丁构建的 RVV 模式应用两个逐文件补丁，公开头声明私有选点成员，实现头接入分流和内核，编译器优先读取 `pcl-overlay/` 中的生成副本。已接入的源码可用 `SELECT_VERSION=pcl` 直接复验。[构建入口](../Makefile) · [运行命令](../doc/run-command.md#选择源码) · [补丁工作流程](../../../../../doc/workflow/pcl-patch.md)

## 选点入口与向量循环

RVV 成员在编译期选择支持的点型，内核在入口拒绝超出整次调用条件的输入。主循环读取坐标、法线与曲率，用同一阈值掩码决定索引和残差的保序写回。普通循环留在公开入口用于回退。[源码教程](../../../../../doc/topic/sample_consensus/normal-plane/select-within-distance/tutorial.md) · [公开头补丁说明](../../../../../doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/patch/v8/sac_model_normal_plane.h.patch.md) · [实现头补丁说明](../../../../../doc/mirror/topic/sample_consensus/normal-plane/select-within-distance/patch/v8/sac_model_normal_plane.hpp.patch.md)

## 历史补丁的起始源码

- 计数函数仍包含向量循环时，使用拆分前的选点补丁（`SELECT_VERSION=v1` 至 `v7`）。
- 计数循环已拆到 `countWithinDistanceRVVKernel` 时，使用配套选点补丁（`SELECT_VERSION=v8`）。
- 两组源码都需要使用[当前点字段名称](../../../../common/rvv-point-kernel/patch/README.md#字段特征与读写入口)，同时同步公共头和已有的计数实现。
- 指定 `PCL_SOURCE` 后，构建按所选版本的两份补丁检查源码，可从接入该选点版本之前或刚接入该版本的状态复跑。
