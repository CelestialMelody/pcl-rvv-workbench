# FPFH 主题构建入口

- 根 Makefile 用 `TOPIC=features/fpfh` 选择该入口。主题声明普通 C++ 和显式 RVV 两种模式的源码，再交给共享编译与链接规则[^source]。
- `check-config` 核对原始加权头、所选补丁、PCL 原生测试和支撑安装。测试编译时用 `-include pcl/features/impl/fpfh.hpp` 让 PCL 原生用例和工作台用例直接读入实现。普通模式读 PCL 源码，使用专用或变长加权补丁时，RVV 模式优先读 `pcl-overlay/features/include/`。用 `TOPIC_VERSION=pcl` 时两侧读 PCL 源码[^weighting]。[版本补丁](../../../../../topic/features/fpfh/patch/README.md)
- `FPFH_CURRENT_VERSION` 指定缺省的寄存器内累加补丁，`TOPIC_ADOPTED_PATCH_VERSION` 指向已接入的同一实现。历史专用源码可通过命令行指定其对应的已接入补丁。两种编译模式直接复用 PCL 的六项公开加权用例及工作台的手算、清零和回退用例，两个统一 RVV 实现另运行变长助手专项用例。[用例来源与计数](../../../../../topic/features/fpfh/doc/test-command.md)
- 主 Make 的 `build` 和 `verify` 使用 `test_fpfh`。性能目标用子 Make 选择 `bench_weighted_spfh`，把产物写到同一主题下的 `perf/`。板卡入口为每批次单独构建并归档命令及反汇编[^bench-make]<sup>,</sup>[^board-make]。
- 性能检查可指定 `FPFH_CHECK_PROFILE` 传入三段箱数和访问顺序。[性能构建](perf/mk/bench.mk.md) · [加权数据](perf/include/weighting_data.hpp.md)
- [配置、运行及产物](../../../../../topic/features/fpfh/doc/run-command.md)

测试和测量共用[点型与浮点参考](test/include/weighting.hpp.md)。性能程序直接包含实现头，在计时源码中显式实例化加权成员，让两种模式保留相同的公开调用边界。

## 参考资料

[^source]: [FPFH 主题的源和目标](../../../../../topic/features/fpfh/Makefile)
[^weighting]: [加权头的显式实例化](perf/src/bench_weighted_spfh.cpp.md)
[^bench-make]: [性能程序的检查与反汇编](../../../../../topic/features/fpfh/perf/mk/bench.mk)
[^board-make]: [板卡构建和采样入口](../../../../../topic/features/fpfh/perf/mk/board.mk)

统一 RVV 入口的完整验证为普通 9 项、RVV 11 项。
