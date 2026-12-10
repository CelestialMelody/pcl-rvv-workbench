# 板卡采样的方法显示名

**修改与生效**

- 主机采集器 `_load_progress_labels()` 在进入一次采集时读取该文件。每个键对应一个采样方法，值是发出请求前显示在进度行的标签。当前逐字段方法用下列文案[^source]<sup>,</sup>[^reader]。

```toml
field-wise = "load_xyz_fields"
```

- 将这个值改为 `"Fields"` 后，下一次采集的逐字段进度行用 `Fields` 开头，样本仍按方法键 `field-wise` 记录。键缺省时使用方法键显示。三种方法名及回退规则见采样进度约定[^reader]<sup>,</sup>[^fields]。

## 参考资料

[^source]: [主题进度配置](../../../../../../../topic/common/rvv-point-kernel/perf/config/progress.toml)
[^reader]: [主机读取标签和更新采样进度的位置](../../../../../util/lib/python/perf/board.py.md)
[^fields]: [采样进度的字段与改值示例](../../../../../../config/benchmark-progress.md)
