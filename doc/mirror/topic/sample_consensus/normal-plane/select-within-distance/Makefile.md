# 法线平面选点主题入口

根 `Makefile` 由 `TOPIC` 进入此文件。普通模式直接读取 PCL 源码，RVV 模式从同一源码生成选点补丁头的副本。`NORMAL_PLANE_SELECT_RESIDUAL_TOLERANCE` 指定 RVV 模式的测试及性能结果用于残差比较的容差。PCL 原生平面模型测试提供 GoogleTest 入口和 PCD（点云数据文件）读取。当前主题追加选点专项用例。

`SELECT_VERSION=pcl` 直接编译已接入源码。默认补丁构建在副本识别并还原已接入的选点差异，再应用所选补丁。

`NORMAL_PLANE_SELECT_DIRECT_THRESHOLD` 为测试选择当前直接向量比较的临界预期值。测试普通模式仍按普通 PCL 的 `double` 阈值检查。

`NORMAL_PLANE_SELECT_DIRECT_INPUT_FORMULA` 为测试选择非单位点法线的预期结果。当前 RVV 路径使用输入分量，普通模式按临时归一化后的夹角判断。[非单位法线单项](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md#非单位点法线)

[原文件](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/Makefile) · [运行命令](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/run-command.md) · [版本补丁](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/patch/README.md) · [测试选择](../../../../../../topic/sample_consensus/normal-plane/select-within-distance/doc/test-command.md) · [计时构建](perf/mk/bench.mk.md) · [板卡入口](perf/mk/board.mk.md)
