# 法线平面计数的板卡工作流

主题 Make 将 `TOPIC`、`BENCH` 和 `COUNT_VERSION` 传给本脚本。脚本沿用共用采集与汇总流程，为相应任务收集两侧构建命令、头依赖和源码校验值，并按输入核对内点数和累加值。[脚本源码](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/perf/util/workflow.py) · [运行命令](../../../../../../../../topic/sample_consensus/normal-plane/count-within-distance/doc/run-command.md#新建板卡采样)

```python
expected = (size + (benchmark != "nan-tail")) // 2
```

例如 17 项中，正常任务和给定角度任务都应为 9，末项 NaN 为 8。采样完成写入 `sample.jsonl`、`context.json` 和 `summary.json`。脚本核对计数头和数学头的实际来源。六个任务都从 RVV 对象的 `.o.d` 核对所选 PCL 的 `rvv_point_traits.h`、`rvv_point_load.h` 和 `impl/rvv_point_load.hpp`。批次上下文记录 `count_version` 及源码、补丁的校验值。`source_sha256` 中的 `pcl_point_load` 和 `pcl_point_load_impl` 分别对应加载声明与实现。可用 `BENCH` 和 `RUN_ID` 查询指定批次。[报告与绘图](presentation.py.md)

输入检查从 `presentation.BENCHMARKS` 取得六个任务键。标题由报告和绘图各自读取，改标题不改变输入选择。

[离线校验](../../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `build.count_version`，与请求的 `COUNT_VERSION` 核对。
