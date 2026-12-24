# 板卡采集和离线入口

该 Make 片段处理 check-board、board-benchmark 和 report、plot 等回看入口。采集前创建本批目录，按同批编号保存版本和构建文件[^source]。

```make
board_plan = --sizes $(call sh_quote,$(BOARD_SIZES)) --rounds $(call sh_quote,$(BOARD_ROUNDS)) \
  --iterations $(call sh_quote,$(BOARD_ITERATIONS)) --warmup $(call sh_quote,$(BOARD_WARMUP))
```

采集器读取该计划并向板端顺序发送任务。切换 `BENCH` 时使用新的批次，回看时用相同的配对任务、版本与 `RUN_ID`。`LLS_CURRENT_VERSION` 指定的版本可以用 `plot` 导出正文图与脱敏简报，单精度分块累加的图版随其原始批次保留。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#在板卡上计时)

加入求解检查、扩宽累加和先投影的三种实现（`v2` 至 `v4`）将板卡结果按 `mixed-series/<version>/` 隔离，防止旧编号的同名批次进入当前报告。最初的单精度分块累加实现（`v1`）沿用首轮目录。索引实现（`v5`）同样有独立 `mixed-series/v5/` 批次目录，直接按索引重算的批次位于 `mixed-series/v6/`。

离线目标通过 [`board_replay`](../../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `TOPIC_VERSION` 和主题默认值。只给运行号时，在支持的版本目录中查找唯一批次。重号时指定版本再查。

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/mk/board.mk)
