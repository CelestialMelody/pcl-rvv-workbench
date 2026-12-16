# 板卡证据与结果展示

board.mk 通过本文件为共用采集器配置点型标题、样本约束和结果呈现。编译证据核对实现头依赖，再从已校验的样本生成耗时与配对比值[^source]。

简报先列出计算方式，再保留构建参数供复核。例如，先作坐标差再投影和先投影再相减都使用双精度累加，读者可从 `implementation` 区分建行顺序。直接编译 PCL 时，简报注明源码来源。

```python
record_dependency(args.build_dir, run, "compiler-auto-vec", unit,
                  (args.pcl / public, args.pcl / impl))
record_dependency(args.build_dir, run, "rvv", unit,
                  (args.pcl / public, vector_source / impl, traits))
```

普通路径的实现头来自 PCL。候选向量构建读取本批副本，直接构建读取指定的 PCL 源码树。每次调用的微秒数由每点对纳秒数乘以点对数后除以 1,000 得到。默认图左侧离散显示 63、64、65 对，右侧按实际规模展示趋势。两侧重复的 65 对点使用同一组中位数和上下界。详版另外显示板卡、向量位宽、批次及采样条件。[复跑入口](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/doc/run-command.md#复算同一批样本)

## 参考资料

[^source]: [原文件](../../../../../../../../topic/registration/point-to-plane-lls/estimate-rigid-transformation/perf/util/workflow.py)
