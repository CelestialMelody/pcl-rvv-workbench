# V5 的 m1 增量

主题在 V5 的两份补丁之后应用本文件。构建副本中的球模型声明和实现使用 f32m1、u32m1、b32，配套的 rvv_point_traits.h 计算字节偏移，impl/rvv_point_load.hpp 区分相邻与间隔字段。原有 m2 助手保留。

[原文件](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/patch/v5/m1/group.patch) · [复跑命令](../../../../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md#v5-分组对照) · [结果](../../../../../../../../topic/sample_consensus/sphere/count-within-distance/report.md#固定分段读取的分组对照)
