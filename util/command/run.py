#!/usr/bin/env python3
"""执行一条外部命令，统一呈现结果并清理中断进程组。

输入：阶段、对象、可选日志和 -- 后的 argv；输出：结果行、等待动画或纯命令预览。
运行示例：.venv/bin/python util/command/run.py --phase build --label sample -- cc source.c。
文件说明：doc/mirror/util/command/run.py.md。
"""

import argparse
import codecs
from dataclasses import dataclass
import os
from pathlib import Path
import queue
import shlex
import signal
import subprocess
import sys
import threading
import time

try:
    from vecorge_console import AnsiFilter, Config, Console
except ModuleNotFoundError as error:
    if error.name != 'vecorge_console':
        raise
    print('vecorge-console is required. Install requirements.txt in the selected Python environment. '
          'See doc/topic/console/tutorial.md.', file=sys.stderr)
    raise SystemExit(2) from None

ROOT = Path(__file__).resolve().parents[2]


@dataclass(frozen=True)
class CommandResult:
    returncode: int
    elapsed: float


class CommandInterrupted(Exception):
    def __init__(self, signum):
        self.signum = signum


def terminate_group(process):
    """清理整个独立进程组，leader 已退出时仍处理持有输出管道的后代。"""
    try:
        os.killpg(process.pid, signal.SIGTERM)
    except ProcessLookupError:
        pass
    deadline = time.monotonic() + .5
    while time.monotonic() < deadline:
        process.poll()
        try:
            os.killpg(process.pid, 0)
        except ProcessLookupError:
            break
        time.sleep(.01)
    else:
        try:
            os.killpg(process.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
    process.wait()


def run_command(console, command, *, phase, label, cwd=None, log=None, echo=False, hint=None):
    """运行真实 argv；显示与日志分开，返回命令退出状态和墙钟时间。"""
    started = time.monotonic()
    process = None
    reader = None
    captured = []
    pending = queue.Queue()
    old_handlers = {}

    def interrupted(signum, _frame):
        raise CommandInterrupted(signum)

    # Bash 后台启动会继承忽略 SIGINT 的设置，必须在这里显式安装处理器。
    for signum in (signal.SIGINT, signal.SIGTERM):
        old_handlers[signum] = signal.signal(signum, interrupted)

    def read_output():
        decoder = codecs.getincrementaldecoder('utf-8')('replace')
        cleaner = AnsiFilter()
        try:
            while chunk := process.stdout.read1(8192):
                pending.put(cleaner.feed(decoder.decode(chunk)))
            pending.put(cleaner.feed(decoder.decode(b'', final=True)))
        finally:
            pending.put(None)

    code = 1
    interrupted_by = None
    log_stream = None
    try:
        if log is not None:
            log = Path(log)
            log.parent.mkdir(parents=True, exist_ok=True)
            log_stream = log.open('w')
        # 仅约束子命令的颜色；本工具仍按实际终端选择自己的配色。
        child_env = dict(os.environ, NO_COLOR='1', CLICOLOR='0', GTEST_COLOR='no')
        child_env.pop('CLICOLOR_FORCE', None)
        child_env.pop('FORCE_COLOR', None)
        process = subprocess.Popen(command, cwd=cwd, env=child_env, stdout=subprocess.PIPE,
                                   stderr=subprocess.STDOUT, start_new_session=True)
        reader = threading.Thread(target=read_output, daemon=True)
        reader.start()
        group_finished = False
        with console.progress(label):
            while True:
                # leader 先退出时，后台后代可能仍持有管道；先清组才能等到 EOF。
                if not group_finished and process.poll() is not None:
                    terminate_group(process)
                    group_finished = True
                try:
                    text = pending.get(timeout=.05)
                except queue.Empty:
                    continue
                if text is None:
                    break
                captured.append(text)
                if log_stream is not None:
                    log_stream.write(text)
                    log_stream.flush()
                if echo and text:
                    console.write(text)
            code = process.wait()
        reader.join()
        code = code if code >= 0 else 128 - code
    except CommandInterrupted as error:
        interrupted_by = error.signum
        # 后续相同信号不打断清理，避免遗留孙进程。
        for signum in old_handlers:
            signal.signal(signum, signal.SIG_IGN)
        if process is not None:
            terminate_group(process)
            if reader is not None:
                reader.join(timeout=2)
            while not pending.empty():
                text = pending.get_nowait()
                if text is not None:
                    captured.append(text)
                    if log_stream is not None:
                        log_stream.write(text)
        code = 128 + error.signum
    except OSError as error:
        captured.append(str(error) + '\n')
        code = 127
    finally:
        if process is not None:
            terminate_group(process)
            if process.stdout is not None:
                process.stdout.close()
        if log_stream is not None:
            log_stream.close()
        for signum, handler in old_handlers.items():
            signal.signal(signum, handler)
    elapsed = time.monotonic() - started
    if interrupted_by is not None:
        console.status('WARN', phase, label, 'interrupted', elapsed)
    elif code == 0:
        console.status('OK', phase, label, elapsed=elapsed)
    else:
        console.status('FAIL', phase, label, f'exit {code}', elapsed)
        console.failure(shlex.join(command), ''.join(captured), hint)
    if log is not None and (console.config.display.verbose or code != 0):
        console.status('INFO', phase, label, 'log: ' + console.path(log))
    return CommandResult(code, elapsed)


def load_console(config=None):
    path = config or os.environ.get('WB_CONSOLE_CONFIG')
    if path:
        settings = Config.load(ROOT / path)
    else:
        try:
            settings = Config.load(ROOT / 'config/console.toml')
        except FileNotFoundError:
            settings = Config.load()
    return Console(settings, root=ROOT)


def main(argv=None):
    parser = argparse.ArgumentParser(description='Run one command with terminal feedback.')
    parser.add_argument('--phase', required=True)
    parser.add_argument('--label', required=True)
    parser.add_argument('--cwd')
    parser.add_argument('--log')
    parser.add_argument('--config', help='select a console TOML file')
    parser.add_argument('--hint')
    parser.add_argument('--echo', action='store_true', help='preserve live command output')
    parser.add_argument('--dry-run', action='store_true', help='print argv without side effects')
    parser.add_argument('--check-config', action='store_true', help='validate display configuration only')
    parser.add_argument('command', nargs=argparse.REMAINDER)
    args = parser.parse_args(argv)
    command = args.command[1:] if args.command[:1] == ['--'] else args.command
    if not command and not args.check_config:
        parser.error('command is required after --')
    if not args.phase or len(args.phase) > 8 or not args.phase.isascii() or not args.phase.isalnum():
        parser.error('phase must contain 1 to 8 ASCII letters or digits')
    try:
        console = load_console(args.config)
    except (OSError, ValueError, TypeError) as error:
        parser.error(str(error))
    if args.check_config:
        return 0
    if args.dry_run:
        print(shlex.join(command))
        return 0
    console.detail('command: ' + shlex.join(command) + '\n')
    return run_command(console, command, phase=args.phase, label=args.label,
                       cwd=args.cwd, log=args.log, echo=args.echo, hint=args.hint).returncode


if __name__ == '__main__':
    raise SystemExit(main())
