# 法线平面选点主题入口

`SELECT_FLAGS` 同时用于正确性和性能构建。两种模式都保留 `-fno-fast-math`，让编译器按目标默认设置决定是否融合普通表达式中的乘加。

根 `Makefile` 由 `TOPIC` 进入此文件。普通模式直接读取 PCL 源码，RVV 模式从同一源码生成选点补丁头的副本。`NORMAL_PLANE_SELECT_RESIDUAL_TOLERANCE` 指定 RVV 模式的测试及性能结果用于残差比较的容差。PCL 原生平面模型测试提供 GoogleTest 入口和 PCD（点云数据文件）读取。默认筛选原生 RANSAC、重复索引计数与选点测试和工作台的选点专项用例。

`SELECT_VERSION=pcl` 直接编译已接入源码。补丁构建按 `SELECT_VERSION` 选择基线和候选。三个补丁共用拆分计数内核后的起点。若源码已含默认 V3，构建先在副本中撤下 V3，再应用所选版本。V1 和 V3 使用输入方向，V2 复算异常点。

`NORMAL_PLANE_SELECT_DIRECT_THRESHOLD` 为测试选择当前直接向量比较的临界预期值。测试普通模式仍按普通 PCL 的 `double` 阈值检查。

`NORMAL_PLANE_SELECT_DIRECT_INPUT_FORMULA` 为测试选择非单位点法线的预期结果。当前 RVV 路径使用输入分量，普通模式按临时归一化后的夹角判断。[非单位法线单项](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#非单位点法线)

[原文件](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/Makefile) · [运行命令](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [版本补丁](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/README.md) · [测试选择](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md) · [计时构建](perf/mk/bench.mk.md) · [板卡入口](perf/mk/board.mk.md)
