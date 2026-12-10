# 板卡采样进度文案

**方法名和完成数**

- `make board-benchmark` 在主机进入采集时读取主题的 `perf/config/progress.toml`。当前配置借用跨步加载的三个函数名作为显示标签，四项 xyz 测量共用这份配置。标签对应采样方法键[^progress-config]<sup>,</sup>[^collector]。
- 主机在发出每个请求前更新方法、点数和轮号。样本校验通过并写入 `sample.jsonl` 后，才增加完成数。日志与样本记录原始方法键[^collector]。

| 采样方法键 | 当前显示名 |
| --- | --- |
| `compiler-auto-vec` | `load_xyz_auto` |
| `field-wise` | `load_xyz_fields` |
| `segment` | `load_xyz_segment` |

**改名示例**

- 若希望逐字段方法统一显示为 `Fields`，可以将对应键的值改为下例。开始下一次采集时，这一方法的行会显示 `Fields points=262144 repetition=1/6`（格式示意）[^collector]。

```toml
field-wise = "Fields"
```

- 缺少某个键或整个文件时使用采样方法名。未知键、空标签和无法解析的配置在采样前报错。旋转器、进度条、重绘列宽和配色由终端配置控制[^collector]。 [终端显示配置](console.md)

## 参考资料

[^progress-config]: [主题配置中的三个显示名](../../topic/common/rvv-point-kernel/perf/config/progress.toml)
[^collector]: [主机采集器的标签读取、请求顺序及写盘](../../util/lib/python/perf/board.py)
