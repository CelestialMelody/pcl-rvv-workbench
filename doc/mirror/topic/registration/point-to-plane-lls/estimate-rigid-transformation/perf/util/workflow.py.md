# 板卡证据与结果展示

board.mk 通过本文件为共用采集器配置配对负载与点型标题、样本约束和结果呈现。编译证据核对实现头依赖，再从已校验的样本生成耗时与配对比值[^source]。

简报先列出计算方式，再保留构建参数供复核。例如，先作坐标差再投影和先投影再相减都使用双精度累加，读者可从 `implementation` 区分建行顺序。直接编译 PCL 时，简报注明源码来源。分块取对的两种实现按求解失败后的行为区分，分别使用迭代器重算和直接按索引重算。近退化负载支持连续和随机顺序。

```python
record_dependency(args.build_dir, run, "compiler-auto-vec", unit,
                  (args.pcl / public, args.pcl / impl))
record_dependency(args.build_dir, run, "rvv", unit,
                  (args.pcl / public, vector_source / impl, traits))
```

`check_outputs` 核对矩阵误差和同一规模各条样本的输入元数据，包括两片原云大小、访问顺序、有效比例及重复点号数。

普通路径的实现头来自 PCL。实现向量构建读取本批副本，直接构建读取指定的 PCL 源码树。每次调用的微秒数由每点对纳秒数乘以点对数后除以 1,000 得到。默认图左侧离散显示 63、64、65 对，右侧按实际规模展示趋势。两侧重复的 65 对点使用同一组中位数和上下界。详版另外显示板卡、向量位宽、批次及采样条件。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#复算同一批样本)

[离线校验](../../../../../../util/lib/python/perf/workflow.py.md#核对批次版本)读取 `context.json` 的 `build.topic_version`，与请求的 `TOPIC_VERSION` 核对。

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/util/workflow.py)

## 展示配置

[重印与重绘](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#修改展示配置)时，`load_report_text()` 校验[文案和表头](../config/report.toml.md)，`plot()` 读取[图例与轴单位](../config/plot.toml.md)。修改图例不改变同轮配对键。
