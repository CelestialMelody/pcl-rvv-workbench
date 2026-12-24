"""主机经 SSH 检查真实板卡、部署性能程序并按轮采集样本。

主题入口用 check_board(console, target, cpu) 只读检查，或用 collect(...) 运行采样。
调用方提供运行目录、方法顺序和可选支撑库。sample.jsonl 保留原文，board.log 保留顺序与诊断。
文件说明见 doc/mirror/util/lib/python/perf/board.py.md。
"""

from contextlib import ExitStack, contextmanager
from hashlib import sha256
import json
import os
from pathlib import Path
import re
import shlex
import signal
import socket
import subprocess
import tempfile
import time
import tomllib

from util.command.run import terminate_group


WORKER = Path(__file__).with_name('board_worker.py')
PROBE_TIMEOUT = 20
DEPLOY_TIMEOUT = 60
SAMPLE_TIMEOUT = 130  # 板端每次 120 秒，留出错误返回和 SSH 传输时间。
MAX_LINE = 65536


class BoardInterrupted(KeyboardInterrupt):
    def __init__(self, signum):
        self.returncode = 128 + signum
        super().__init__(f'interrupted by {signal.Signals(signum).name}')


@contextmanager
def _signals():
    def interrupt(signum, _frame):
        for number in original:
            signal.signal(number, signal.SIG_IGN)
        raise BoardInterrupted(signum)

    original = {s: signal.getsignal(s) for s in (signal.SIGINT, signal.SIGTERM)}
    try:
        for number in original:
            signal.signal(number, interrupt)
        yield
    finally:
        for number, handler in original.items():
            signal.signal(number, handler)


def _check_target(target, cpu):
    if not isinstance(target, str) or not re.fullmatch(
            r'(?:[\w.][\w.-]*@)?[\w.\[:][\w.:%\[\]-]*', target, flags=re.ASCII):
        raise ValueError('set a board SSH alias or user@host')
    if cpu is not None and (type(cpu) is not int or cpu < 0):
        raise ValueError('board CPU must be a nonnegative integer')


def sample_plan(sizes, rounds, methods):
    # 每个规模重新轮换。方法数与轮数相等时，每个方法各占一次顺位。
    for points in sizes:
        for number in range(1, rounds + 1):
            offset = (number - 1) % len(methods)
            for method in methods[offset:] + methods[:offset]:
                yield points, number, method


@contextmanager
def _session(target, arguments, log):
    # 板端先读定长的工作进程源码，余下的标准输入留给二进制文件和测量命令。
    source = WORKER.read_bytes()
    loader = "import sys;exec(compile(sys.stdin.buffer.read(int(sys.argv.pop(1))), 'board_worker.py', 'exec'))"
    remote = shlex.join(['env', 'BOARD_GLIBC_ROOT=' + os.environ.get('BOARD_GLIBC_ROOT', ''),
                         'python3', '-u', '-c', loader, str(len(source)), *arguments])
    command = ['ssh', '-T', '-o', 'BatchMode=yes', '-o', 'ConnectTimeout=8',
               '-o', 'StrictHostKeyChecking=yes', '-o', 'UpdateHostKeys=no',
               '-o', 'ConnectionAttempts=1', '-o', 'ServerAliveInterval=5',
               '-o', 'ServerAliveCountMax=2', '-o', 'ClearAllForwardings=yes',
               '-o', 'ControlPath=none', '--', target, 'exec ' + remote]
    # 双向套接字为 SSH 输入和输出提供超时。关闭主机写端会把 EOF 送到板卡，
    # 远端能在一个样本运行期间取消该样本，清理目录后退出。
    host, peer = socket.socketpair()
    with host, peer:
        process = subprocess.Popen(command, stdin=peer, stdout=peer, stderr=log,
                                   start_new_session=True)
        peer.close()
        try:
            host.settimeout(PROBE_TIMEOUT)
            host.sendall(source)
            yield host, process
        finally:
            try:
                host.shutdown(socket.SHUT_WR)
            except OSError:
                pass
            try:
                process.wait(timeout=3)
            except subprocess.TimeoutExpired:
                pass
            finally:
                terminate_group(process)


def _line(host):
    # 每条命令只会返回一行。截止时间针对整条响应，分块到达也不会重置等待预算。
    timeout = host.gettimeout()
    deadline = time.monotonic() + timeout
    line = bytearray()
    try:
        while True:
            left = deadline - time.monotonic()
            if left <= 0:
                raise TimeoutError('timed out receiving a complete board response')
            host.settimeout(left)
            block = host.recv(4096)
            if not block:
                detail = f'; partial stdout: {bytes(line[:120])!r}' if line else ''
                raise RuntimeError('board closed the response channel' + detail)
            line.extend(block)
            if len(line) > MAX_LINE:
                raise ValueError('oversized board response')
            if b'\n' in block:
                if line.count(b'\n') != 1 or not line.endswith(b'\n'):
                    raise ValueError('expected one complete board response')
                return bytes(line)
    finally:
        host.settimeout(timeout)


def _completed(host, process):
    host.shutdown(socket.SHUT_WR)
    if host.recv(1):
        raise RuntimeError('unexpected trailing output from board')
    status = process.wait(timeout=5)
    if status:
        raise RuntimeError(f'SSH exited {status}')


def check_board(console, target, cpu):
    """一次有界 SSH 查询；返回当前板型、内核、目标核心和环境读数。"""
    _check_target(target, cpu)
    selected = 'auto' if cpu is None else str(cpu)
    with _signals(), tempfile.TemporaryFile() as diagnostics, console.progress('checking physical board'):
        try:
            with _session(target, ['probe', selected], diagnostics) as (host, process):
                board = json.loads(_line(host))
                _completed(host, process)
                if not isinstance(board, dict) or not board.get('model') or type(board.get('cpu')) is not int:
                    raise ValueError('invalid board identity response')
                runtime = board['runtime']
                if runtime['root'] != os.environ.get('BOARD_GLIBC_ROOT', ''):
                    raise RuntimeError('board runtime differs from BOARD_GLIBC_ROOT')
        except (OSError, KeyError, ValueError, RuntimeError, subprocess.TimeoutExpired) as error:
            diagnostics.seek(0)
            detail = diagnostics.read().decode(errors='replace').strip()
            raise RuntimeError(f'board check failed: {detail or error}') from error
    console.status('info', 'runtime', 'glibc ' + runtime['glibc_version'], runtime['root'] or 'system')
    return board


def save_study_context(directory, run_id):
    # 两类 LMUL 实验在 start 事件中记录板卡，保留原始事件供各自的离线报告复算。
    with (directory / 'events.jsonl').open() as stream:
        start = json.loads(stream.readline())
    if start['event'] != 'start' or start['run'] != run_id:
        raise ValueError('invalid study start event')
    board = start['board']
    if board['runtime']['root'] != os.environ.get('BOARD_GLIBC_ROOT', ''):
        raise ValueError('study runtime differs from BOARD_GLIBC_ROOT')
    with (directory / 'context.json').open('x') as stream:
        json.dump({'run_id': run_id, 'board': board}, stream, indent=2)
        stream.write('\n')


def _validate(line, benchmark, points, number, method, iterations, warmup):
    record = json.loads(line)
    expected = {'benchmark': benchmark, 'method': method, 'points': points,
                'round': number, 'iterations': iterations, 'warmup': warmup}
    if not isinstance(record, dict):
        raise ValueError('expected a sample object')
    for field, value in expected.items():
        if type(record.get(field)) is not type(value) or record[field] != value:
            raise ValueError(f'expected {field}={value!r}, received {record.get(field)!r}')
    elapsed = record.get('total_ns')
    if type(elapsed) is not int or not 0 < elapsed < 2**64:
        raise ValueError(f'invalid sample total_ns: {elapsed!r}')


def _log(log, message):
    log.write((message + '\n').encode())
    log.flush()


def _load_progress_labels(config, methods):
    """读取本主题的方法显示名，缺省时使用采样方法名。"""
    try:
        with config.open('rb') as stream:
            labels = tomllib.load(stream)
        for method, label in labels.items():
            if method not in methods:
                raise ValueError(f'unknown method: {method}')
            if not isinstance(label, str) or not label.strip():
                raise ValueError(f'{method} must have a nonempty string label')
    except FileNotFoundError:
        return {}
    except (OSError, ValueError) as error:
        raise ValueError(f'cannot load progress labels from {config}: {error}') from error
    return labels


def collect(console, target, cpu, build_dir, run_dir, benchmark, sizes, rounds, iterations, warmup,
            *, methods, progress_config, libraries=(), size_label='points'):
    """串行执行当前计划；成功返回板卡信息，失败或中断保留已接受的完整样本。"""
    _check_target(target, cpu)
    sizes = tuple(sizes)
    if not sizes or any(type(n) is not int or not 1 <= n <= 2**22 for n in sizes):
        raise ValueError('point sizes must be integers in 1..4194304')
    if len(set(sizes)) != len(sizes):
        raise ValueError('point sizes must be distinct')
    if any(type(n) is not int or not 0 < n < 2**64 for n in (rounds, iterations)):
        raise ValueError('rounds and iterations must be positive unsigned 64-bit integers')
    if type(warmup) is not int or not 0 <= warmup < 2**64:
        raise ValueError('warmup must be a nonnegative unsigned 64-bit integer')
    modes = ('compiler-auto-vec', 'rvv')
    if len(methods) < 2 or methods[0] != modes[0] or len(methods) != len(set(methods)):
        raise ValueError('method order must start with compiler-auto-vec and contain unique candidates')
    library_names = [path.name for path in libraries]
    if len(library_names) != len(set(library_names)):
        raise ValueError('deployed libraries must have distinct names')
    progress_labels = _load_progress_labels(progress_config, methods)
    total = len(sizes) * rounds * len(methods)
    run_dir = Path(run_dir)
    sample_path, log_path = run_dir / 'sample.jsonl', run_dir / 'board.log'
    if sample_path.exists() or log_path.exists():
        raise FileExistsError('board collection requires a fresh run directory')
    with _signals(), log_path.open('xb') as log, sample_path.open('xb') as samples:
        done = 0
        try:
            artifacts = {mode: (Path(build_dir) / mode / f'bench_{benchmark}').read_bytes()
                         for mode in modes}
            artifacts.update({f'lib/{path.name}': path.read_bytes() for path in libraries})
            if not all(artifacts.values()):
                raise ValueError('deployed executables and libraries must be nonempty')
            lengths = {name: len(data) for name, data in artifacts.items()}
            hashes = {name: sha256(data).hexdigest() for name, data in artifacts.items()}
            checked = check_board(console, target, cpu)
            _log(log, 'probe ' + json.dumps(checked))
            arguments = ['collect', str(checked['cpu']), json.dumps(lengths)]
            with ExitStack() as session:
                deploy_started = time.monotonic()
                with console.progress('deploying board executables'):
                    host, process = session.enter_context(_session(target, arguments, log))
                    host.settimeout(DEPLOY_TIMEOUT)
                    for data in artifacts.values():
                        host.sendall(data)
                    ready = json.loads(_line(host))
                    board = ready['ready']
                    for key in ('model', 'arch', 'kernel', 'cpu', 'isa', 'boot_id'):
                        if board[key] != checked[key]:
                            raise RuntimeError(f'board identity changed between sessions: {key}')
                    if board['runtime'] != checked['runtime']:
                        raise RuntimeError('board runtime changed between sessions')
                    if ready['sha256'] != hashes:
                        raise RuntimeError('deployed file hashes differ from local artifacts')
                    board['artifact_sha256'] = hashes
                    _log(log, 'ready ' + json.dumps(ready))
                description = '2 executables'
                if libraries:
                    description += f', {len(libraries)} libraries'
                console.status('OK', 'deploy', benchmark, description,
                               elapsed=time.monotonic() - deploy_started)
                host.settimeout(SAMPLE_TIMEOUT)
                sample_started = time.monotonic()
                with console.progress(f'collecting {benchmark} samples', total=total) as progress:
                    for points, number, method in sample_plan(sizes, rounds, methods):
                        mode = modes[0] if method == methods[0] else modes[1]
                        request = f'{mode} {method} {points} {iterations} {number} {warmup}'
                        label = progress_labels.get(method, method)
                        progress.update(label=f'{label} {size_label}={points} repetition={number}/{rounds}')
                        _log(log, f'run {done + 1}/{total} {request}')
                        host.sendall((request + '\n').encode('ascii'))
                        raw = _line(host)
                        try:
                            _validate(raw, benchmark, points, number, method, iterations, warmup)
                        except ValueError:
                            _log(log, 'invalid stdout ' + repr(raw))
                            raise
                        samples.write(raw)
                        samples.flush()
                        done += 1
                        progress.update(done=done)
                with console.progress('finishing board session'):
                    host.settimeout(PROBE_TIMEOUT)
                    host.sendall(b'finish\n')
                    end = json.loads(_line(host))['environment_end']
                    _completed(host, process)
                board['environment_end'] = end
                _log(log, 'end ' + json.dumps(end))
            console.status('OK', 'bench', benchmark, f'{done}/{total} samples',
                           elapsed=time.monotonic() - sample_started)
            return board
        except BoardInterrupted as error:
            _log(log, f'interrupted after {done}/{total} samples: {error}')
            raise
        except (OSError, KeyError, TypeError, ValueError, RuntimeError, subprocess.TimeoutExpired) as error:
            _log(log, f'failed after {done}/{total} samples: {error}')
            raise RuntimeError(f'board collection stopped after {done}/{total} samples: '
                               f'{error} (log: {console.path(log_path)})') from error
