# 终端显示配置

**配置选择**

1. 直接运行 `run.py` 时，`--config FILE` 优先。否则读取 `WB_CONSOLE_CONFIG`。相对路径以工作台根目录为准[^command-runner]。
2. 未指定配置时，工作台尝试读取 `config/console.toml`。默认文件缺失时使用库内设置。显式选择的文件须存在[^command-runner]<sup>,</sup>[^workbench-config]。
3. 库从默认设置合并所写字段。同名 `[style]` 项整体替换，未填写的其他样式名沿用默认值。直接调用 `Console()` 或 `Config.load()` 也可使用内置设置[^library-config]。

**字段与效果**

- `display.color` 可取 `auto`、`always` 或 `never`，默认 `auto`。自动模式检查实际输出流、`NO_COLOR` 及 `TERM=dumb`。
- `display.fallback_columns` 是终端尺寸不可读时的列数，取正整数，默认 100。
- `display.verbose` 控制是否展示可选详情，默认 `false`。
- `progress.enabled` 启用等待与进度，默认 `true`。重绘要求 stderr（标准错误）连接可重绘终端。
- `progress.delay_seconds` 是静默到首次显示的延迟，默认 0.5 秒，可以设为 0。
- `progress.refresh_seconds` 是刷新间隔，默认 0.1 秒，须为正。
- `progress.bar_width` 是字符进度轨道的宽度，取正整数，默认 20。
- `progress.fill_style` 用于已填轨道，默认 `green`。
- `progress.muted_style` 用于余下轨道和标签，默认 `dim`。
- `[style]` 声明前景色 `fg`、加粗 `bold` 和暗色 `dim`。前景色用支持的色名或 `#RRGGBB`，后两项取布尔值。
- `[status]` 将 `ok`、`pass`、`warn`、`fail`、`info`、`run` 和 `skip` 映射到样式名。
- `[report]` 设置标题 `heading`、列标题 `column_header`、副标题及辅助线 `muted`，以及三种结果样式 `positive`、`negative` 和 `mixed`。

- 库默认用 `plain` 显示列标题和辅助部分，工作台配置将这两类都设为灰色 `muted`。彩色状态通过终端库生成控制序列。报告文件、重定向报告和捕获的子进程日志使用纯文本[^library-config]<sup>,</sup>[^workbench-config]<sup>,</sup>[^library-console]<sup>,</sup>[^command-runner]。

**把成功状态改成蓝色**

- 下面新增一个加粗的蓝色样式，只将 `ok` 状态指向它。启用配色的终端会以蓝色显示 `[OK]` 标记[^library-config]<sup>,</sup>[^library-console]。

```toml
[style]
blue_ok = { fg = "#3366dd", bold = true }

[status]
ok = "blue_ok"
```

- 显式配置读入失败、字段或值无效、引用不存在的样式时，入口会报错。可以先用 `run.py` 的 `--check-config` 检查临时覆盖文件。构建日志位置由构建包装的 `WB_BUILD_LOG_ROOT` 单独决定[^command-runner]<sup>,</sup>[^build-adapter]。
- 跨项目呈现由共享库的[终端接入技能](../topic/console/tutorial.md#终端接入技能)约定。工作台的输出流和日志见命令执行教程[^console-policy]。 命令返回值见[工作台退出码](../topic/console/tutorial.md#工作台退出码)。

## 参考资料

[^command-runner]: [工作台命令应用的显示配置与日志处理](../../util/command/run.py)
[^workbench-config]: [工作台默认的终端覆盖文件](../../config/console.toml)
[^library-config]: [固定版本的终端库默认值与配置校验](https://github.com/CelestialMelody/vecorge-console/blob/438b31f319a215cf140dffc00986b25abf3cc058/src/config.py)
[^library-console]: [固定版本的颜色选择、状态行与报告输出](https://github.com/CelestialMelody/vecorge-console/blob/438b31f319a215cf140dffc00986b25abf3cc058/src/console.py)
[^build-adapter]: [构建适配的日志目录和配置检查](../../util/env/command.sh)
[^console-policy]: [工作台终端输出规范](../topic/console/tutorial.md#工作台输出约定)
