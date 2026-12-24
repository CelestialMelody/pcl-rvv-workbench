# 板卡采集入口

主题的板卡和离线目标由本片段定义。采样前建立新批次并构建该批的两份程序，再把冻结的计划交给共用采集器。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/mk/board.mk)

## 编译日志和运行编号

```make
board_build_root = $(call root_path,$(BUILD_ROOT))/board/$(RUN_ID)
board_build_log = $(board_log_root)/$(RUN_ID)/board/build
```

- 本批次的副本、编译记录和反汇编跟着 `RUN_ID` 保存。
- 相同编号的 `board/` 下有原始样本和汇总。
- 各版本的批次放在 `release-series/<版本>/` 下，避免重用旧编号的最近采样指针。
- `report-detail` 从选中批次的样本重算。
- 选择当前默认版本时，`plot` 可以导出正文图和脱敏简报。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#回看报告与重绘)

- 当前已接入的整云与索引子集分流实现可在两类任务上通过 `PUBLISH_REPORT=1` 导出正式报告附件。历史版本重绘保存到对应运行目录。

离线目标通过 [`board_replay`](../../../../../../mk/env.mk.md#离线命令的版本参数) 区分调用方指定的 `TOPIC_VERSION` 和主题默认值。只给运行号时，在支持的版本目录中查找唯一批次。重号时指定版本再查。
