# 点字段实际输入矩阵

- 构建普通和显式 RVV 两份程序。通过请求中的场景和方法选择专门化热函数，实测始终使用实际执行的普通和 RVV 路径。
- 入口用 `XYZFields`、`NormalFields` 和单标签 `Fields` 的 `offsets` 分别与独立的 `offsetof` 成员位置比较，保留按成员取值的结果校验。
- `--check` 同时覆盖各点型全部规定规模、空值、批长边界和重复点号，另检查间隔布局自动分流。近邻数据用独立 `--check-case` 核对。
- `--indices` 导出实际点号；`--layout` 记录字段布局。计时输出独立的 JSON 样本，记录原云大小、访问数、方法、轮号、实际偏移摘要及总纳秒数。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/src/bench_access_matrix.cpp)
