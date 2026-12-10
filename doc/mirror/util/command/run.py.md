# 外部命令执行

## 实时输出与日志

- Bash 构建脚本和主题 Make 规则把程序及其参数列表（argv）交给 `run.py`。在已[安装终端库](../../../topic/console/tutorial.md#工作台安装)的工作台根运行下例，终端先显示 `sample`，再显示 `[OK]`。`log/command-demo/sample.log` 保存子进程的纯文本输出[^runner]<sup>,</sup>[^bash-adapter]。

```bash
.venv/bin/python util/command/run.py --phase test --label sample \
  --echo --log log/command-demo/sample.log -- python3 -c 'print("sample")'
```

- `--` 后的参数直接交给程序，原有参数边界保留。管道和重定向等 Shell 语法需要显式传给 Shell。`--cwd` 指定子进程的工作目录，日志路径由启动命令执行器的进程解释。省略 `--echo` 时，成功命令默认只显示结果行[^runner]。
- `run_command()` 在独立进程组里启动子进程，将 stdout（标准输出）和 stderr（标准错误）合并。读取线程按数据块解码并清除 ANSI（终端控制）序列，主线程负责输出和写日志。子进程退出或命令被中断时清理同组后代，后台进程持有管道时也能结束读取[^runner]<sup>,</sup>[^run-guide]。

## 退出状态

- `run_command()` 返回退出状态及墙钟时间，命令行入口传回该状态。程序正常退出时沿用其退出码，由信号结束时用 `128 + 信号编号`。运行器收到 SIGINT 或 SIGTERM 时分别返回 130 或 143，并显示 `[WARN]`。启动程序或打开日志发生系统错误时返回 127。参数或配置出错时返回 2[^runner]。
- 失败时显示退出码、命令及捕获到的输出。用 `--hint` 补充处理提示，有日志时显示其位置。输出流与状态格式见终端输出规范[^runner]<sup>,</sup>[^console-policy]。

## 配置校验与预览

- `load_console()` 按 `--config`、`WB_CONSOLE_CONFIG`、工作台默认文件的优先级选择配置。`main()` 在成功读取配置后执行以下分支[^runner]<sup>,</sup>[^console-fields]。

```python
    if args.check_config:
        return 0
    if args.dry_run:
        print(shlex.join(command))
        return 0
```

- `--dry-run` 将 argv 打印为便于复制的命令，保留 `sample text` 作为一个参数。预览阶段不会启动子程序或创建日志。

```bash
.venv/bin/python util/command/run.py --phase test --label sample \
  --dry-run -- printf '%s\n' 'sample text'
```

- `--check-config` 只读取显示配置，成功时以 0 退出。该模式可省略子程序。

```bash
.venv/bin/python util/command/run.py --phase test --label sample --check-config
```

## 参考资料

[^runner]: [命令执行、日志、预览与进程组清理](../../../../util/command/run.py)
[^bash-adapter]: [Bash 构建脚本的命令适配](../../../../util/env/command.sh)
[^run-guide]: [子进程输出从字节到日志的过程](../../../topic/console/tutorial.md#从字节到日志)
[^console-policy]: [终端输出及状态规则](../../../topic/console/tutorial.md#工作台输出约定)
[^console-fields]: [终端配置优先级、默认值与校验](../../../config/console.md)
