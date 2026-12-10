# 法线平面计数的板卡工作流

主题 Make 将 `TOPIC`、`BENCH` 和 `COUNT_VERSION` 传给本脚本。脚本沿用共用采集与汇总流程，为相应任务收集两侧构建命令、头依赖和源码校验值，并按输入核对内点数和累加值。[脚本源码](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/workflow.py) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#新建板卡采样)

```python
expected = (size + (benchmark != "nan-tail")) // 2
```

例如 17 项中，正常任务和给定角度任务都应为 9，末项 NaN 为 8。采样完成写入 `sample.jsonl`、`context.json` 和 `summary.json`。脚本核对计数头的实际来源，并验证 RVV 模式从所选 PCL 源码读取字段特征和数学头。批次上下文记录 `count_version`、源码头及补丁的校验值。可用 `BENCH` 和 `RUN_ID` 查询指定批次。[报告与绘图](presentation.py.md)
