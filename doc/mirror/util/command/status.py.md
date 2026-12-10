# 独立状态输出

## 发出一条状态

- 构建脚本用本工具显示预先判定的状态、阶段、对象和一句细节。在已[安装终端库](../../../topic/console/tutorial.md#工作台安装)的工作台根运行，以下命令显示 `[OK]`，阶段为 `build`，对象为 `sample`，细节为 `completed`[^status-tool]<sup>,</sup>[^build-adapter]。

```bash
.venv/bin/python util/command/status.py ok build sample --detail completed
```

- `fail` 也可以作为显示状态。只要成功打印状态，程序就返回 0。使用状态工具的脚本负责返回实际构建或检查的退出码。参数或配置错误返回 2[^status-tool]。

## 显示路径

- `--path` 指定细节为一个路径。`main()` 用共用终端对象整理工作台内的路径，传入 `--path` 时优先显示该路径[^status-tool]<sup>,</sup>[^console-fields]。

```python
        detail = console.path(args.path) if args.path else args.detail
        console.status(args.status, args.phase, args.label, detail)
```

- 在根目录运行以下命令，细节显示为 `log/topic`。输出沿用工作台的配色与路径约定[^console-policy]。

```bash
.venv/bin/python util/command/status.py info build sample --path log/topic
```

## 参考资料

[^status-tool]: [独立状态工具及参数解析](../../../../util/command/status.py)
[^build-adapter]: [Bash 构建适配的状态调用](../../../../util/env/command.sh)
[^console-fields]: [共用终端显示配置](../../../config/console.md)
[^console-policy]: [状态行的输出约定](../../../topic/console/tutorial.md#工作台输出约定)
