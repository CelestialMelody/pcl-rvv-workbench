# 采集状态、运行编号与离线复核

**从计划到完整记录**

1. `begin()` 校验计划并独占创建 `<run_id>/board/`。把任务、版本、规模和遍数写入 `context.json`，标记 `building`，再更新所选版本的最近一次批次指针[^source]<sup>,</sup>[^make]。
2. `collect_run()` 要求状态为 `building` 且本次测量参数与初始计划一致。读取报告文案、保存两侧的编译与链接命令，把状态置为 `collecting`，再调用主机采集器[^source]<sup>,</sup>[^collector]。
3. 读取 `sample.jsonl` 的原始顺序，生成配对汇总，校验规模、轮号和遍数。`summary.json` 和 `report.txt` 生成后，将 `complete` 写入上下文。构建或采集阶段失败时，仍可从同一编号找到失败记录[^source]<sup>,</sup>[^make]<sup>,</sup>[^output]。

**离线读取**

- `print-run-id` 与 `print-run-dir` 定位指定编号或最近一次尝试。报告和绘图入口读取完成态的记录，从样本复算并与 `summary.json` 比对。只有两者一致，才重印报告或生成图[^source]<sup>,</sup>[^presentation]。
- 已保存的完整记录可[按编号查看报告](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)。显示文案来自本次调用时的配置，统计值由同一批样本复核[^guide]。
- 发布时从实板批次的同一份汇总生成脱敏简报和论文版 PNG，按上下文中的任务名保存。[发布板卡证据](../../../../../../output/perf.md#发布板卡证据)

**显式研究样本的归属**

- 研究运行可在上下文中声明 `indexed_input`，其中含点型、记录大小、对齐、坐标偏移、索引顺序、种子和每档实际点号文件的摘要。
- 复算样本时逐条对照输入归属和点号摘要，再核对三种方法的同轮配对。旧记录沿用原有上下文。

[离线校验](../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `topic_version`，与请求的 `TOPIC_VERSION` 核对。

## 参考资料

[^source]: [编号、采样状态和离线复核的命令入口](../../../../../../../topic/common/rvv-point-kernel/perf/util/workflow.py)
[^make]: [板卡 Make 目标如何串联登记、构建和采集](../mk/board.mk.md)
[^collector]: [主机连接、轮换与样本写盘](../../../../../util/lib/python/perf/board.py.md)
[^output]: [样本及汇总字段](../../../../../../output/perf.md)
[^presentation]: [从任务文案和统计数据生成报告和图](presentation.py.md)
[^guide]: [最近一次尝试与历史结果的区别](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)
