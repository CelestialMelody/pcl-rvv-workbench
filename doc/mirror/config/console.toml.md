# 工作台终端显示配置

## 读取与生效

- 命令执行器和状态工具启动时共用 `load_console()`。未通过 `--config` 或 `WB_CONSOLE_CONFIG` 指定文件时，加载工作台的 `config/console.toml`。默认文件缺失时使用终端库内置设置。配置只影响随后启动的工具[^console-config]<sup>,</sup>[^command-runner]<sup>,</sup>[^status-tool]。

## 调整等待延迟

- 文件中的 `[progress]` 段启用进度显示，等待延迟当前为 0.5 秒。以下是该段开头[^console-config]。

```toml
[progress]
enabled = true
delay_seconds = 0.5
```

- 若将 `delay_seconds` 改为 `1.0`，下次执行有等待动画的命令时，可重绘终端上的首次等待显示延后到约 1 秒。短于该延迟的命令直接显示完成状态。配色、覆盖优先级和校验集中见终端显示配置[^console-fields]<sup>,</sup>[^console-guide]。

## 参考资料

[^console-config]: [工作台终端显示覆盖文件](../../../config/console.toml)
[^command-runner]: [命令执行器的配置选择](../util/command/run.py.md#配置校验与预览)
[^status-tool]: [共用配置的独立状态工具](../util/command/status.py.md)
[^console-fields]: [显示配置字段、默认行为与覆盖顺序](../../config/console.md)
[^console-guide]: [等待动画与进度更新](../../topic/console/tutorial.md#状态与进度)
