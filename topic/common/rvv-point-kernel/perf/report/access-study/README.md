# 点字段输入条件与配对统计

首轮数据与补充实验的完整统计逐批独立保留。时间按 ns/点，球模型历史表按 ms/次。每个比值由同轮总耗时计算，表中包含中位数、最小/最大值和胜负轮数。交叉表显式列出同轮分子与分母场景，补测记录单独列出。

[正式报告](../../../../../../doc/topic/common/rvv-point-kernel/report.md#首轮两种索引顺序) · [复跑入口](../../../doc/run-command.md)

## 统计表索引

| 范围 | 实测表 |
|---|---|
| 首轮 | [索引主测](prior-indexed.tsv) · [补测](prior-supplement.tsv) · [球模型](prior-sphere.tsv) |
| 直接及索引 | [直接](direct.tsv) · [交叉索引](cross-index.tsv) · [跨场景配对](cross-paired.tsv) |
| 不同原云及字段 | [固定访问数](nm-all.tsv) · [多字段](multi.tsv) · [近邻回放](real.tsv) |
| 普通平面 | [公开计数](plane.tsv) |
| 独立复测 | [各方法](repeat.tsv) · [跨场景](repeat-cross.tsv) |

`N` 为原云点数，`M` 为访问数。每点耗时等于总纳秒数除以 M 和计时遍数。`comparison` 按分子/分母列出方法，`median`、`min`、`max` 取同轮耗时比的中位数与观测端点。比值大于 1 计入 `denominator_wins`，小于 1 计入 `numerator_wins`。跨场景表用 numerator 和 denominator 两侧的顺序与原云大小定位，wins 表示分母获益。公开表省略运行编号。
