# 公共终端与命令执行

**从一条命令开始**

- 在工作台根目录运行下例。命令应用负责执行，`vecorge-console` 负责呈现。`--echo` 把子程序输出转发到终端。[安装说明](#工作台安装)

```bash
.venv/bin/python util/command/run.py --phase test --label sample --echo -- python3 -c 'print("sample output")'
```

- 快速完成时，读者会看到两行。第一行来自子程序的 `print`，第二行由命令应用在取得退出状态后打印。`OK` 表示这条子命令退出零，业务检查由被运行的程序判定。

```text
sample output
[OK]   test     sample
```

## 工作台安装

- 在工作台根目录运行。主机需要 Python 3.11 或更新版本和 Git。`requirements.txt` 从上游固定提交安装终端库和绘图库。已有 `.venv` 时从第二行开始[^requirements]。

```bash
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python -c 'from vecorge_console import Console; Console().status("ok", "check", "package")'
```

- 最后一行验证终端库能否导入并输出 `[OK]   check    package`。Make 和 Bash 构建包装优先选工作台的 `.venv/bin/python`，也支持通过 `PYTHON` 选择解释器。使用自定义解释器时，依赖装在对应的 Python 环境[^make-defaults]<sup>,</sup>[^build-adapter]。

- 运行[绘图导入检查](../../config/benchmark-plot.md#安装绘图库)确认新旧绘图入口均可用。已有开发环境切换回固定提交时，按[核对安装来源](../../mirror/requirements.txt.md#核对安装来源)检查两个库的实际提交。

## 终端接入技能

- 通用呈现、失败诊断和项目验收由终端库源码仓库中的 `.agents/skills/vecorge-console/SKILL.md` 维护。将整个技能目录复制到调用项目的 `.agents/skills/`，从项目的 `AGENTS.md` 引用主文件[^library-repo]。
- 库的演示、配置示例和测试命令由库的使用文档维护。按[动手核对](#动手核对)查看工作台命令的实际输出。

## 工作台输出约定

- 状态行、失败摘要和 `--echo` 转发的文字写到标准输出。进度帧和参数错误写到标准错误[^command-runner]。构建阶段用 `build` 加包名和步骤，单步成功显示 `OK`，`verify` 最后一行的 `PASS` 表示这次目标通过。跨项目呈现约定由[终端接入技能](#终端接入技能)维护。
- 默认捕获子命令的输出。指定 `--log` 时保留完整的可见文字，失败时在终端显示首尾摘要。构建适配为各阶段选择日志目录。工作台用 `config/console.toml` 选择样式与进度设置[^console-config]<sup>,</sup>[^build-adapter]。
- 板卡采样在主机核对并写入一条样本后推进计数。主题提供进度标签与报告字段，完成后保存 `report.txt`。已有运行可[按编号回看报告](../../../topic/common/rvv-point-kernel/doc/run-command.md#回看已有报告)[^board-collector]<sup>,</sup>[^progress-text]<sup>,</sup>[^report-text]。

## 参数与配置

**传给子程序的三个参数**

1. 命令行解释器先处理引号。工具入口 `main()` 读取阶段 `test` 和对象 `sample`，取出分隔符 `--` 后面的内容[^command-runner]。
2. 本例得到的 argv（程序名与参数列表）有三个元素。含空格的 Python 表达式仍是第三个元素，子进程直接接收这个列表。需要解释管道等命令行语法时，调用方可以显式传入 `bash -c`。

```text
["python3", "-c", "print(\"sample output\")"]
```

- `main()` 的这段源码取出实际命令。仅检查配置时允许省略子程序。

```python
command = args.command[1:] if args.command[:1] == ['--'] else args.command
if not command and not args.check_config:
    parser.error('command is required after --')
```

**选择显示配置**

- `load_console()` 优先读取 `--config` 指定的配置，其次读取环境变量 `WB_CONSOLE_CONFIG`。显式指定的相对路径从工作台根目录解释。
- 省略选择时，入口读取 `config/console.toml`。该默认文件缺失时，`Config.load()` 使用库内默认值。显式指定的文件缺失或字段无效时，入口按参数错误退出[^command-runner]<sup>,</sup>[^console-config]。
- 配置文件只覆盖填写的字段。例如只写 `progress.enabled = false` 会关闭等待动画，其余字段采用库默认值。`Console` 持有这份配置、输出流和协调终端写入的锁。

**预览的结束位置**

- `main()` 先完成参数和显示配置检查，再执行以下分支。`--dry-run` 用 `shlex.join()` 把列表还原为可复制的命令。建日志目录、启动子进程都发生在后续的 `run_command()` 中。

```python
if args.check_config:
    return 0
if args.dry_run:
    print(shlex.join(command))
    return 0
```

## 从字节到日志

**建立管道**

- `run_command()` 将子程序的标准输出接到管道，并将其标准错误合入同一管道。读取线程按到达顺序接收文本。子程序单独建立进程组，运行器据此清理同组后代[^command-runner]。
- 子进程环境请求无色输出。读取线程继续清理已捕获文本中的终端控制序列。命令应用自身的配色由实际输出流和显示配置决定[^command-runner]。

```python
process = subprocess.Popen(command, cwd=cwd, env=child_env, stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, start_new_session=True)
reader = threading.Thread(target=read_output, daemon=True)
reader.start()
```

**一个字符或颜色指令横跨两次读取**

- 局部函数 `read_output()` 每次最多读取 8,192 字节。增量解码器保留未读完的 UTF-8 字符，下一块到达时继续解码。输出已刷新的半行也可以立即传递。
- 同一个 `AnsiFilter` 保存终端控制序列的解析状态。例如第一块以 `ESC[31` 结束，过滤器记住自己正在读颜色指令。第二块以 `mred` 开头时，`m` 结束指令，交给后续步骤的可见文字为 `red`。其他分支处理以 `ESC]` 开头的控制序列[^library-source]。
- 读取线程通过队列 `pending` 把文本交给主线程。一个只含控制序列的块可能得到空字符串，结束标记另用 `None` 表示。下面是 `read_output()` 的收尾部分。

```python
try:
    while chunk := process.stdout.read1(8192):
        pending.put(cleaner.feed(decoder.decode(chunk)))
    pending.put(cleaner.feed(decoder.decode(b'', final=True)))
finally:
    pending.put(None)
```

**同一块文本的去向**

- 回到开头的例子，主线程把 `sample output` 和换行存入 `captured`。失败时，命令应用能从这里取出诊断文本。
- 提供 `--log` 时，同一块文本还会写入日志并刷新。提供 `--echo` 时，文本交给 `Console.write()` 显示。这解释了示例的第一行来自哪里。

```python
captured.append(text)
if log_stream is not None:
    log_stream.write(text)
    log_stream.flush()
if echo and text:
    console.write(text)
```

## 状态与进度

**同一行上的文本与动画**

- 状态和转发的普通文本默认写标准输出（stdout）。活动进度写标准错误（stderr），该流连接真实终端、配置启用进度且终端支持重绘时才显示。仅重定向 stdout 时，stderr 仍可能显示动画[^library-source]。
- `Console.write()` 在锁内擦除当前进度行，再写普通文本，并从这次输出重新计算静默时间。文本停在半行或只收到回车时，刷新线程等这一行完整换行后再重绘[^library-source]。
- 本例通常在默认的 0.5 秒延迟内完成。有意在打印后等待 1.2 秒，就能在支持重绘的终端看到旋转器，默认每 0.1 秒刷新。离开进度上下文时，库停止刷新线程并擦除活动帧[^library-source]。

**已知总量与状态行**

- 仅知道当前操作时，`console.progress(label)` 显示等待。取得总量后可用 `update(total=...)` 切换到计数。板卡采集先更新当前方法的标签，收到、核对并保存样本后才将完成数加一[^library-source]<sup>,</sup>[^board-collector]。
- `Console.status()` 先按实际输出流宽度减一排版，再给状态标记着色。当前例子里，阶段列为 `test`，对象为 `sample`。重定向时保留完整单行。下面节选的是工作台依赖版本中的连续源码[^library-source]<sup>,</sup>[^requirements]。

```python
target = self._err if error else self._out
lines = (_status_lines(text, columns(target, self.config.display.fallback_columns) - 1)
         if is_tty(target) else [text])
if self.color_enabled(error=error) and lines and lines[0].startswith(marker):
    code = self.config.style[self.config.status[kind.lower()]]
    lines[0] = paint(marker, code) + lines[0][len(marker):]
```

- 调用方直接向终端写内容时，可以用 `with progress.pause():` 临时让出进度行[^library-source]。

## 调用接口

- 以下合成示例从工作台根读取 `config/console.toml`。任务假定有 54 条样本，调用方负责校验和保存，库接收更新后的累计完成数[^console-config]<sup>,</sup>[^library-source]。

```python
from vecorge_console import Config, Console

console = Console(Config.load("config/console.toml"))
with console.progress("collect samples", total=54) as progress:
    progress.update(label="points=1024 repetition=1/6")
    # 调用方校验并保存本条样本后，更新累计完成数。
    progress.update(done=1)
console.status("ok", "bench", "xyz samples")
```

- `activity` 设置活动名称。`delay_seconds=0` 可在支持重绘的终端立即显示首帧[^library-source]。
- 直接调用库时，状态或失败详情可用 `error=True` 写向标准错误。`format_status()` 和 `format_failure()` 分别生成无色状态行和详情行，可由调用方写入日志[^library-source]。
- 用 `Report`、`Table` 和 `Cell` 填入标题、上下文、字段和值。调用 `Console.report(report)` 显示报告，用 `Report.render()` 获取同版式的纯文本。报告可用 `subtitle`、`context_width`、`note_width` 和表头的 `header_right` 设置版式[^library-source]。

## 退出与中断

**子进程已退出，管道仍有写端**

1. 假设一个命令启动了后台进程，然后以 `7` 退出。运行器通过 `process.poll()` 可以读到这个状态，后台进程还可能持有管道写端，使读取线程继续等待。
2. 主线程在等队列时也检查直接子进程。发现它已经退出，就清理同一命令组的后代。写端全部关闭后，读取线程才能把结束标记放进队列[^command-runner]。

```python
if not group_finished and process.poll() is not None:
    terminate_group(process)
    group_finished = True
try:
    text = pending.get(timeout=.05)
except queue.Empty:
    continue
if text is None:
    break
```

3. `terminate_group()` 先发送 `SIGTERM` 请求组内进程收尾，用 `killpg(..., 0)` 检查组是否仍存在。经过 0.5 秒仍存在时再发送 `SIGKILL`。直接子进程原来的退出状态由 `wait()` 取回，示例最终仍返回 `7`。

**用户中断与最终结果**

- 运行器显式安装 `SIGINT`（用户中断）和 `SIGTERM`（请求终止）处理器，使 Bash 在后台启动它时也能进入同一条清理路径。中断分支在收尾期间忽略重复信号、清理命令组、等待读取线程并将剩余文本写入日志，最后关闭管道与日志、恢复处理器。
- 直接命令应用按退出原因显示结果。中断显示 `WARN` 并返回 `128 + 信号编号`，两个信号分别对应 `130` 和 `143`。正常退出零显示 `OK`。普通失败显示 `FAIL` 和实际命令，转交子命令退出码。
- 失败详情超过 40 行时显示前后各 20 行。指定的日志保留完整的可见输出。`CommandResult` 中的耗时覆盖进程启动、输出处理和收尾，是使用者观察到的等待时间[^command-runner]<sup>,</sup>[^library-source]。

## 工作台退出码

| 观察的入口 | 看到的退出值 |
| --- | --- |
| Python 命令运行器 | 子命令正常退出时原样传递，成功为 `0`。参数或显示配置错误为 `2`，命令无法启动或日志无法打开等系统错误为 `127`。成功的预览与配置检查为 `0`。 |
| 运行期间的信号 | 运行器接到 `SIGINT` 或 `SIGTERM` 后清理进程组，分别返回 `130`、`143`。子命令由信号终止时返回 `128 + 信号编号`。 |
| Bash 构建适配 | 输入或显示初始化出错返回 `2`。进入执行阶段后，`0`、`130`、`143` 原样传出，其他非零退出值映射为 `1`，包括子命令返回的 `2`。 |
| GNU Make | 配方失败时 Make 自身返回 `2`，诊断中的 `Error N` 是该条配方命令的返回值。逐层追查时结合阶段日志。 |

- 例如子命令退出 `7`，直接调用 Python 运行器看到 `7`，经 Bash 构建适配看到 `1`，从失败的 Make 目标看到 `2`[^command-runner]<sup>,</sup>[^build-adapter]。

## 构建脚本接入

**从构建阶段到子命令**

- Bash 的 `run_command()` 取出首个参数作为阶段，`shift` 后的 `"$@"` 将原来的程序及各参数分开交给 Python。以 `pcl-riscv` 的 `configure` 阶段为例，状态行的阶段是 `build`，对象是 `pcl-riscv/configure`[^build-adapter]。
- 真正执行时，每个阶段得到递增的日志编号，默认写入 `log/build/<package>/<run_id>/<NNN>-<phase>.log`。初始化计算目录名，Python 打开日志时创建目录。预览则传入 `--dry-run`。
- PCL 与六项依赖先加载 `common.sh`，由 `wb_init()` 检查参数与工具链并初始化输出。LZ4 和 zlib 直接加载 `command.sh`。两条路径使用相同的日志编号与信号转发[^build-common]<sup>,</sup>[^build-adapter]。

**同一个失败在两个入口的退出码**

- Bash 在后台启动 Python 运行器，记录其进程号并等待。接到中断时，Bash 把信号转发给运行器，由运行器清理实际命令组。
- 直接运行的子命令返回 `7`，Python 入口返回 `7`。经过 Bash 构建阶段，调用者看到普通失败 `1`。构建适配的返回分支如下。

```bash
case "$result" in
  0|130|143) return "$result" ;;
  *) return 1 ;;
esac
```

- 初始化会先运行 `--check-config`。显示配置错误在启动实际命令前以 `2` 结束，真实子命令退出 `2` 则经过上面的普通失败分支。

## 动手核对

**从工作台根执行**

- 先运行 `make check-config TOPIC=common/rvv-point-kernel`。配置通过时可见 `[OK]   config   common/rvv-point-kernel`。下面分别观察实时转发、预览和失败。

```bash
.venv/bin/python util/command/run.py --phase test --label sample --echo -- python3 -c 'import time; print("sample output", flush=True); time.sleep(1.2)'
.venv/bin/python util/command/run.py --phase test --label sample --dry-run -- python3 -c 'print("sample output")'
.venv/bin/python util/command/run.py --phase test --label sample -- python3 -c 'import sys; print("sample failure"); sys.exit(7)'
```

1. 第一条立即转发 `sample output`，在支持重绘的终端经历静默等待，最后显示 `OK`。
2. 第二条打印可复制的命令。可以核对其中的程序名及带空格的参数怎样保留分组。
3. 第三条显示 `FAIL`、实际命令和 `sample failure`。紧接着运行 `echo $?` 可以看到直接入口返回的 `7`。

- 调配色或进度可打开[终端显示配置](../../config/console.md)。检查失败传播或中断收尾时可查工具验收规则[^tool-validation]。

## 参考资料

[^command-runner]: [命令入口、管道读取、日志和进程组清理](../../../util/command/run.py)
[^console-config]: [终端配置的选择和覆盖顺序](../../config/console.md)
[^board-collector]: [板卡采样标签与完成数的更新顺序](../../../util/lib/python/perf/board.py)
[^progress-text]: [采样进度标签的读取与覆盖](../../config/benchmark-progress.md)
[^report-text]: [主题报告的标题、字段和说明](../../config/benchmark-report.md)
[^requirements]: [主机依赖安装位置与两个库的锁定方式](../../mirror/requirements.txt.md#安装位置)
[^library-repo]: [vecorge-console 源码仓库](https://github.com/CelestialMelody/vecorge-console)
[^make-defaults]: [Make 对宿主解释器的选择](../../../config/default.mk)
[^library-source]: [终端库源码的锁定入口与文件分工](../../mirror/requirements.txt.md#终端库源码)
[^build-adapter]: [Bash 构建适配及退出状态](../../../util/env/command.sh)
[^build-common]: [依赖与 PCL 的共用构建配置](../../../util/env/common.sh)
[^tool-validation]: [工具验收与测试保留规则](../../../.agents/skills/pcl-workbench-validation/SKILL.md#工具验收)
