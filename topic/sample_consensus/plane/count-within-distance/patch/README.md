# 普通平面计数候选补丁

以当前 PCL 普通平面源码为基础，独立迁移公开计数所需的模板声明和循环。采用向量系数版本的 `distRVV_f32m2`，现有标量系数重载继续供法线模型调用。索引分流使用已提交的字段读取和布局助手。

| `TOPIC_VERSION` | 实现与目的 | 效果 |
| --- | --- | --- |
| `v0` | 普通 C++ 计数，允许编译器自动向量化 | 在构建副本恢复接入前基线 |
| `pcl` | 直接编译当前 PCL 的已接入源码 | 实际接入复验 |
| `v1` | 原向量系数与逐字段索引读取，XYZ 先累加，残差扩宽后与原 double 阈值比较 | [声明](v1/sac_model_plane.h.patch) · [实现](v1/sac_model_plane.hpp.patch) |
| `v2` | 在入口向上转换阈值，批内单精度比较，沿用 V1 的读取与点积 | [声明](v2/sac_model_plane.h.patch) · [实现](v2/sac_model_plane.hpp.patch) |
| `v3` | 采用公共索引分段/逐字段分流，保持修正后的计算和恒等块跨步 | [声明](v3/sac_model_plane.h.patch) · [实现](v3/sac_model_plane.hpp.patch)，已接入 PCL 并提交 |

V1 保留原计数循环结构，修正抵消和阈值窄化。原先从 d 累加、就近转换阈值的实验仍在报告中标为历史版本。各版本的两份补丁均相对于 V0 独立生成。等差索引运行时跨步读取的试验已归档，保留[测量分析](../../../../../doc/topic/sample_consensus/plane/count-within-distance/report.md)中的决策依据。V3 在符合布局、索引宽度和字节偏移条件的输入上分批计算完整计数，临界判据也由向量比较与掩码计数处理。合理的浮点舍入差异由测试量化。[实现与数值依据](../../../../../doc/topic/sample_consensus/plane/count-within-distance/tutorial.md)

Make 通过 `TOPIC_VERSION` 在独立头文件副本应用补丁。若要在当前基线的隔离 PCL 副本审查接入补丁，从工作台路径设置 `WORKBENCH_ROOT`，并设置 `PCL_COPY` 为副本路径。

```bash
patch_dir="$WORKBENCH_ROOT/topic/sample_consensus/plane/count-within-distance/patch/v3"
git -C "$PCL_COPY" apply --check --whitespace=error-all \
  "$patch_dir/sac_model_plane.h.patch" "$patch_dir/sac_model_plane.hpp.patch"
```

[当前运行命令](../doc/run-command.md) · [成果与接入建议](../../../../../doc/topic/sample_consensus/plane/count-within-distance/report.md)
