# recognition 的 RVV 静态筛选

## 筛选结果

| 分类 | 候选项 | 函数定义数 |
| --- | --- | --- |
| [推荐优化](recommended.md) | 41 | 41 |
| [暂缓优化](deferred.md) | 5 | 5 |
| [不做优化](not-planned.md) | — | 794 |
| 合计 | 46 | 840 |

[逐文件覆盖](coverage.md) · [优化待办](todo.md) · [整库汇总](../README.md)

## 版本与范围

按[模块构建清单](https://github.com/PointCloudLibrary/pcl/blob/24cd10c25/recognition/CMakeLists.txt)核对 PCL `24cd10c25` 的 70 个文件、840 个定义，目标为 RV64 Linux 单核 RVV 1.0。

包含模板匹配、形状模型、投票与验证，排除 3rdparty 下的依赖。

SSE2 模板累加只作参考。

## 适用条件

以模态梯度与量化图等路径为检查对象，先验证普通分支的结果，再看完整调用能否摊薄分流和数据整理。

仅对类型、跨度和别名可判定的输入启用批处理，回调、原地写入或重叠访问未证实等价时保留原路径。

不预设 VLEN、自动向量化覆盖或浮点容差，公共基线与数学函数条件见[整库说明](../README.md#验证边界)。

## 分析导航

- [描述子最近中心](analysis/cluster-search.md)
- [形状模型描述子距离](analysis/descriptor.md)
- [人脸样本与节点统计](analysis/face.md)
- [模态梯度与量化图](analysis/gradient.md)
- [一致性分组与场景投票](analysis/grouping.md)
- [模态掩码与扩散](analysis/mask.md)
- [遮挡筛选与模型点变换](analysis/occlusion.md)
- [隐式形状模型](analysis/shape.md)
- [模板响应与匹配](analysis/templates.md)
- [识别假设的覆盖评分](analysis/votes.md)
