# 板端与离线目标

[原文件](../../../../../../../../topic/common/rvv-math/exp/perf/mk/board.mk) · [运行步骤](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md)

根目标 check-board 和采集阶段通过 BOARD_GUARD 运行，构建在外。按命令页传共用锁和 BOARD_GLIBC_ROOT。board-benchmark 先冻结计划，再构建、反汇编和采集。离线命令用 LOG_ROOT、TOPIC 与 RUN_ID 找回记录。

```make
check-board:
	@$(BOARD_GUARD) $(board_cmd) check $(board_connection) $(PREVIEW_OPTION)
```

## 更名后复核

日常入口使用 `TOPIC=common/rvv-math/exp`，标准库单精度符号仍为 `expf`。只有[读取更名前的批次](../../../../../../../../topic/common/rvv-math/exp/doc/run-command.md#读取更名前的批次)时指定旧 BENCH。工作流保留原始 topic 和 benchmark 校验，展示沿用现行配置，不允许用旧标识采集或发布。
