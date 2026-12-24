# 从创建运行目录到离线重绘


[查看原文件](../../../../../../../../topic/common/rvv-math/log/perf/mk/board.mk) · [运行与核对](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md)

board-benchmark 预留批次，另建对象目录并反汇编，再进入采集。BOARD_GUARD 仅包住预检或采集，编译不占板锁。报告和图由同一脚本读取指定批次。

```
@$(BOARD_GUARD) $(board_cmd) collect $(board_store) --run-id $(call sh_quote,$(RUN_ID)) \
```

`begin` 先记录条件。若重新构建失败，`build-failed` 记录状态。进入 `collect` 才部署并轮换采样，完整性校验通过后才允许离线报告。若某轮缺少方法，应保留该目录并另取编号采集，不能从其他批次补一行。

[继续阅读 perf/util/workflow.py](../util/workflow.py.md)

## 更名后复核

日常入口使用 `TOPIC=common/rvv-math/log`，标准库单精度符号仍为 `logf`。只有[读取更名前的批次](../../../../../../../../topic/common/rvv-math/log/doc/run-command.md#读取更名前的批次)时指定旧 BENCH。工作流保留原始 topic 和 benchmark 校验，展示沿用现行配置，不允许用旧标识采集或发布。
