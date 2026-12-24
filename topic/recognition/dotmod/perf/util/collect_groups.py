"""Board worker for make lmul-board. Read plan.json, verify five programs and emit JSON lines."""

import hashlib
import json
import os
from pathlib import Path
import subprocess
import time

from board_worker import board_command, board_info, environment, inspect_program


def emit(kind, **data):
    print(json.dumps(dict(event=kind, elapsed=time.monotonic() - start, **data)), flush=True)


def call(name, *args):
    return subprocess.check_output(
        board_command(info, './' + name, *args),
        text=True,
        timeout=120,
        env=env,
    )


def idle():
    line = next(
        s for s in Path('/proc/stat').read_text().splitlines() if s.startswith(f'cpu{cpu} ')
    )
    t = list(map(int, line.split()[1:9]))
    return t[3], sum(t)


def run():
    a, total = idle()
    time.sleep(1)
    b, end = idle()
    ratio = (b - a) / (end - total)
    if ratio < 0.9:
        raise RuntimeError('busy CPU')
    listings = {}
    for m, digest in plan['elf'].items():
        if hashlib.sha256(Path(m).read_bytes()).hexdigest() != digest:
            raise ValueError(m)
        listings[m] = inspect_program(info, './' + m, env)
        if 'libpcl' in listings[m]:
            raise ValueError(listings[m])
    emit('start', run=plan['run'], board=info, idle=ratio)
    widths = sorted(
        {24, 31, 32, 33, 63, 64, 65, 127, 128, 129, 255, 256, 257}
        | {shape[2] for shape in plan['cases']}
    )
    for m, digest in plan['elf'].items():
        batches = {}
        for w in widths:
            name, bits, *vl = call(m, '--probe', w).split()
            if name != m or bits != '256' or (m != 'plain' and sum(map(int, vl)) != w):
                raise ValueError((m, w, vl))
            batches[w] = list(map(int, vl))
        emit(
            'binary',
            method=m,
            sha=digest,
            vl=batches,
            libs=listings[m],
            checks=call(m, '--check').splitlines(),
        )
    for case, (w, h, tw, th, it) in enumerate(plan['cases']):
        for r, order in enumerate(plan['orders'], 1):
            for m in order:
                row = json.loads(call(m, '--window', m, w, h, tw, th, it, r, 1))
                if row['method'] != m or row['total_ns'] <= 0:
                    raise ValueError(row)
                emit(
                    'sample',
                    case=case,
                    run=plan['run'],
                    sha=plan['elf'][m],
                    row=row,
                    state=environment(cpu),
                )
    emit('done', board=board_info(cpu))


if __name__ == '__main__':
    start = time.monotonic()
    plan = json.loads(Path('plan.json').read_text())
    cpu = plan['cpu']
    os.environ['BOARD_GLIBC_ROOT'] = plan['glibc_root']
    info = board_info(cpu)
    env = dict(os.environ, OMP_NUM_THREADS='1', OPENBLAS_NUM_THREADS='1', MKL_NUM_THREADS='1')
    run()
