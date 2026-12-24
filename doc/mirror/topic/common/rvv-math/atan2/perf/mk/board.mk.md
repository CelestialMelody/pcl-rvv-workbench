# 板卡与离线目标

[原文件](../../../../../../../../topic/common/rvv-math/atan2/perf/mk/board.mk) · [运行入口](../../../../../../../../topic/common/rvv-math/atan2/doc/run-command.md)

board-benchmark 先登记计划并编译，再在 BOARD_GUARD 下采集。print-run-dir 与 report 根据相同的 RUN_ID 和日志根定位样本。

```text
board_plan = --sizes $(call sh_quote,$(BOARD_SIZES)) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
```
