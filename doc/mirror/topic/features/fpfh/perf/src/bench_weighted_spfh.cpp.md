# 加权入口的核对与计时

程序使用 `--check [B1 B2 B3 ORDER]` 选择输入，省略参数时保留三段各 11 箱和倒序奇数行。`--measure` 可附加相同四项配置，用于已绑核的实板进程。每条样本包括 `bins`、`row_order`、双精度数学参考及普通浮点公式参考的最大绝对误差和下标。

程序直接包含 `pcl/features/impl/fpfh.hpp`，由头文件搜索路径选择源码或补丁副本。为复现历史计时方式，程序显式实例化公开成员。`noipa` 限制 GCC 跨过程优化，避免普通侧的计时循环直接调用 `weightPointSPFHSignatureStandard`。`hidden` 将实例留在本程序。RVV 侧另保留普通回退成员，供[反汇编检查](../util/inspect_binary.py.md)。

两份预期直方图分别由[双精度数学参考](../include/weighting_data.hpp.md)和[普通浮点参考](../../test/include/weighting.hpp.md)计算。

计时从 `timer.elapsed_ns(iterations, invoke)` 开始，调用公开入口完成分流、检查、清零、加权和归一化。输入构造、预热及前后逐箱核对在计时区间外。

[源码](../../../../../../../topic/features/fpfh/perf/src/bench_weighted_spfh.cpp) · [运行与检查](../../../../../../../topic/features/fpfh/doc/run-command.md)
