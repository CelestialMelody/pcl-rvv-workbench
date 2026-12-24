# 板卡样本校验和报告

板卡 Make 片段把任务和版本交给本文件。文件检查对象的头依赖与构建选项，向共用 `BoardWorkflow` 提供本主题的计数约定、报告和画图数据。[原文件](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/perf/util/workflow.py)

## 逐样本核对写出量

```python
return blocks * (8 - min_level) + sum(
    level_at(blocks * 8 + lane) >= min_level for lane in range(tail))
```

每八点可用完整块的固定保留数。自定义点数有尾块时按实际出现的高度计数。子集通过同一索引生成规则和高度函数独立核算每档写回数，同时校验原云点数、访问数、前缀长度和两侧容量。配对汇总使用每点纳秒，报告和默认曲线乘以访问数再除以 1,000 得到微秒/次。[运行与核对](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#回看报告与重绘)

- 简报的候选名称来自该批次记录的版本。
- 当前实现的简报名称说明显式索引加载与独立的 Standard 实现。
- 直接源码复验核对所选 PCL 树中的实现头路径。[直接复跑](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#从已接入的源码复跑)

补丁版本的两个性能构建都核对所选重放声明与实现副本的依赖。直接源码的两个构建核对当前 PCL 的声明和实现头。当前整云与显式索引分流的普通侧调用独立的 `clipPointCloud3DStandard`。

## 展示配置

[重印与重绘](../../../../../../../../topic/filters/plane-clipper3d/clip-point-cloud3d/doc/run-command.md#修改展示配置)时，`load_report_text()` 校验[文案和表头](../config/report.toml.md)，`plot()` 读取[图例与轴单位](../config/plot.toml.md)。修改图例不改变同轮配对键。

[离线校验](../../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `build.topic_version`，与请求的 `TOPIC_VERSION` 核对。
