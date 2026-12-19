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
    affinity = ['taskset', '-c', str(cpu)]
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
        # 独立读取本次绑核的向量寄存器位宽，时间区间在各测量进程内。
        board['vlen_bits'] = int(subprocess.check_output(
            [*affinity, str(root / modes[-1]), '--vlen'], timeout=5, text=True, env=env))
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
            measure([*affinity, str(root / mode), '--measure',
                     method, points, iterations, number, warmup], env)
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
