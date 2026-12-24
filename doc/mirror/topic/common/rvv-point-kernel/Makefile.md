# 点字段测试与测量入口

**测试驱动**

- 主题 Makefile 将 16 个运行用例和 `compile_api.cpp` 交给共享构建规则。`compiler-auto-vec`（关闭显式 RVV）只编译两份字段特征用例与接口检查。`rvv`（启用显式 RVV）编译全部 16 份源文件，其中两项索引读取测试共用一份源码[^source]<sup>,</sup>[^make-guide]。
- 测试数据与读回助手来自 `test/include/`。按标签加载用例直接使用 PCL 字段特征和读取原语。从补丁构建点字段接口时，两侧的测试读 `pcl-overlay/common/include/`，`TOPIC_VERSION=pcl` 直接读所选 PCL。生成配置和 GoogleTest 来自支撑安装[^source]。[点字段补丁](../../../../../topic/common/rvv-point-kernel/patch/README.md) · [索引加载测试](test/src/case/test_indexed_load3.cpp.md)
- `list-tests` 列出运行用例的源文件。`verify` 默认在两个驱动中各跑两项特征检查，并在 `rvv` 驱动中跑十四项读写检查。填写 `TEST_FILTER` 后，从 `rvv` 驱动筛选，匹配为空时验证失败。可[按行为选择单项测试](../../../../../topic/common/rvv-point-kernel/doc/test-command.md#按行为选择)[^source]。

**性能程序**

- `list-benches` 从 `perf/src/bench_*.cpp` 列出 ID。`perf-build`、`perf-check`、`perf-asm` 分别把 `BENCH` 转成程序名 `bench_<ID>`，将 `build`、`verify`、`asm` 交给子 Make，沿用同一 `RUN_ID`[^source]<sup>,</sup>[^bench-build]。
- 只测普通读写时， `build` 和 `verify` 交给所选 `BENCH` 的普通读写程序。比较普通循环与向量读写时，显式侧读补丁生成的头，普通侧编译已有的 C++ 循环。性能验证覆盖实际写回和读取的字段。[^source]
- `perf-summary` 从 `SAMPLE_FILE` 读取逐行 JSON，按 `compiler-auto-vec` 基线与 `field-wise`、`segment` 两个候选汇总。采集和离线查看由 `board.mk` 提供[^source]<sup>,</sup>[^board-build]。

## 参考资料

[^source]: [主题 Makefile 的源文件集合、验证与子 Make](../../../../../topic/common/rvv-point-kernel/Makefile)
[^make-guide]: [共享 Make 构建规则的教程](../../../../topic/topic-make/build.md)
[^bench-build]: [性能程序的构建与检查](perf/mk/bench.mk.md)
[^board-build]: [板卡采集与离线目标](perf/mk/board.mk.md)

## 补充研究入口

`access-*` 选择独立矩阵、公开平面或实际近邻捕获程序。既有四个 BENCH 的列表及入口沿用原规则。[构建](perf/mk/access_build.mk.md) · [实验流程](perf/mk/access_workflow.mk.md)
