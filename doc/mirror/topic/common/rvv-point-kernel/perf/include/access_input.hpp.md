# 输入点号与真实回放

- `Request` 将采样组、任务、顺序、原云点数与方法传给同一程序。访问数 M 单独指定，原云 N 和 M 可以不同。
- `make_ids` 复用首轮点号生成。恒等列表为 0 到 M−1，乱序使用 12345 种子的原云全排列前 M 项，步长16和奇数索引用独立公式。直接遍历无需索引表。
- `NeighborTrace` 读取小端文件的 XYZ 点和 PCL 实际返回的邻居与查询点号，核对文件长度及点号范围。

[原文件](../../../../../../../topic/common/rvv-point-kernel/perf/include/access_input.hpp)
