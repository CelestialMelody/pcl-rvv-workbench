# 球模型计数主题的构建入口

- 默认版本 `TOPIC_VERSION=v5` 按点内字段布局选择读法，按 z、y、x 的顺序计算平方距离。
- `TOPIC_ADOPTED_PATCH_VERSION` 默认识别已按坐标间距选择索引读法的源码，供工作台在副本中还原后重放。
- 选择补丁时，`MODE_FLAGS_rvv` 添加向量实现的副本头文件目录。
- `TOPIC_VERSION=pcl` 让两种模式直接读取所选 PCL 源码中的球模型声明与实现。
- `PCL_NO_PRECOMPILE` 让驱动从选定头文件实例化计数函数。
- `PROGRAM_SOURCES` 包含 PCL 二次曲面模型测试和工作台的 `test/src/case/`。
- 普通基线、PCL 直编和具备点型及偏移检查的补丁另编译两项点型回退用例。
- 历史向量版本的测试用 `SPHERE_COUNT_X_FIRST` 记录从 x 平方开始累加的边界计数。
- `SPHERE_NATIVE` 为各版本选入 RANSAC、原有 SIMD 对照和乱序重复索引测试。
- 采用 z、y、x 累加顺序的实现默认选入仅在 RVV 构建中注册的 `RVVCountMatchesStandardNearOuterBoundary`，该用例在同一进程中比较普通和公开计数。
- 单独指定这条原生回归用例时只运行 RVV 程序，普通基线没有该程序。
- `perf-check`、`perf-asm` 和板卡目标转发到性能构建。

显式的 `SPHERE_LMUL` 限于 V5。默认 m2 仍读原 V5 补丁。m1 追加分组补丁、两个 common 文件与副本头搜索目录，构建和日志根都多一层 m1。单组 m1 不能进入普通的双程序采集和发布目标。

研究头位于 perf/include，采集和离线生成分别由 board.mk 和 lmul.mk 分发。[两份展示配置](../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md#修改展示配置)由三套报告共同使用。

[原文件](../../../../../../topic/sample_consensus/sphere/count-within-distance/Makefile) · [复跑命令](../../../../../../topic/sample_consensus/sphere/count-within-distance/doc/run-command.md) · [源码教程](../../../../../topic/sample_consensus/sphere/count-within-distance/tutorial.md)
