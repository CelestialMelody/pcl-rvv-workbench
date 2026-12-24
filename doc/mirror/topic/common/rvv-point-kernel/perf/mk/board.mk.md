# 板卡采集与离线查看的 Make 目标

**采集入口**

1. `check-board` 将本机的连接目标与可选核号传给工作流，查询板卡条件[^source]。
2. `board-benchmark` 按所选 `TOPIC_VERSION` 登记运行与采样计划，在 `BUILD_ROOT/board/<run_id>/` 下调用 `perf-asm` 构建两份程序和导出反汇编，再把程序位置与同一份计划交给采集入口。编译失败时登记失败状态[^source]<sup>,</sup>[^workflow]。
3. 用 `DRY_RUN=1` 预览计划、构建和采集命令。非空 `BOARD_SIZES` 转为 `--sizes`，留空时传入二次幂指数范围[^source]。[预览命令](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#检查与调整采样计划)

**查看已有运行**

- `report`、`report-detail` 和 `plot` 读取主机记录。`report-detail` 给同一个 `report` 子命令加上 `--detail`。
- `print-run-id`、`print-run-dir` 定位运行。传入显式 `RUN_ID` 时使用该编号，省略时查所选版本的最近一次尝试。具体步骤见[按编号查看报告](../../../../../../../topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)[^source]<sup>,</sup>[^workflow]。

离线目标通过 [`board_replay`](../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `TOPIC_VERSION` 和主题默认值。只给运行号时，按批次记录的版本回看。

## 参考资料

[^source]: [板卡目标和采样参数的 Make 展开](../../../../../../../topic/common/rvv-point-kernel/perf/mk/board.mk)
[^workflow]: [运行编号、构建记录和离线校验](../util/workflow.py.md)
