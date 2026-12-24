"""远端工作进程，由 board.py 经 SSH 的标准输入传到板卡上的 Python 3。

probe 只读板型、CPU 和环境。collect 接收程序和可选支撑库，逐条执行主机发来的样本命令，
将已退出进程的原始输出传回；私有临时目录随本次连接释放。
文件说明见 doc/mirror/util/lib/python/perf/board_worker.py.md。
"""

from hashlib import sha256
import json
import os
from pathlib import Path
import re
import select
import shutil
import signal
import subprocess
import sys
import tempfile
import time


MODES = ('compiler-auto-vec', 'rvv')
SAMPLE_TIMEOUT = 120
LOADER = 'ld-linux-riscv64-lp64d.so.1'
RUNTIME_FILES = (LOADER, 'libc.so.6', 'libm.so.6', 'libstdc++.so.6', 'libgcc_s.so.1')


def read_field(path):
    """设备树字符串用 NUL 分隔；缺失的可选传感器用 JSON null 表示。"""
    try:
        return Path(path).read_bytes().decode(errors='replace').strip('\0\r\n ').replace('\0', ', ')
    except OSError:
        return None


def environment(cpu):
    frequency = Path('/sys/devices/system/cpu') / f'cpu{cpu}' / 'cpufreq'
    khz = read_field(frequency / 'scaling_cur_freq') or read_field(frequency / 'cpuinfo_cur_freq')
    temperatures = {}
    for zone in sorted(Path('/sys/class/thermal').glob('thermal_zone*')):
        value = read_field(zone / 'temp')
        if value and value.lstrip('-').isdigit():
            name = read_field(zone / 'type') or 'unknown'
            temperatures[f'{zone.name} ({name})'] = int(value)
    return {
        'observed_utc': time.strftime('%Y-%m-%dT%H:%M:%SZ', time.gmtime()),
        'governor': read_field(frequency / 'scaling_governor'),
        'frequency_khz': int(khz) if khz and khz.isdigit() else None,
        'temperatures_millic': temperatures,
        'load_average': list(os.getloadavg()),
    }


def file_identity(path):
    resolved = Path(path).resolve(strict=True)
    return {'path': str(resolved), 'sha256': sha256(resolved.read_bytes()).hexdigest()}


def runtime_files(runtime, program, env):
    """在计时外按采样时的库搜索路径解析 ELF，拒绝指定库缺失或回落到其他目录。"""
    runner = runtime['launcher']
    command = [runner, '--list', str(program)] if runner else ['ldd', str(program)]
    listing = subprocess.check_output(command, env=dict(env or os.environ, LC_ALL='C'),
                                      text=True, timeout=10)
    if 'not found' in listing:
        raise RuntimeError(f'unresolved dependencies for {program}: {listing}')
    files = {}
    for line in listing.splitlines():
        # 加载器可能只显示绝对路径，也可能显示解释器路径 => 实际加载器。
        entry = line.strip().split(' (0x', 1)[0].split(' => ')
        name = Path(entry[0]).name
        if name not in RUNTIME_FILES:
            continue
        path = Path(entry[-1])
        if not path.is_absolute():
            raise RuntimeError(f'invalid runtime path for {name}: {line}')
        if runner and not path.samefile(Path(runtime['root']) / 'lib' / name):
            raise RuntimeError(f'{program} resolved {name} outside BOARD_GLIBC_ROOT: {path}')
        files[name] = file_identity(path)
    if LOADER not in files or 'libc.so.6' not in files:
        raise RuntimeError(f'expected a dynamically linked riscv64 LP64D program: {program}')
    return files, listing


def runtime_info():
    root = os.environ.get('BOARD_GLIBC_ROOT', '')
    runner = None
    if root:
        if not Path(root).is_absolute() or any(c in root for c in ':\n\r'):
            raise ValueError('BOARD_GLIBC_ROOT must be an absolute board directory')
        runner = str(Path(root) / 'run')
        if not Path(runner).is_file() or not os.access(runner, os.X_OK):
            raise ValueError(f'BOARD_GLIBC_ROOT requires an executable launcher: {runner}')
        for name in RUNTIME_FILES:
            if not (Path(root) / 'lib' / name).is_file():
                raise ValueError(f'BOARD_GLIBC_ROOT missing lib/{name} in {root}')
    runtime = {'root': root, 'launcher': runner}
    getconf = shutil.which('getconf')
    if not getconf:
        raise RuntimeError('getconf is required on the board')
    command = [getconf, 'GNU_LIBC_VERSION']
    if runner:
        command.insert(0, runner)
    version = subprocess.check_output(command, text=True, timeout=10).strip()
    if not version.startswith('glibc '):
        raise RuntimeError(f'unexpected GNU_LIBC_VERSION: {version}')
    runtime['glibc_version'] = version.split()[1]
    runtime['files'], _ = runtime_files(runtime, getconf, None)
    return runtime


def board_command(board, program, *args):
    """探针、正确性检查和正式样本使用相同的亲和性与加载器。"""
    runner = board['runtime']['launcher']
    prefix = ['taskset', '-c', str(board['cpu'])]
    if runner:
        prefix.append(runner)
    return [*prefix, str(program), *map(str, args)]


def inspect_program(board, program, env):
    files, listing = runtime_files(board['runtime'], program, env)
    for name, identity in board['runtime']['files'].items():
        if files.get(name) != identity:
            raise RuntimeError(f'{program} uses a different {name} from the board probe')
    board.setdefault('runtime_files', {})[Path(program).name] = files
    return listing


def board_info(requested):
    uname = os.uname()
    tree = Path('/sys/firmware/devicetree/base')
    model = read_field(tree / 'model') or read_field('/sys/class/dmi/id/product_name')
    compatible = read_field(tree / 'compatible') or ''
    cpuinfo = read_field('/proc/cpuinfo') or ''
    identity = ' '.join((model or '', compatible, cpuinfo)).lower()
    vm_names = ('qemu', 'virtio', 'virtual', 'kvm', 'xen', 'spike', 'simulator')
    if ('PCL_WORKBENCH_QEMU' in os.environ or any(name in identity for name in vm_names)
            or Path('/sys/hypervisor/type').exists()):
        raise RuntimeError('measurement requires physical hardware; virtual target detected')
    if uname.machine != 'riscv64' or not model:
        raise RuntimeError('expected an identifiable physical riscv64 board model')

    # 同一系统可能含有不同类型的核心；读取核号对应的 ISA，并与当前允许集合取交集。
    cores = {}
    for section in cpuinfo.split('\n\n'):
        fields = {}
        for line in section.splitlines():
            key, sep, value = line.partition(':')
            if sep:
                fields[key.strip()] = value.strip()
        index = fields.get('processor', '')
        isa = fields.get('isa', '').lower().split('_')[0]
        if index.isdecimal() and isa.startswith('rv64') and 'v' in isa[4:]:
            cores[int(index)] = fields
    allowed = sorted(os.sched_getaffinity(0))
    eligible = [index for index in allowed if index in cores]
    cpu = requested if requested is not None else next(iter(eligible), None)
    if cpu not in eligible:
        raise RuntimeError(f'CPU {cpu} unavailable for RVV; eligible CPUs: {eligible}')
    if not shutil.which('taskset'):
        raise RuntimeError('taskset is required for board CPU affinity')
    return {
        'runtime': runtime_info(),
        'model': model, 'arch': uname.machine, 'kernel': uname.release,
        'boot_id': read_field('/proc/sys/kernel/random/boot_id'),
        'cpu': cpu, 'allowed_cpus': allowed, 'isa': cores[cpu]['isa'],
        'uarch': cores[cpu].get('uarch'), 'environment': environment(cpu),
    }


def measure(command, env):
    # 计时由 C++ 完成。主机关闭输入（中断或断线）时，及时收回正在执行的进程组。
    process = subprocess.Popen(command, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE,
                               start_new_session=True, env=env)
    try:
        deadline = time.monotonic() + SAMPLE_TIMEOUT
        while True:
            left = deadline - time.monotonic()
            if left <= 0:
                raise TimeoutError(f'benchmark exceeded {SAMPLE_TIMEOUT}s')
            try:
                output, _ = process.communicate(timeout=min(left, .2))
                break
            except subprocess.TimeoutExpired:
                if select.select([sys.stdin], [], [], 0)[0]:
                    raise RuntimeError('controller disconnected during measurement')
        if process.returncode or output.count(b'\n') != 1 or not output.endswith(b'\n'):
            sys.stderr.buffer.write(output)
            raise RuntimeError(f'benchmark exit {process.returncode}; expected one complete sample line')
        sys.stdout.buffer.write(output)
        sys.stdout.buffer.flush()
    finally:
        try:
            os.killpg(process.pid, signal.SIGKILL)
        except ProcessLookupError:
            pass
        process.wait()
        process.stdout.close()


def collect(board, lengths, modes=MODES, allow_trace=False):
    cpu = board['cpu']
    if (not isinstance(lengths, dict) or tuple(lengths)[:len(modes)] != modes or
            any(type(value) is not int or value <= 0 for value in lengths.values()) or
            any(not re.fullmatch(r'lib/lib[\w.+-]+', name, re.ASCII) and
                not (allow_trace and name == 'data/trace.bin')
                for name in tuple(lengths)[len(modes):])):
        raise ValueError('invalid deployment file list')
    # 每次连接使用私有目录。支撑库只影响本次启动的进程。
    with tempfile.TemporaryDirectory(prefix='.pcl-rvv-bench-', dir=Path.home()) as directory:
        root = Path(directory)
        env = None
        if any(name.startswith('lib/') for name in lengths):
            (root / 'lib').mkdir()
            env = dict(os.environ, LD_LIBRARY_PATH=str(root / 'lib'))
        if 'data/trace.bin' in lengths:
            (root / 'data').mkdir()
            env = dict(env or os.environ, PCL_POINT_ACCESS_TRACE=str(root / 'data/trace.bin'))
        hashes = {}
        signal.alarm(60)
        for name, length in lengths.items():
            path = root / name
            digest = sha256()
            with path.open('xb') as artifact:
                while length:
                    block = sys.stdin.buffer.read(min(65536, length))
                    if not block:
                        raise EOFError('incomplete deployment file transfer')
                    artifact.write(block)
                    digest.update(block)
                    length -= len(block)
            if name in modes:
                path.chmod(0o700)
            hashes[name] = digest.hexdigest()
        signal.alarm(0)
        for mode in modes:
            inspect_program(board, root / mode, env)
        # 独立读取本次绑核的向量寄存器位宽，时间区间在各测量进程内。
        board['vlen_bits'] = int(subprocess.check_output(
            board_command(board, root / modes[-1], '--vlen'), timeout=5, text=True, env=env))
        board['environment'] = environment(cpu)
        print(json.dumps({'ready': board, 'deployment': root.name, 'sha256': hashes}), flush=True)
        while True:
            signal.alarm(60)
            request = sys.stdin.buffer.readline(256)
            signal.alarm(0)
            if request == b'finish\n':
                break
            if not request:
                raise EOFError('controller disconnected')
            mode, method, points, iterations, number, warmup = request.decode('ascii').split()
            if mode not in modes:
                raise ValueError('unknown executable')
            measure(board_command(board, root / mode, '--measure', method, points,
                                  iterations, number, warmup), env)
        end = environment(cpu)
    # 只有私有目录已释放才确认本次会话正常结束。
    print(json.dumps({'environment_end': end}), flush=True)


def main(arguments):
    def interrupt(signum, _frame):
        raise InterruptedError(f'board worker received {signal.Signals(signum).name}')

    for signum in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP, signal.SIGALRM):
        signal.signal(signum, interrupt)
    mode, requested, *sizes = arguments
    board = board_info(None if requested == 'auto' else int(requested))
    if mode == 'probe' and not sizes:
        print(json.dumps(board), flush=True)
    elif mode == 'collect' and len(sizes) == 1:
        collect(board, json.loads(sizes[0]))
    elif mode == 'collect-study' and len(sizes) == 2:
        modes = tuple(json.loads(sizes[1]))
        if modes not in (MODES, ('compiler-auto-vec', 'current', 'field-wise'), ('compiler-auto-vec', 'segment', 'field-wise')):
            raise ValueError('invalid study executable modes')
        collect(board, json.loads(sizes[0]), modes, allow_trace=True)
    else:
        raise ValueError('invalid board worker request')


if __name__ == '__main__':
    try:
        main(sys.argv[1:])
    except (EOFError, OSError, ValueError, RuntimeError, subprocess.SubprocessError) as error:
        print(f'board worker: {error}', file=sys.stderr)
        sys.exit(1)
